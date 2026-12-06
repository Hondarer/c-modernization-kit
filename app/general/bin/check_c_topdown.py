#!/usr/bin/env python3
"""C のソースが、関数をトップ ダウンの順に記載しているかを検査する。

判定規則の正本は app/general/docs/coding-guideline.md の「関数の記載順と前方宣言」節である。

検出する種別:
    missing-prototype  (error)   static 関数の定義に対応する static のプロトタイプ宣言が、
                                 ファイル内の最初の関数定義より前にない
    non-topdown-order  (error)   static でない関数の定義が、最初の static 関数の定義より後にある。
                                 または、入口関数 (main、wmain) がほかの関数定義より後にある
    order-mismatch     (warning) static 関数の前方プロトタイプ宣言の順序と、定義の順序が一致しない
    mixed-partial-group (warning) 関数定義を含む部分的な条件付きコンパイルの分岐に、関数定義以外の要素
                                 (#include、#define、型、変数、プロトタイプ宣言、マクロ呼び出しなど) が、
                                 入れ子の分岐の中を含めて 1 つでもある。ファイル全体を囲む分岐は対象にしない
    parse-error        (error)   波括弧や丸括弧、または条件付きコンパイルの指令の対応がとれず、
                                 ファイル スコープを解析できない

コメント、文字列リテラル、文字リテラルを除いたファイル スコープ (波括弧の深さ 0) の関数定義と関数宣言を解析する。
前処理指令の条件は評価しない。関数定義を含む要素が 1 つの分岐 (#if から #endif まで) だけのファイルは、
その分岐の #if、#elif、#else の区間をそれぞれ独立した並びとして検査し、内側が同じ形であれば再帰的に同じ扱いとする。
区間より前の外側にある static 関数のプロトタイプ宣言は、どの区間でも宣言ありとする。
それ以外のファイルは、すべての分岐を 1 つの並びとして扱う。

対象は app/<name>/prod/ 配下の .c のうち、ファイルを含む Git リポジトリで追跡され、
ignore 対象でもシンボリック リンクでもないファイルである。引数を省略した場合とディレクトリを指定した場合は、
追跡されているファイルだけを走査する。ファイルを明示して指定した場合は、Git で追跡されていなくても、
ほかの条件を満たせば検査する (新規に作成したファイルを編集の時点で検査するため)。
引数を省略した場合は、ワークスペースの app/*/prod/ 全体を走査する。エラーが 1 件以上あれば終了コード 1 を返す。

字句と構文の解析処理、前処理の分岐の木の構築と範囲の分割、および混在する分岐の判定は、
同じディレクトリの reorder_c_topdown.py と共有する (判定は本ファイルに置き、reorder_c_topdown.py が参照する)。
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass, field
import os
from pathlib import Path
import re
import subprocess
import sys


WORKSPACE_ROOT = Path(__file__).resolve().parent.parent.parent.parent
ENTRY_NAMES = ("main", "wmain")
ATTRIBUTE_KEYWORDS = ("__attribute__", "__declspec")
NON_FUNCTION_NAMES = {
    "if", "for", "while", "switch", "return", "sizeof", "_Alignof", "alignof", "_Static_assert", "static_assert",
    "__attribute__", "__declspec", "_Pragma", "__pragma", "defined",
}
TOKEN_RE = re.compile(
    r'[A-Za-z_]\w*|\.?\d(?:[eEpP][+-]|[\w.])*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|->|\+\+|--|<<=|>>=|<<|>>|'
    r'<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|##|\.\.\.|\S'
)


@dataclass
class Source:
    """コメント、文字列、文字リテラルを処理したソースの表現。"""

    text: str
    code: str  # コメントを空白に、文字列と文字リテラルの中身を空白に置き換えた同じ長さの文字列
    comments: list[tuple[int, int]] = field(default_factory=list)  # コメントの [開始, 終了) の位置
    line_starts: list[int] = field(default_factory=list)

    def line_of(self, offset: int) -> int:
        """位置を 1 始まりの行番号へ変換する。"""
        low, high = 0, len(self.line_starts) - 1
        while low < high:
            middle = (low + high + 1) // 2
            if self.line_starts[middle] <= offset:
                low = middle
            else:
                high = middle - 1
        return low + 1


@dataclass
class Item:
    """ファイル スコープの要素 (前処理指令、関数定義、宣言)。"""

    kind: str  # directive / function / declaration
    start: int
    end: int
    line: int
    name: str | None = None  # 関数定義と関数宣言の名前
    is_static: bool = False
    is_function_declaration: bool = False
    header_end: int = -1  # 関数定義の '{' の位置
    directive: str = ""  # 前処理指令の種類 (if、ifdef、else、endif、define、include など)
    has_inner_directive: bool = False  # 要素の途中に、ファイル スコープの前処理指令が挟まる


@dataclass
class Parsed:
    source: Source
    items: list[Item]
    error: str | None = None  # 解析できない場合の理由


@dataclass
class Finding:
    path: str
    line: int
    level: str  # error / warning
    rule: str
    message: str

    def format(self) -> str:
        return f"{self.path}:{self.line}: {self.level}: [{self.rule}] {self.message}"


CONDITIONAL_OPEN = ("if", "ifdef", "ifndef")
CONDITIONAL_BRANCH = ("elif", "elifdef", "elifndef", "else")
CONDITIONAL_DIRECTIVES = CONDITIONAL_OPEN + CONDITIONAL_BRANCH + ("endif",)


class TreeError(Exception):
    """対応のとれない条件付きコンパイルの指令。"""


@dataclass
class Branch:
    directive: Item
    nodes: list = field(default_factory=list)


@dataclass
class Group:
    """#if から #endif までの前処理の分岐。"""

    branches: list[Branch]
    end: Item | None = None

    @property
    def start(self) -> int:
        return self.branches[0].directive.start

    @property
    def stop(self) -> int:
        assert self.end is not None
        return self.end.end


