#!/usr/bin/env python3
"""C / C++ ソースで、文字列の大きさを表す名前と書き方の規則 (R7) に反する箇所を検出する。

規則の正本は app/general/docs/coding-guideline.md の「R7 文字列の大きさを名前で表す」節である。
検出結果は `パス:行: 種別: 説明` の形で 1 行ずつ出力する。自動修正は行わない。

検出する種別:
    array-size-name         char の配列の要素数が、末尾が _SIZE (k で始まる定数は Size) でない識別子 1 個である
    wchar-count-name        wchar_t / WCHAR の配列の要素数が、末尾が _WCHAR_COUNT (k で始まる定数は WcharCount) でない識別子 1 個である
    array-size-expression   char / wchar_t / WCHAR の配列の要素数が、識別子 1 個、整数の直値、sizeof の式のいずれでもない
    size-minus-one          定数の定義の外で、_SIZE / _WCHAR_COUNT の識別子から 1 を引く、または _LEN の識別子に 1 を足している
    constant-suffix         定数の定義の名前の末尾が、_BUFFER_SIZE、_BUF_SIZE、_BYTES、_LENGTH などである
    param-suffix            関数の引数または構造体のメンバーの名前が length、または末尾が _length、_bytes である
    function-name           関数の名前が length、または末尾が _length である
    local-name              ローカル変数の名前が length、または末尾が _length である
    countof-idiom           sizeof(X) / sizeof(X[0]) などの、配列の要素数を割り算で求める式がある
    capacity-constant       cplat_strcpy などの容量の引数に、大文字で始まる定数 1 個を渡している
    exception-without-reason  例外の注記に理由がない

function-name と local-name では、末尾が _bytes の名前を対象にしない。バイト列そのものを表すことが多いためである。
testfw の mock は OS の宣言を写しているため、param-suffix、function-name、local-name を検査しない。

例外は、該当する行またはその直前の行に、次の形のコメントを書いて認める。

    /* 文字列の大きさの例外: array-size-name - 経路の数であり、文字列の容量ではない。 */

終了コードは、検出が 0 件なら 0、1 件以上なら 1、引数の誤りは 2 である。
"""

from __future__ import annotations

import argparse
from bisect import bisect_right
from dataclasses import dataclass
import os
from pathlib import Path
import re
import subprocess
import sys


SOURCE_SUFFIXES = (".c", ".h", ".cc")
WORKSPACE_ROOT = Path(__file__).resolve().parents[3]
THIRD_PARTY_APPS = frozenset({"cjson", "lua", "openssl", "sqlite", "zlib"})
FRAMEWORK_TARGETS = ("testfw", "docsfw")
# framework の中にある、外部由来の配布物。第一者のコードではないため対象外にする。
THIRD_PARTY_FRAMEWORK_PATHS = (
    ("framework", "testfw", "gtest"),
    ("framework", "docsfw", "bin_internal", "modules", "LibDeflate"),
)
SKIPPED_DIRECTORIES = frozenset({".git"})

EXCEPTION_PREFIX = "文字列の大きさの例外:"
EXCEPTION_RE = re.compile(re.escape(EXCEPTION_PREFIX) + r"\s*([a-z]+(?:-[a-z]+)*)(?:\s*-\s*(.*))?$", re.DOTALL)

# コーディング規範 R7 の「末尾の語の例外」の表にある名前。表を変更する場合は、ここも合わせて変更する。
ALLOWED_NAMES = frozenset({
    # 分野の用語としての「ウィンドウ サイズ」
    "POTR_DEFAULT_WINDOW_SIZE",
    "POTR_MAX_WINDOW_SIZE",
    "POTR_MIN_WINDOW_SIZE",
    # OS が定めるバッファーの大きさ
    "POTR_DEFAULT_UDP_RECEIVE_BUFFER_SIZE",
    "POTR_CONFIG_GFIELD_UDP_RECEIVE_BUFFER_SIZE",
    "POTR_CONFIG_SFIELD_UDP_RECEIVE_BUFFER_SIZE",
    "CPLAT_IPC_INTERNAL_PIPE_BUF_SIZE",
    "TCPSERVER_PIPE_BUF_SIZE",
    "CPLAT_ELEVATED_PIPE_IN_BUFFER_SIZE",
    "CPLAT_ELEVATED_PIPE_OUT_BUFFER_SIZE",
    # OS のヘッダーにない定数を #ifndef で補う定義
    "NAME_MAX",
    # OS、標準ライブラリ、第三者のライブラリが定める名前
    "PATH_MAX",
    "MAX_PATH",
    "INET_ADDRSTRLEN",
})