def preprocess(text: str) -> Source:
    """コメントと文字列の中身を空白へ置き換えた、位置を保つ解析用の文字列を作る。"""
    code = list(text)
    comments: list[tuple[int, int]] = []
    length = len(text)
    i = 0
    while i < length:
        ch = text[i]
        nxt = text[i + 1] if i + 1 < length else ""
        if ch == "/" and nxt == "*":
            end = text.find("*/", i + 2)
            end = length if end < 0 else end + 2
            comments.append((i, end))
            for pos in range(i, end):
                if code[pos] != "\n":
                    code[pos] = " "
            i = end
            continue
        if ch == "/" and nxt == "/":
            end = i
            while end < length and text[end] != "\n":
                # 行末の '\' による継続行もコメントに含む
                if text[end] == "\\" and end + 1 < length and text[end + 1] == "\n":
                    end += 2
                    continue
                end += 1
            comments.append((i, end))
            for pos in range(i, end):
                if code[pos] != "\n":
                    code[pos] = " "
            i = end
            continue
        if ch in ("'", '"'):
            end = i + 1
            while end < length and text[end] != ch and text[end] != "\n":
                end += 2 if text[end] == "\\" else 1
            for pos in range(i + 1, min(end, length)):
                if code[pos] != "\n":
                    code[pos] = " "
            i = end + 1
            continue
        i += 1
    line_starts = [0] + [m.end() for m in re.finditer("\n", text)]
    return Source(text=text, code="".join(code), comments=comments, line_starts=line_starts)


def tokenize(code: str) -> list[str]:
    return TOKEN_RE.findall(code)


def matching_open(tokens: list[str], close_index: int) -> int:
    """閉じ丸括弧に対応する開き丸括弧の位置を返す。見つからなければ -1。"""
    depth = 0
    for pos in range(close_index, -1, -1):
        if tokens[pos] == ")":
            depth += 1
        elif tokens[pos] == "(":
            depth -= 1
            if depth == 0:
                return pos
    return -1