KNOWN_KINDS = frozenset({
    "array-size-name",
    "wchar-count-name",
    "array-size-expression",
    "size-minus-one",
    "constant-suffix",
    "param-suffix",
    "function-name",
    "local-name",
    "countof-idiom",
    "capacity-constant",
})

CONSTANT_SUFFIXES = (
    "_BUFFER_SIZE", "_BUF_SIZE", "_BYTES", "_LENGTH", "_STRLEN", "_BUF_LEN", "_WCHAR_CAP", "_UTF8_CAP",
)
CONSTANT_K_SUFFIXES = ("BufferSize", "BufSize", "Bytes", "Length")
CAPACITY_FUNCTIONS = ("cplat_strcpy", "cplat_strcat", "cplat_snprintf", "cplat_vsnprintf")

K_NAME_RE = re.compile(r"^k[A-Z]\w*$")
IDENTIFIER_RE = re.compile(r"^[A-Za-z_]\w*$")
INTEGER_RE = re.compile(r"^(?:0[xX][0-9A-Fa-f]+|\d+)(?:[uU][lL]{0,2}|[lL]{1,2}[uU]?)?$")
ONE_RE = r"1(?:[uU][lL]{0,2}|[lL]{1,2}[uU]?)?"

ARRAY_RE = re.compile(
    r"(?<![\w.])(?P<prefix>(?:unsigned|signed)\s+)?(?P<type>char|wchar_t|WCHAR)\b"
    r"(?:\s+(?:const|volatile)\b)*\s+(?P<name>[A-Za-z_]\w*)\s*(?P<dims>(?:\[[^\[\]]*\]\s*)+)"
)
DIMENSION_RE = re.compile(r"\[([^\[\]]*)\]")
MINUS_ONE_RE = re.compile(r"(?<![\w.])([A-Za-z_]\w*)\s*-\s*" + ONE_RE + r"(?![\w.])")
PLUS_ONE_RE = re.compile(r"(?<![\w.])([A-Za-z_]\w*)\s*\+\s*" + ONE_RE + r"(?![\w.])")
ONE_PLUS_RE = re.compile(r"(?<![\w.])" + ONE_RE + r"\s*\+\s*([A-Za-z_]\w*)(?!\w)")
DEFINE_RE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)", re.MULTILINE)
CONST_RE = re.compile(r"\b(?:constexpr|const)\b[^;={}()]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*=")
ENUM_RE = re.compile(r"\benum\b[^;{}()]*\{")
CONSTANT_STYLE_RE = re.compile(r"^(?:[A-Z][A-Z0-9_]*|k[A-Z]\w*)$")
SIZEOF_RE = re.compile(r"\bsizeof\b")
CAPACITY_CALL_RE = re.compile(r"(?<![\w.])(" + "|".join(CAPACITY_FUNCTIONS) + r")\s*\(")
CAST_RE = re.compile(r"^(?:\(\s*[A-Za-z_][\w\s]*?\*?\s*\)\s*)+")
CAPACITY_CONSTANT_RE = re.compile(r"^[A-Z]\w*$")
PARAM_NAME_RE = re.compile(r"(?<![\w.>])(length|\w+_length|\w+_bytes)(_out)?\b(?=\s*[,;)\[])")
FUNCTION_NAME_RE = re.compile(r"(?<![\w.>])(length|\w+_length)(?=\s*\()")
# 初期化子付きの宣言と、範囲 for の宣言。
LOCAL_NAME_RE = re.compile(r"(?<![\w.>:])(length|\w+_length)(_out)?(?=\s*(?:=(?!=)|\{|:(?!:)))")
RAW_STRING_RE = re.compile(r'(?:u8|[uUL])?R"([^\s()\\]{0,16})\(.*?\)\1"', re.DOTALL)
TYPE_DEFINITION_RE = re.compile(r"\b(?:struct|union|class|enum)\b[^()=]*$")
PARAM_SEGMENT_RE = re.compile(
    r"^\s*(?P<words>(?:[A-Za-z_]\w*\s+)*[A-Za-z_]\w*)?\s*(?P<star>(?:\*\s*(?:const\s*|volatile\s*)*)*)$"
)
NOT_TYPE_WORDS = frozenset({
    "return", "case", "goto", "else", "do", "sizeof", "typeof", "new", "delete", "throw", "defined", "if", "while",
    "for", "switch", "typedef",
})
QUALIFIER_WORDS = frozenset({
    "const", "volatile", "static", "extern", "register", "struct", "union", "enum", "unsigned", "signed", "inline",
})
BUILTIN_TYPE_WORDS = frozenset({
    "int", "char", "long", "short", "unsigned", "signed", "float", "double", "void", "bool", "wchar_t",
    "DWORD", "WORD", "UINT", "ULONG", "LONG", "SIZE_T", "WCHAR", "BYTE", "HANDLE", "INT", "BOOL",
})


@dataclass(frozen=True)
class Finding:
    path: str
    line: int
    kind: str
    message: str

    def format(self) -> str:
        return f"{self.path}:{self.line}: {self.kind}: {self.message}"


@dataclass
class Comment:
    start: int  # 開始位置のオフセット
    end: int  # 終了位置の次のオフセット
    body: str  # 区切り文字を除いた本文


@dataclass
class Source:
    """コメントと文字列リテラルの中身を空白に置き換えたソース。行の位置は元のソースと同じである。"""

    code: str
    comments: list[Comment]
    line_starts: list[int]

    def line_of(self, offset: int) -> int:
        return bisect_right(self.line_starts, offset)


def blank(text: str) -> str:
    """改行以外を空白に置き換える。"""
    return "".join(ch if ch == "\n" else " " for ch in text)


def preprocess(text: str) -> Source:
    """コメントを空白に、文字列リテラルと文字リテラルの中身を空白に置き換える。"""
    out: list[str] = []
    comments: list[Comment] = []
    length = len(text)
    i = 0
    while i < length:
        ch = text[i]
        nxt = text[i + 1] if i + 1 < length else ""
        raw_string = RAW_STRING_RE.match(text, i) if ch in "RuUL" and not (i > 0 and is_word(text[i - 1])) else None
        if raw_string is not None:
            out.append(blank(raw_string.group()))
            i = raw_string.end()
        elif ch == "/" and nxt == "*":
            close = text.find("*/", i + 2)
            end = length if close < 0 else close + 2
            body_end = length if close < 0 else close
            comments.append(Comment(i, end, text[i + 2 : body_end]))
            out.append(blank(text[i:end]))
            i = end
        elif ch == "/" and nxt == "/":
            end = i
            while True:
                newline = text.find("\n", end)
                if newline < 0:
                    end = length
                    break
                end = newline
                if text[end - 1 : end] == "\\" or text[end - 2 : end] == "\\\r":
                    end += 1
                    continue
                break
            comments.append(Comment(i, end, text[i + 2 : end]))
            out.append(blank(text[i:end]))
            i = end
        elif ch == '"' or (ch == "'" and not is_digit_separator(text, i)):
            end = i + 1
            while end < length and text[end] != ch and text[end] != "\n":
                end += 2 if text[end] == "\\" else 1
            end = min(end, length)
            closed = end < length and text[end] == ch
            out.append(ch + blank(text[i + 1 : end]) + (ch if closed else ""))
            i = end + 1 if closed else end
        else:
            out.append(ch)
            i += 1
    code = "".join(out)
    line_starts = [0] + [m.end() for m in re.finditer("\n", text)]
    return Source(code=code, comments=comments, line_starts=line_starts)


def is_word(ch: str) -> bool:
    return ch.isalnum() or ch == "_"


def is_digit_separator(text: str, index: int) -> bool:
    """C++14 の桁区切り (1'000) の ' であるかを返す。"""
    start = index
    while start > 0 and (text[start - 1].isalnum() or text[start - 1] == "_"):
        start -= 1
    return start < index and text[start].isdigit()