def analyze_declarator(code: str) -> tuple[str | None, bool, bool]:
    """宣言または定義の宣言部から、関数名、static の有無、関数の宣言部であるかを返す。

    戻り値の関数名は、宣言部が関数の宣言子でない場合と、関数を返す関数のような
    複雑な宣言子の場合に None とする。
    """
    tokens = tokenize(code)
    if not tokens or tokens[0] == "typedef":
        return None, False, False
    depth = 0
    for token in tokens:
        if token in ("(", "["):
            depth += 1
        elif token in (")", "]"):
            depth -= 1
        elif token == "=" and depth == 0:
            return None, False, False
    # 宣言子の後ろの属性 (__attribute__((...))、__declspec(...)) を除く
    while tokens and tokens[-1] == ")":
        open_index = matching_open(tokens, len(tokens) - 1)
        if open_index <= 0 or tokens[open_index - 1] not in ATTRIBUTE_KEYWORDS:
            break
        tokens = tokens[: open_index - 1]
    if not tokens or tokens[-1] != ")":
        return None, False, False
    open_index = matching_open(tokens, len(tokens) - 1)
    if open_index <= 0:
        return None, False, False
    name = tokens[open_index - 1]
    if not re.match(r"^[A-Za-z_]\w*$", name) or name in NON_FUNCTION_NAMES:
        return None, False, False
    # 属性の引数の中の名前を、関数名と取り違えない
    prefix = tokens[: open_index - 1]
    nesting = 0
    for token in prefix:
        if token == "(":
            nesting += 1
        elif token == ")":
            nesting -= 1
    if nesting != 0:
        return None, False, False
    return name, "static" in prefix, True


MACRO_INVOCATION_RE = re.compile(r"[A-Z_][A-Z0-9_]*\s*\(.*\)", re.DOTALL)


def is_macro_invocation_end(code: str, next_index: int, element: str) -> bool:
    """行末までの要素が、; のないマクロ呼び出しだけで完結しているかを返す。

    要素が大文字の名前と引数だけで、次の空白以外の文字が `{` でない場合に真とする。
    次が `{` の場合は、マクロで関数の頭部を書く形とみなし、要素を続ける。
    """
    if MACRO_INVOCATION_RE.fullmatch(element.strip()) is None:
        return False
    match = re.compile(r"\S").search(code, next_index)
    return match is None or match.group(0) != "{"


def scan(text: str) -> Parsed:
    """ファイル スコープの要素を、出現順に列挙する。"""
    source = preprocess(text)
    code = source.code
    items: list[Item] = []
    length = len(code)
    brace = 0
    paren = 0
    pending_start = -1
    pending_has_directive = False
    function_start = -1
    function_header_end = -1
    in_function = False
    i = 0
    line_start = True
    while i < length:
        ch = code[i]
        if line_start:
            j = i
            while j < length and code[j] in " \t":
                j += 1
            if j < length and code[j] == "#":
                end = j
                while end < length:
                    if code[end] == "\n":
                        # 継続行 ('\' で終わる行) は前処理指令に含む
                        back = end - 1
                        while back > j and code[back] in " \t\r":
                            back -= 1
                        if code[back] != "\\":
                            break
                    end += 1
                if brace == 0 and paren == 0:
                    keyword = re.match(r"#\s*(\w*)", code[j:end])
                    directive = keyword.group(1) if keyword else ""
                    if pending_start >= 0:
                        pending_has_directive = True
                    items.append(Item("directive", j, end, source.line_of(j), directive=directive))
                i = end
                line_start = False
                continue
        if ch == "\n" and brace == 0 and paren == 0 and pending_start >= 0 and is_macro_invocation_end(
            code, i + 1, code[pending_start:i]
        ):
            # 末尾に ; のないマクロ呼び出し (例: 定義を生成する GETTER(name, ...)) は、行末で要素を閉じる。
            items.append(Item(
                "declaration", pending_start, i, source.line_of(pending_start), name=None, is_static=False,
                is_function_declaration=False, has_inner_directive=pending_has_directive,
            ))
            pending_start = -1
            pending_has_directive = False
        line_start = ch == "\n"
        if ch in "([":
            paren += 1
        elif ch in ")]":
            paren -= 1
            if paren < 0:
                return Parsed(source, items, f"{source.line_of(i)} 行目の閉じ括弧に対応する開き括弧がありません")
        elif ch == "{":
            if brace == 0 and paren == 0:
                start = pending_start if pending_start >= 0 else i
                name, is_static, is_function = analyze_declarator(code[start:i])
                if is_function and name is not None:
                    in_function = True
                    function_start = start
                    function_header_end = i
                else:
                    in_function = False
                if pending_start < 0:
                    pending_start = i
            brace += 1
        elif ch == "}":
            brace -= 1
            if brace < 0:
                return Parsed(source, items, f"{source.line_of(i)} 行目の閉じ波括弧に対応する開き波括弧がありません")
            if brace == 0 and paren == 0 and in_function:
                name, is_static, _ = analyze_declarator(code[function_start:function_header_end])
                items.append(Item(
                    "function", function_start, i + 1, source.line_of(function_start), name=name,
                    is_static=is_static, header_end=function_header_end, has_inner_directive=pending_has_directive,
                ))
                in_function = False
                pending_start = -1
                pending_has_directive = False
        elif ch == ";" and brace == 0 and paren == 0:
            start = pending_start if pending_start >= 0 else i
            name, is_static, is_function = analyze_declarator(code[start:i])
            items.append(Item(
                "declaration", start, i + 1, source.line_of(start), name=name, is_static=is_static,
                is_function_declaration=is_function, has_inner_directive=pending_has_directive,
            ))
            pending_start = -1
            pending_has_directive = False
        elif not ch.isspace() and pending_start < 0 and brace == 0:
            pending_start = i
        i += 1
    if brace != 0 or paren != 0:
        return Parsed(source, items, "ファイルの末尾で波括弧または丸括弧が閉じていません")
    if pending_start >= 0:
        return Parsed(source, items, f"{source.line_of(pending_start)} 行目からの要素が ';' または '}}' で終わっていません")
    return Parsed(source, items)