def exception_notes(source: Source) -> tuple[dict[str, set[int]], list[tuple[int, str]]]:
    """例外の注記を読み、種別ごとの抑止する行と、理由のない注記 (行、種別) を返す。"""
    suppressed: dict[str, set[int]] = {}
    without_reason: list[tuple[int, str]] = []
    for comment in source.comments:
        collapsed = re.sub(r"\s*\n\s*\*?\s*", " ", comment.body).strip()
        position = collapsed.find(EXCEPTION_PREFIX)
        if position < 0:
            continue
        match = EXCEPTION_RE.search(collapsed[position:])
        if match is None:
            continue
        kind = match.group(1)
        reason = (match.group(2) or "").strip()
        first = source.line_of(comment.start)
        last = source.line_of(max(comment.start, comment.end - 1))
        if not reason:
            without_reason.append((first, kind))
            continue
        suppressed.setdefault(kind, set()).update(range(first, last + 2))
    return suppressed, without_reason


def match_close(code: str, open_index: int, open_char: str = "(", close_char: str = ")") -> int:
    """open_index の開き括弧に対応する閉じ括弧の位置を返す。なければ -1 を返す。"""
    depth = 0
    for position in range(open_index, len(code)):
        if code[position] == open_char:
            depth += 1
        elif code[position] == close_char:
            depth -= 1
            if depth == 0:
                return position
    return -1


def split_top_level(text: str) -> list[str]:
    parts: list[str] = []
    depth = 0
    current: list[str] = []
    for ch in text:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append("".join(current))
            current = []
            continue
        current.append(ch)
    parts.append("".join(current))
    return parts


def strip_outer_parentheses(expression: str) -> str:
    expression = expression.strip()
    while expression.startswith("(") and match_close(expression, 0) == len(expression) - 1:
        expression = expression[1:-1].strip()
    return expression


def is_sizeof_expression(expression: str) -> bool:
    """式の全体が sizeof の式 1 個であるかを返す。"""
    if not expression.startswith("sizeof"):
        return False
    rest = expression[len("sizeof") :].lstrip()
    if rest.startswith("("):
        return match_close(rest, 0) == len(rest) - 1
    return False


def has_size_suffix(name: str) -> bool:
    return name.endswith("_SIZE") if not K_NAME_RE.match(name) else name.endswith("Size")


def has_wchar_count_suffix(name: str) -> bool:
    return name.endswith("_WCHAR_COUNT") if not K_NAME_RE.match(name) else name.endswith("WcharCount")


def is_size_like(name: str) -> bool:
    return name.endswith(("_SIZE", "_WCHAR_COUNT")) or (
        K_NAME_RE.match(name) is not None and name.endswith(("Size", "WcharCount"))
    )


def is_length_like(name: str) -> bool:
    return name.endswith("_LEN") or (K_NAME_RE.match(name) is not None and name.endswith("Len"))


def has_constant_suffix(name: str) -> bool:
    if K_NAME_RE.match(name):
        return name.endswith(CONSTANT_K_SUFFIXES)
    return name.endswith(CONSTANT_SUFFIXES)


@dataclass
class Definitions:
    spans: list[tuple[int, int]]  # 定数の定義の範囲
    names: list[tuple[int, str]]  # (名前の位置、名前)

    def contains(self, offset: int) -> bool:
        return any(start <= offset < end for start, end in self.spans)


def find_definitions(code: str) -> Definitions:
    """#define、const / constexpr、enum の列挙子の定義の範囲と名前を集める。"""
    spans: list[tuple[int, int]] = []
    names: list[tuple[int, str]] = []

    for match in DEFINE_RE.finditer(code):
        end = match.end()
        while True:
            newline = code.find("\n", end)
            if newline < 0:
                end = len(code)
                break
            if code[:newline].rstrip(" \t\r").endswith("\\"):
                end = newline + 1
                continue
            end = newline
            break
        spans.append((match.start(), end))
        names.append((match.start(1), match.group(1)))

    for match in CONST_RE.finditer(code):
        name = match.group(1)
        if not CONSTANT_STYLE_RE.match(name):
            continue
        end = code.find(";", match.end())
        spans.append((match.start(), len(code) if end < 0 else end))
        names.append((match.start(1), name))

    for match in ENUM_RE.finditer(code):
        open_index = match.end() - 1
        close_index = match_close(code, open_index, "{", "}")
        if close_index < 0:
            continue
        spans.append((open_index, close_index))
        body = code[open_index + 1 : close_index]
        offset = open_index + 1
        for item in split_top_level(body):
            name_match = re.match(r"\s*([A-Za-z_]\w*)", item)
            if name_match:
                names.append((offset + name_match.start(1), name_match.group(1)))
            offset += len(item) + 1

    return Definitions(spans=spans, names=names)


def check_arrays(source: Source, spans: list[tuple[int, int]] | None = None) -> list[tuple[int, str, str]]:
    """文字配列の宣言を検査する。spans を渡すと、要素数の式の範囲を追加する。"""
    findings: list[tuple[int, str, str]] = []
    for match in ARRAY_RE.finditer(source.code):
        if spans is not None:
            spans.append(match.span("dims"))
        if match.group("prefix"):
            continue
        element = match.group("type")
        dimensions = DIMENSION_RE.findall(match.group("dims"))
        last = strip_outer_parentheses(dimensions[-1])
        if not last:
            continue
        line = source.line_of(match.start("dims"))
        array_name = match.group("name")
        if IDENTIFIER_RE.match(last):
            if last in ALLOWED_NAMES:
                continue
            if element == "char":
                if not has_size_suffix(last):
                    findings.append((line, "array-size-name", f"char の配列 {array_name} の要素数 {last} の末尾が _SIZE (k で始まる定数は Size) ではありません"))
            elif not has_wchar_count_suffix(last):
                findings.append((line, "wchar-count-name", f"{element} の配列 {array_name} の要素数 {last} の末尾が _WCHAR_COUNT (k で始まる定数は WcharCount) ではありません"))
            continue
        if INTEGER_RE.match(last) or is_sizeof_expression(last):
            continue
        compact = re.sub(r"\s+", " ", last)
        findings.append((line, "array-size-expression", f"{element} の配列 {array_name} の要素数が式です。式を値とする定数を定義してください: {compact}"))
    return findings


def check_size_minus_one(source: Source, definitions: Definitions) -> list[tuple[int, str, str]]:
    findings: list[tuple[int, str, str]] = []
    code = source.code
    for match in MINUS_ONE_RE.finditer(code):
        name = match.group(1)
        if name in ALLOWED_NAMES or not is_size_like(name) or definitions.contains(match.start()):
            continue
        findings.append((source.line_of(match.start(1)), "size-minus-one", f"{name} から 1 を引いています。定数の定義の中で長さの上限を定義してください"))
    for regex in (PLUS_ONE_RE, ONE_PLUS_RE):
        for match in regex.finditer(code):
            name = match.group(1)
            if name in ALLOWED_NAMES or not is_length_like(name) or definitions.contains(match.start()):
                continue
            findings.append((source.line_of(match.start(1)), "size-minus-one", f"{name} に 1 を足しています。定数の定義の中で容量を定義してください"))
    return findings


def check_constant_suffix(source: Source, definitions: Definitions) -> list[tuple[int, str, str]]:
    findings: list[tuple[int, str, str]] = []
    for offset, name in definitions.names:
        if name in ALLOWED_NAMES or not has_constant_suffix(name):
            continue
        findings.append((source.line_of(offset), "constant-suffix", f"定数 {name} の末尾の語が規則にありません。_SIZE、_LEN、_MAX_LEN などで表してください"))
    return findings


def is_declaration_segment(segment: str) -> bool:
    """名前の直前の文字列が、型の並び (宣言の先頭) であるかを返す。"""
    match = PARAM_SEGMENT_RE.match(segment)
    if match is None:
        return False
    words = (match.group("words") or "").split()
    if not words:
        return False
    if words[0] in NOT_TYPE_WORDS:
        return False
    if match.group("star"):
        type_words = [word for word in words if word not in QUALIFIER_WORDS] or words
        last = type_words[-1]
        return last in BUILTIN_TYPE_WORDS or last.endswith("_t") or words[0] in ("struct", "union", "enum")
    return True