def build_tree(items: list[Item]) -> list:
    """要素の並びを、前処理の分岐の木にする。対応がとれない場合は TreeError を送出する。"""
    root: list = []
    stack: list[Group] = []

    def current() -> list:
        return stack[-1].branches[-1].nodes if stack else root

    for item in items:
        if item.kind == "directive" and item.directive in CONDITIONAL_OPEN:
            group = Group(branches=[Branch(item)])
            current().append(group)
            stack.append(group)
        elif item.kind == "directive" and item.directive in CONDITIONAL_BRANCH:
            if not stack:
                raise TreeError(f"{item.line} 行目の #{item.directive} に対応する #if がありません")
            stack[-1].branches.append(Branch(item))
        elif item.kind == "directive" and item.directive == "endif":
            if not stack:
                raise TreeError(f"{item.line} 行目の #endif に対応する #if がありません")
            stack.pop().end = item
        else:
            current().append(item)
    if stack:
        opening = stack[-1].branches[0].directive
        raise TreeError(f"{opening.line} 行目の #{opening.directive} が閉じていません")
    return root


def node_items(node) -> list[Item]:
    if isinstance(node, Item):
        return [node]
    result = []
    for branch in node.branches:
        result.append(branch.directive)
        for child in branch.nodes:
            result.extend(node_items(child))
    result.append(node.end)
    return result


def definitions_in(node) -> list[Item]:
    return [item for item in node_items(node) if item.kind == "function"]


def find_regions(nodes: list, start: int, stop: int) -> list[tuple[list, int, int]]:
    """並べ替える範囲 (要素の並び、開始位置、終了位置) を求める。

    関数定義を含む要素が 1 つの分岐だけであれば、その分岐の区間ごとに、内側を 1 つのファイルとして扱う。
    """
    holders = [node for node in nodes if definitions_in(node)]
    if not holders:
        return []
    if len(holders) == 1 and isinstance(holders[0], Group):
        group = holders[0]
        regions = []
        for index, branch in enumerate(group.branches):
            following = group.branches[index + 1].directive if index + 1 < len(group.branches) else group.end
            regions.extend(find_regions(branch.nodes, branch.directive.end, following.start))
        return regions
    return [(nodes, start, stop)]


def is_static_prototype(item: Item) -> bool:
    return item.kind == "declaration" and item.is_function_declaration and item.is_static


def is_variable(code: str) -> bool:
    """関数宣言でない宣言が、変数 (型の定義や静的表明でない) であるかを判定する。"""
    tokens = tokenize(code)
    if not tokens or tokens[0] in ("typedef", "static_assert", "_Static_assert"):
        return False
    if tokens[0] in ("struct", "union", "enum") and len(tokens) > 1:
        if len(tokens) <= 3 and tokens[-1] == ";":
            return False
        brace = 1 if tokens[1] == "{" else 2 if len(tokens) > 2 and tokens[2] == "{" else -1
        if brace >= 0:
            depth = 0
            for index in range(brace, len(tokens)):
                if tokens[index] == "{":
                    depth += 1
                elif tokens[index] == "}":
                    depth -= 1
                    if depth == 0:
                        return tokens[index + 1:] != [";"]
    return True


def is_macro_invocation_item(item: Item, source: Source) -> bool:
    """scanner が名前のない宣言として区切った要素が、マクロ呼び出しの要素であるかを返す。

    コメントを除いた文字列の全体が MACRO_INVOCATION_RE に一致する要素を指す。
    """
    return (
        item.kind == "declaration" and not item.is_function_declaration
        and MACRO_INVOCATION_RE.fullmatch(source.code[item.start:item.end].strip()) is not None
    )


def other_elements(group: Group) -> list[Item]:
    """分岐の中の、関数定義と条件付きコンパイルの指令以外の要素を出現順に返す。"""
    return [
        item for item in node_items(group)
        if item.kind != "function" and not (item.kind == "directive" and item.directive in CONDITIONAL_DIRECTIVES)
    ]


def element_label(item: Item, source: Source) -> str:
    """要素の種別の表示名を返す。"""
    if item.kind == "directive":
        return f"#{item.directive}"
    if item.is_function_declaration:
        return "プロトタイプ宣言"
    if is_macro_invocation_item(item, source):
        return "マクロ呼び出し"
    if is_variable(source.code[item.start:item.end]):
        return "変数"
    return "型の定義または静的表明"


def mixed_group_message(group: Group, source: Source) -> str | None:
    """関数定義と関数定義以外の要素が混在する分岐であれば、停止または警告の理由を返す。"""
    if not definitions_in(group):
        return None
    others = other_elements(group)
    if not others:
        return None
    # 表示名が # で始まる場合だけ、「行目の」との間に空白を入れる
    labels = "、".join(
        f"{item.line} 行目の{' ' if label.startswith('#') else ''}{label}"
        for item, label in ((item, element_label(item, source)) for item in others[:5])
    )
    if len(others) > 5:
        labels += f"、ほか {len(others) - 5} 件"
    return (
        f"{group.branches[0].directive.line} 行目の条件付きコンパイルの分岐に、"
        f"関数定義と関数定義以外の要素が混在しています ({labels})"
    )


def mixed_partial_branches(nodes: list, source: Source) -> list[tuple[int, str]]:
    """分岐の木から、混在する部分的な分岐の (先頭の指令の行番号, メッセージ) を出現順に返す。

    関数定義を含む要素が 1 つの分岐だけである並びでは、その分岐を「ファイル全体を囲む条件」とみなして
    各区間の内側を調べる。それ以外の並びでは、関数定義を含む分岐を 1 つずつ判定する。
    """
    result: list[tuple[int, str]] = []
    holders = [node for node in nodes if definitions_in(node)]
    if len(holders) == 1 and isinstance(holders[0], Group):
        for branch in holders[0].branches:
            result.extend(mixed_partial_branches(branch.nodes, source))
        return result
    for node in holders:
        if isinstance(node, Group):
            message = mixed_group_message(node, source)
            if message is not None:
                result.append((node.branches[0].directive.line, message))
    return result


def evaluation_regions(nodes: list, outer: list[Item]) -> list[tuple[list, list[Item]]]:
    """検査する範囲と、その範囲から見える外側の static 関数のプロトタイプ宣言の組を求める。

    関数定義を含む要素が 1 つの分岐だけであれば、その分岐の区間ごとに独立して検査する。
    分岐より前にある static 関数のプロトタイプ宣言は、どの区間からも見えるものとする。
    """
    holders = [node for node in nodes if definitions_in(node)]
    if not holders:
        return []
    if len(holders) == 1 and isinstance(holders[0], Group):
        group = holders[0]
        visible = outer + [
            item for node in nodes if node.start < group.start
            for item in node_items(node) if is_static_prototype(item)
        ]
        regions = []
        for branch in group.branches:
            regions.extend(evaluation_regions(branch.nodes, visible))
        return regions
    return [(nodes, outer)]