def find_function_bodies(code: str) -> list[tuple[int, int]]:
    """関数の本体の範囲を返す。本体の中で定義した型の範囲は、メンバーの宣言であるため除く。"""
    # 前処理の指令は、波括弧の対応に数えない。
    code = re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", lambda match: blank(match.group()), code, flags=re.MULTILINE)
    bodies: list[tuple[int, int]] = []
    stack: list[bool] = []  # 開いている波括弧の内側が、関数の本体であるか
    opened = 0
    header_start = 0
    for match in re.finditer(r"[{};]", code):
        position = match.start()
        ch = match.group()
        if ch != ";":
            if stack and stack[-1]:
                bodies.append((opened, position))
            if ch == "{":
                header = code[header_start:position]
                if TYPE_DEFINITION_RE.search(header):
                    stack.append(False)
                else:
                    stack.append(bool(stack and stack[-1]) or ("(" in header and "=" not in header.split("(")[0]))
            elif stack:
                stack.pop()
            opened = position + 1
        header_start = position + 1
    return bodies


def simplify_type(segment: str) -> str:
    """型の並びから、名前空間やクラスの修飾と、テンプレートの引数を除く。"""
    previous = None
    while previous != segment:
        previous = segment
        segment = re.sub(r"<[^<>]*>", " ", segment)
    return re.sub(r"(?:\w+\s*)?::\s*", "", segment)


def declares_name(code: str, start: int) -> bool:
    """start にある名前が、宣言される名前であるかを返す。同じ宣言の 2 個目以降の名前を含む。"""
    boundary = max(code.rfind(ch, 0, start) for ch in ";{}(,")
    segment = code[boundary + 1 : start]
    if is_declaration_segment(simplify_type(segment.replace("&", " "))):
        return True
    if boundary < 0 or code[boundary] != "," or segment.strip(" \t\n*"):
        return False
    first = max(code.rfind(ch, 0, boundary) for ch in ";{}") + 1
    statement = code[first:boundary]
    if statement.count("(") != statement.count(")"):
        return False
    name = re.search(r"\w+(?=\s*(?:[=,\[(]|$))", statement)
    return name is not None and is_declaration_segment(simplify_type(statement[: name.start()]))


def is_parameter_list(code: str, start: int) -> bool:
    """start を囲む最も内側の丸括弧が、関数の引数の並びであるかを返す。制御文の括弧は含まない。"""
    depth = 0
    for position in range(start - 1, -1, -1):
        ch = code[position]
        if ch in ";{}":
            return False
        if ch == ")":
            depth += 1
        elif ch == "(":
            if depth == 0:
                return re.search(r"\b(?:for|if|while|switch)\s*$", code[:position][-16:]) is None
            depth -= 1
    return False


def check_function_name(source: Source) -> list[tuple[int, str, str]]:
    findings: list[tuple[int, str, str]] = []
    code = source.code
    for match in FUNCTION_NAME_RE.finditer(code):
        line_start = source.line_starts[source.line_of(match.start()) - 1]
        if code[line_start : match.start()].lstrip().startswith("#"):
            continue
        boundary = max(code.rfind(ch, 0, match.start()) for ch in ";{}(,)#")
        # 前の行の前処理の指令は、宣言の一部ではない。
        segment = code[boundary + 1 : match.start()] if boundary < 0 or code[boundary] != "#" else code[line_start : match.start()]
        if not is_declaration_segment(simplify_type(segment)):
            continue
        name = match.group(1)
        findings.append((source.line_of(match.start()), "function-name", f"関数 {name} の末尾の語が規則にありません。_len、_size、_count などで表してください"))
    return findings


def check_param_suffix(source: Source) -> list[tuple[int, str, str]]:
    """引数、メンバー、ローカル変数の宣言の名前を検査する。"""
    findings: list[tuple[int, str, str]] = []
    code = source.code
    bodies = find_function_bodies(code)
    starts = [start for start, _ in bodies]

    def is_local(position: int) -> bool:
        index = bisect_right(starts, position) - 1
        return index >= 0 and position < bodies[index][1] and not is_parameter_list(code, position)

    def add_local(match: re.Match[str]) -> None:
        name = match.group(1) + (match.group(2) or "")
        findings.append((source.line_of(match.start()), "local-name", f"ローカル変数 {name} の末尾の語が規則にありません。_len、_size、_count などで表してください"))

    for match in LOCAL_NAME_RE.finditer(code):
        if is_local(match.start()) and declares_name(code, match.start()):
            add_local(match)
    for match in PARAM_NAME_RE.finditer(code):
        line_start = source.line_starts[source.line_of(match.start()) - 1]
        if code[line_start : match.start()].lstrip().startswith("#"):
            continue
        boundary = max(code.rfind(ch, 0, match.start()) for ch in ";{}(,")
        segment = code[boundary + 1 : match.start()]
        is_length = match.group(1).endswith("length")
        if is_length and is_local(match.start()):
            if declares_name(code, match.start()):
                add_local(match)
            continue
        if not is_declaration_segment(segment):
            continue
        name = match.group(1) + (match.group(2) or "")
        findings.append((source.line_of(match.start()), "param-suffix", f"{name} の末尾の語が規則にありません。_size、_len、_capacity、_count などで表してください"))
    return findings


def check_countof_idiom(source: Source) -> list[tuple[int, str, str]]:
    findings: list[tuple[int, str, str]] = []
    code = source.code
    for match in SIZEOF_RE.finditer(code):
        open_index = code.find("(", match.end())
        if open_index < 0 or code[match.end() : open_index].strip():
            continue
        close_index = match_close(code, open_index)
        if close_index < 0:
            continue
        rest = code[close_index + 1 :]
        divide = re.match(r"\s*/\s*sizeof\s*\(", rest)
        if divide is None:
            continue
        second_open = close_index + 1 + divide.end() - 1
        second_close = match_close(code, second_open)
        if second_close < 0:
            continue
        array = re.sub(r"\s+", "", code[open_index + 1 : close_index])
        element = re.sub(r"\s+", "", code[second_open + 1 : second_close])
        if array and element in (f"{array}[0]", f"*{array}", "wchar_t"):
            findings.append((source.line_of(match.start()), "countof-idiom", f"sizeof({array}) / sizeof({element}) は CPLAT_COUNTOF({array}) で書いてください"))
    return findings


def check_capacity_constant(source: Source) -> list[tuple[int, str, str]]:
    findings: list[tuple[int, str, str]] = []
    code = source.code
    for match in CAPACITY_CALL_RE.finditer(code):
        open_index = match.end() - 1
        close_index = match_close(code, open_index)
        if close_index < 0:
            continue
        arguments = split_top_level(code[open_index + 1 : close_index])
        if len(arguments) < 2:
            continue
        capacity = CAST_RE.sub("", arguments[1].strip(), count=1).strip()
        if CAPACITY_CONSTANT_RE.match(capacity) and capacity not in ALLOWED_NAMES:
            findings.append((source.line_of(match.start()), "capacity-constant", f"{match.group(1)} の容量に定数 {capacity} を渡しています。配列が見える場所では sizeof(配列) を渡してください"))
    return findings


def is_mock_path(path: Path) -> bool:
    """framework/testfw の mock のファイルであるかを返す。"""
    parts = path.parts
    for index in range(len(parts) - 3):
        if parts[index] != "framework" or parts[index + 1] != "testfw":
            continue
        if parts[index + 2] == "libsrc" and parts[index + 3].startswith("mock_"):
            return True
        if parts[index + 2] == "include" and parts[index + 3].startswith("mock_") and parts[index + 3].endswith(".h"):
            return True
    return False


def check_text(text: str, display: str = "", is_mock: bool = False) -> list[Finding]:
    """ソース 1 個を検査し、行の順に検出結果を返す。"""
    source = preprocess(text)
    definitions = find_definitions(source.code)
    raw: list[tuple[int, str, str]] = []
    declaration_spans: list[tuple[int, int]] = []
    raw += check_arrays(source, declaration_spans)
    # 配列の宣言の要素数の式は array-size-expression で報告するため、size-minus-one では重ねて報告しない。
    definitions.spans.extend(declaration_spans)
    raw += check_size_minus_one(source, definitions)
    raw += check_constant_suffix(source, definitions)
    if not is_mock:
        raw += check_param_suffix(source)
        raw += check_function_name(source)
    raw += check_countof_idiom(source)
    raw += check_capacity_constant(source)

    suppressed, without_reason = exception_notes(source)
    findings = {
        Finding(display, line, kind, message)
        for line, kind, message in raw
        if line not in suppressed.get(kind, set())
    }
    for line, kind in without_reason:
        findings.add(Finding(display, line, "exception-without-reason", f"例外の注記 ({kind}) に理由がありません。「- 理由」を書いてください"))
    return sorted(findings, key=lambda finding: (finding.line, finding.kind, finding.message))