def check_text(text: str, path: str) -> list[Finding]:
    """1 つのファイルの内容を検査し、検出結果を返す。"""
    parsed = scan(text)
    if parsed.error is not None:
        return [Finding(path, 1, "error", "parse-error", parsed.error)]
    try:
        tree = build_tree(parsed.items)
    except TreeError as error:
        return [Finding(path, 1, "error", "parse-error", str(error))]
    findings: list[Finding] = []
    for nodes, outer in evaluation_regions(tree, []):
        findings.extend(check_region(nodes, outer, path))
    for line, message in mixed_partial_branches(tree, parsed.source):
        findings.append(Finding(path, line, "warning", "mixed-partial-group", message))
    findings.sort(key=lambda finding: (finding.line, finding.rule))
    return findings


def check_region(nodes: list, outer: list[Item], path: str) -> list[Finding]:
    """1 つの範囲の関数定義の並びを検査する。"""
    findings: list[Finding] = []
    items = [item for node in nodes for item in node_items(node)]
    definitions = [item for item in items if item.kind == "function" and item.name is not None]
    if not definitions:
        return findings
    first_definition = definitions[0].start
    prototypes = outer + [item for item in items if is_static_prototype(item)]
    declared_before = {item.name for item in prototypes if item.start < first_definition}

    helpers: dict[str, Item] = {}
    for item in definitions:
        if item.is_static:
            helpers.setdefault(item.name, item)
    for name, item in helpers.items():
        if name not in declared_before:
            findings.append(Finding(
                path, item.line, "error", "missing-prototype",
                f"static 関数 {name} の前方プロトタイプ宣言が、最初の関数定義より前にありません",
            ))

    static_definitions = [item for item in definitions if item.is_static]
    if static_definitions:
        first_static = static_definitions[0]
        for item in definitions:
            if not item.is_static and item.start > first_static.start:
                findings.append(Finding(
                    path, item.line, "error", "non-topdown-order",
                    f"主たる関数 {item.name} の定義が、static 関数 {first_static.name} の定義より後にあります",
                ))
    others = [item for item in definitions if item.is_static or item.name not in ENTRY_NAMES]
    if others:
        first_other = others[0]
        for item in definitions:
            if not item.is_static and item.name in ENTRY_NAMES and item.start > first_other.start:
                findings.append(Finding(
                    path, item.line, "error", "non-topdown-order",
                    f"入口関数 {item.name} の定義が、関数 {first_other.name} の定義より後にあります",
                ))

    declared_order: list[str] = []
    declared_line: dict[str, int] = {}
    for item in prototypes:
        if item.name in helpers and item.name not in declared_line:
            declared_order.append(item.name)
            declared_line[item.name] = item.line
    defined_order = [name for name in helpers if name in declared_line]
    for declared, defined in zip(declared_order, defined_order):
        if declared != defined:
            findings.append(Finding(
                path, declared_line[declared], "warning", "order-mismatch",
                f"前方プロトタイプ宣言の順序が定義の順序と一致しません (宣言 {declared}、定義 {defined})",
            ))
            break
    return findings


class TargetSelector:
    """対象ファイルの条件 (app/<name>/prod/ 配下、追跡済み、ignore 対象外、シンボリック リンクでない) を判定する。

    exclusion_reason の allow_untracked を真にすると、Git で追跡されていないファイルも、ほかの条件
    (ignore 対象外、シンボリック リンクでない) を満たせば対象にする。新規に作成したファイルを編集の時点で
    検査するための指定であり、ファイルを明示して指定した場合にだけ使う。ディレクトリの走査では認めない。
    ディレクトリの走査で認めると、配布物から展開した第三者のソースと生成器の出力が対象に入るためである。
    追跡されていないファイルの ignore の判定は、Git 自身の判定 (git check-ignore) を使う。
    """

    def __init__(self) -> None:
        self._repositories: dict[str, Path | None] = {}
        self._tracked: dict[Path, tuple[dict[str, str], set[str]]] = {}

    def exclusion_reason(self, path: Path, allow_untracked: bool = False) -> str | None:
        """対象外であればその理由を、対象であれば None を返す。

        allow_untracked が真であれば、追跡されていないファイルを対象外にしない。既定は偽である。
        """
        absolute = Path(os.path.abspath(path))
        if absolute.suffix != ".c":
            return ".c ファイルではありません"
        if not is_under_app_prod(absolute):
            return "app/<name>/prod/ 配下ではありません"
        if absolute.is_symlink():
            return "シンボリック リンクです"
        repository = self._repository_of(absolute.parent)
        if repository is None:
            return "Git リポジトリの中にありません"
        modes, ignored = self._tracked_files(repository)
        relative = absolute.relative_to(repository).as_posix()
        if relative not in modes:
            if not allow_untracked:
                return "Git で追跡されていません"
            if self._is_ignored(repository, relative):
                return "ignore 対象です"
            return None
        if modes[relative] == "120000":
            return "シンボリック リンクです"
        if relative in ignored:
            return "ignore 対象です"
        return None

    def _is_ignored(self, repository: Path, relative: str) -> bool:
        """追跡されていないファイルが、リポジトリの ignore の規則で除外されるかを Git に問い合わせる。"""
        completed = subprocess.run(
            ["git", "-C", str(repository), "check-ignore", "-q", "--", relative], capture_output=True,
        )
        return completed.returncode == 0

    def _repository_of(self, directory: Path) -> Path | None:
        key = str(directory)
        if key not in self._repositories:
            if (directory / ".git").exists():
                self._repositories[key] = directory
            elif directory.parent == directory:
                self._repositories[key] = None
            else:
                self._repositories[key] = self._repository_of(directory.parent)
        return self._repositories[key]

    def _tracked_files(self, repository: Path) -> tuple[dict[str, str], set[str]]:
        if repository not in self._tracked:
            staged = run_git(repository, ["ls-files", "-z", "-s"])
            modes: dict[str, str] = {}
            for entry in staged.split("\0"):
                if "\t" in entry:
                    meta, name = entry.split("\t", 1)
                    modes[name] = meta.split(" ", 1)[0]
            ignored = run_git(repository, ["ls-files", "-z", "-c", "-i", "--exclude-standard"])
            self._tracked[repository] = (modes, {name for name in ignored.split("\0") if name})
        return self._tracked[repository]


def run_git(repository: Path, arguments: list[str]) -> str:
    completed = subprocess.run(
        ["git", "-C", str(repository), *arguments], capture_output=True, check=True,
    )
    return completed.stdout.decode("utf-8")


def is_under_app_prod(path: Path) -> bool:
    parts = path.parts
    for index in range(len(parts) - 3):
        if parts[index] == "app" and parts[index + 2] == "prod":
            return True
    return False


def collect_targets(
    paths: list[str], selector: TargetSelector, allow_untracked: bool = False,
) -> tuple[list[Path], list[tuple[Path, str]]]:
    """対象ファイルと、明示的に指定された対象外のファイル (理由付き) を返す。

    allow_untracked が真であれば、明示して指定したファイルに限り、追跡されていないファイルを認める。
    ディレクトリの走査では、この指定にかかわらず認めない。
    """
    if not paths:
        app_root = WORKSPACE_ROOT / "app"
        paths = [str(app / "prod") for app in sorted(app_root.iterdir()) if (app / "prod").is_dir()]
    targets: list[Path] = []
    excluded: list[tuple[Path, str]] = []
    for name in paths:
        path = Path(name)
        if path.is_dir() and not path.is_symlink():
            for directory, subdirectories, files in os.walk(path):
                subdirectories.sort()
                for file_name in sorted(files):
                    candidate = Path(directory) / file_name
                    if candidate.suffix == ".c" and selector.exclusion_reason(candidate) is None:
                        targets.append(candidate)
            continue
        reason = selector.exclusion_reason(path, allow_untracked) if path.exists() or path.is_symlink() else "存在しません"
        if reason is None:
            targets.append(path)
        else:
            excluded.append((path, reason))
    return targets, excluded


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="C のソースが、関数をトップ ダウンの順に記載しているかを検査します。")
    parser.add_argument("paths", nargs="*", help="対象のファイルまたはディレクトリ (省略時はワークスペースの app/*/prod/)")
    args = parser.parse_args(argv)

    targets, excluded = collect_targets(args.paths, TargetSelector(), allow_untracked=True)
    for path, reason in excluded:
        print(f"{path}: 対象外のため検査しません ({reason})")
    errors = 0
    warnings = 0
    for path in targets:
        for finding in check_text(path.read_text(encoding="utf-8"), str(path)):
            print(finding.format())
            if finding.level == "error":
                errors += 1
            else:
                warnings += 1
    print(f"対象 {len(targets)} ファイル、エラー {errors} 件、警告 {warnings} 件")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