class TargetSelector:
    """対象ファイルの条件 (Git が追跡している、または追跡していない場合は ignore の対象外、シンボリック リンクでない、第三者の app でない) を判定する。"""

    def __init__(self) -> None:
        self._repositories: dict[str, Path | None] = {}
        self._included: dict[Path, set[str] | None] = {}

    def is_target(self, path: Path) -> bool:
        absolute = Path(os.path.abspath(path))
        if absolute.suffix not in SOURCE_SUFFIXES or is_third_party(absolute) or absolute.is_symlink():
            return False
        repository = self._repository_of(absolute.parent)
        if repository is None:
            return True
        files = self._files_of(repository)
        return files is None or absolute.relative_to(repository).as_posix() in files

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

    def _files_of(self, repository: Path) -> set[str] | None:
        """追跡しているファイルと、追跡していない ignore 対象外のファイルから、追跡している ignore 対象を除いた集合。

        Git の一覧を取得できない場合 (有効なリポジトリでない .git がある場合など) は None を返す。
        """
        if repository not in self._included:
            try:
                listed = run_git(repository, ["ls-files", "-z", "-c", "-o", "--exclude-standard"])
                ignored = run_git(repository, ["ls-files", "-z", "-c", "-i", "--exclude-standard"])
            except (OSError, subprocess.CalledProcessError):
                self._included[repository] = None
            else:
                ignored_names = {name for name in ignored.split("\0") if name}
                self._included[repository] = {name for name in listed.split("\0") if name and name not in ignored_names}
        return self._included[repository]


def run_git(repository: Path, arguments: list[str]) -> str:
    completed = subprocess.run(["git", "-C", str(repository), *arguments], capture_output=True, check=True)
    return completed.stdout.decode("utf-8")


def is_third_party(path: Path) -> bool:
    parts = path.parts
    if any(parts[index] == "app" and parts[index + 1] in THIRD_PARTY_APPS for index in range(len(parts) - 1)):
        return True
    return any(
        parts[index : index + len(excluded)] == excluded
        for excluded in THIRD_PARTY_FRAMEWORK_PATHS
        for index in range(len(parts) - len(excluded) + 1)
    )


def default_roots() -> list[Path]:
    roots: list[Path] = []
    app_root = WORKSPACE_ROOT / "app"
    if app_root.is_dir():
        for app in sorted(app_root.iterdir()):
            if app.name in THIRD_PARTY_APPS:
                continue
            roots.extend(app / name for name in ("prod", "test") if (app / name).is_dir())
    roots.extend(WORKSPACE_ROOT / "framework" / name for name in FRAMEWORK_TARGETS if (WORKSPACE_ROOT / "framework" / name).is_dir())
    return roots


def collect_targets(paths: list[str], selector: TargetSelector) -> tuple[list[tuple[str, Path]], list[str]]:
    """(表示するパス、ファイル) の組と、存在しない引数を返す。"""
    if paths:
        roots = [(name, Path(name)) for name in paths]
    else:
        roots = [(os.path.relpath(root), root) for root in default_roots()]
    targets: list[tuple[str, Path]] = []
    missing: list[str] = []
    for display, root in roots:
        if root.is_dir() and not root.is_symlink():
            for directory, subdirectories, files in os.walk(root):
                subdirectories[:] = sorted(name for name in subdirectories if name not in SKIPPED_DIRECTORIES)
                for file_name in sorted(files):
                    candidate = Path(directory) / file_name
                    if selector.is_target(candidate):
                        targets.append((os.path.join(display, os.path.relpath(candidate, root)), candidate))
        elif root.exists():
            if selector.is_target(root):
                targets.append((display, root))
        else:
            missing.append(display)
    return targets, missing


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="文字列の大きさを表す名前と書き方の規則 (R7) に反する箇所を検出します。")
    parser.add_argument("paths", nargs="*", help="対象のファイルまたはディレクトリ (省略時は適用範囲の全体)")
    args = parser.parse_args(argv)

    targets, missing = collect_targets(args.paths, TargetSelector())
    if missing:
        for name in missing:
            print(f"{name}: 存在しません", file=sys.stderr)
        return 2

    found = 0
    for display, path in targets:
        text = path.read_text(encoding="utf-8")
        for finding in check_text(text, display, is_mock_path(Path(os.path.abspath(path)))):
            print(finding.format())
            found += 1
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
