#!/usr/bin/env python3
"""C / C++ ソースで、処理を区切る空行がない箇所を検出し、必要に応じて挿入する。

判定規則の正本は app/general/docs/coding-guideline.md の「処理を区切る空行」節、
Doxygen の誘導マーカーの規則の正本は app/general/docs/doxygen-comment-guideline.md の「定義側の誘導マーカー」節である。

検出する種別:
    after-block            閉じ波括弧 (do 文の末尾を含む) の後に、同じ字下げで次の文が続く
    before-block           通常の文の後に、同じ字下げでブロックが続く
    comment                前置コメントの直前が空行でない
    final-return           関数末尾の return の直前が空行でない
    comment-before-else    閉じ波括弧と else の間にコメントがある。間に空行がある場合を含む (--fix では直さない)
    doxygen-marker-blank   Doxygen の誘導マーカーの次の行が空行でない
    comment-before-marker  Doxygen の誘導マーカーの直前に通常のブロック コメントがある (--fix では直さない)

次のコメントは、下の処理を説明する前置コメントではないため、comment の対象にしない。
    - サブ手順の範囲の終わり ([サブ手順終了]) と、関数の閉じ波括弧の直後のサブ手順の参照 ([サブ手順参照 ...])
    - 行末のコメントの下に桁をそろえて続けたコメント

対象を省略すると、Git で追跡されている第一者の .c / .h / .cc の全体を対象にする。
既定では検出結果を出力し、1 件以上あれば終了コード 1 を返す。--fix を指定すると空行を挿入する。
対象の一覧を取得できない場合は、終了コード 2 を返す。
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass, field
import os
from pathlib import Path
import re
import subprocess
import sys
import unicodedata


WORKSPACE_ROOT = Path(__file__).resolve().parents[3]
# 引数を省略したときの対象。app が取得する第三者のソースは Git で追跡されない。サブモジュールの gtest だけを除く。
THIRD_PARTY_PREFIX = "framework/testfw/gtest/"
DEFAULT_PATHSPECS = tuple(
    pattern
    for suffix in ("c", "h", "cc")
    for pattern in (f"app/*.{suffix}", f"framework/testfw/*.{suffix}")
)
SOURCE_SUFFIXES = (".c", ".h", ".cc")
DOXYGEN_MARKER = "/* Doxygen コメントは、宣言に記載 */"
NO_FIX_KINDS = frozenset({"comment-before-else", "comment-before-marker"})
CONTROL_KEYWORDS = ("if", "else", "for", "while", "switch", "do")
CONTROL_RE = re.compile(r"^(if|for|while|switch|do)\b")
LABEL_RE = re.compile(r"^(case\b.*|default\s*|[A-Za-z_]\w*\s*):$")
SUBPROCEDURE_END_RE = re.compile(r"^//\s*\[サブ手順終了\]")
SUBPROCEDURE_REFERENCE_RE = re.compile(r"^//\s*\[サブ手順参照\s")
# 生文字列を、コメント、文字列、文字リテラルの中のものと区別して見つける。
RAW_STRING_RE = re.compile(
    r'(?P<other>//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|(?<![0-9A-Za-z_])\'(?:\\.|[^\'\\\n])*\')'
    r'|(?<![0-9A-Za-z_])(?:u8|[uUL])?R"(?P<delimiter>[^\s()\\]{0,16})\(.*?\)(?P=delimiter)"',
    re.DOTALL,
)
DO_WHILE_END_RE = re.compile(r"^\}\s*while\s*\(.*\)\s*;$")


@dataclass
class Line:
    """1 行分の字句解析の結果。"""

    text: str
    code: str = ""  # コメントと文字列の中身を除いたコード部分
    trailing_comment_column: int = -1  # コードの後ろに // のコメントがある場合の、コメントの開始の桁
    indent: int = 0
    starts_in_comment: bool = False  # 行頭がブロック コメントの途中
    ends_regular_block_comment: bool = False  # 通常のブロック コメント (/* で始まり /** ではない) がこの行で終わる
    is_preprocessor: bool = False  # 前処理指令の行 (継続行を含む)
    paren_depth_at_start: int = 0
    closes: str | None = None  # 行頭の '}' が閉じたブロックの種類


@dataclass
class Block:
    """開いている波括弧の情報。"""

    kind: str  # function / control / aggregate
    header: str
    header_line: int
    is_do: bool = False


@dataclass
class Function:
    """関数本体の情報。"""

    open_line: int
    statements: int = 0
    last_statement_line: int = -1
    last_statement_start: int = -1
    last_is_return: bool = False


@dataclass
class Analysis:
    lines: list[Line]
    statement_start: dict[int, int] = field(default_factory=dict)  # 文の終わりの行 -> 文の開始行
    statement_text: dict[int, str] = field(default_factory=dict)  # 文の終わりの行 -> 文のコード
    block_headers: dict[int, tuple[str, str]] = field(default_factory=dict)  # 見出しの開始行 -> (種類, 見出し)
    final_returns: list[tuple[int, int]] = field(default_factory=list)  # (return の開始行, 関数の文の数)


def display_width(text: str) -> int:
    """clang-format と同じく、全角の文字を 2 桁として数えた幅を返す。"""
    return sum(2 if unicodedata.east_asian_width(ch) in "WF" else 1 for ch in text)


def mask_raw_strings(text: str) -> str:
    """生文字列を、行数と位置を保ったまま、引用符と波括弧を含まない文字へ置き換える。"""
    return RAW_STRING_RE.sub(
        lambda match: match.group() if match.group("other") is not None else re.sub(r"[^\n]", "x", match.group()), text,
    )


def analyze(text: str) -> Analysis:
    """ソース全体を字句解析し、行ごとの情報と文、ブロック、関数の境界を求める。"""
    raw_lines = mask_raw_strings(text).split("\n")
    lines = [Line(text=raw) for raw in raw_lines]
    result = Analysis(lines=lines)

    in_comment = False
    comment_is_regular = False  # 現在開いているブロック コメントが /* で始まり /** ではない
    in_preprocessor = False
    paren_depth = 0
    stack: list[Block] = []
    functions: list[Function] = []
    pending = ""  # 直前の境界 (';'、'{'、'}') から続くコード
    pending_start = -1
    skip_semicolon_count = False  # do 文の末尾の ';' を文として数えない
    # 関数内の #if の分岐ごとに文を数えるため、分岐の開始時点の文の数を積む
    branch_counts: list[int] = []

    def current_function() -> Function | None:
        for block in reversed(stack):
            if block.kind == "function":
                return functions[-1]
        return None

    def at_function_body() -> bool:
        return bool(stack) and stack[-1].kind == "function"

    for index, line in enumerate(lines):
        raw = line.text
        line.indent = len(raw) - len(raw.lstrip(" "))
        line.starts_in_comment = in_comment
        line.paren_depth_at_start = paren_depth
        stripped = raw.strip()

        if not in_comment and (in_preprocessor or stripped.startswith("#")):
            if not in_preprocessor and at_function_body():
                directive = stripped[1:].lstrip().split(" ")[0]
                func = functions[-1]
                if directive.startswith("if"):
                    branch_counts.append(func.statements)
                elif directive in ("elif", "else") and branch_counts:
                    func.statements = branch_counts[-1]
                elif directive == "endif" and branch_counts:
                    branch_counts.pop()
            line.is_preprocessor = True
            in_preprocessor = raw.rstrip().endswith("\\")
            continue

        code_chars: list[str] = []
        ended_regular_block_comment = False
        i = 0
        quote = ""
        while i < len(raw):
            ch = raw[i]
            nxt = raw[i + 1] if i + 1 < len(raw) else ""
            if in_comment:
                if ch == "*" and nxt == "/":
                    in_comment = False
                    ended_regular_block_comment = comment_is_regular
                    comment_is_regular = False
                    i += 2
                    continue
                i += 1
                continue
            if quote:
                if ch == "\\":
                    i += 2
                    continue
                if ch == quote:
                    quote = ""
                    code_chars.append(ch)
                i += 1
                continue
            if ch == "/" and nxt == "*":
                in_comment = True
                third = raw[i + 2] if i + 2 < len(raw) else ""
                comment_is_regular = third != "*"
                i += 2
                continue
            if ch == "/" and nxt == "/":
                ended_regular_block_comment = False
                if "".join(code_chars).strip():
                    line.trailing_comment_column = display_width(raw[:i])
                break
            if ch in ("'", '"'):
                quote = ch
                code_chars.append(ch)
                i += 1
                continue

            code_chars.append(ch)
            if ch.isspace() and not pending.strip():
                i += 1
                continue
            if not pending.strip() and not ch.isspace():
                pending_start = index
            if ch == "(":
                paren_depth += 1
            elif ch == ")":
                paren_depth = max(0, paren_depth - 1)
            if ch == "{" and paren_depth == 0:
                header = pending.strip()
                kind = classify_block(header, stack)
                is_do = header == "do" or header.endswith(" do")
                if kind == "control" and at_function_body() and not header.startswith("else"):
                    func = current_function()
                    if func is not None:
                        func.statements += 1
                        func.last_is_return = False
                        func.last_statement_line = index
                if kind == "function":
                    functions.append(Function(open_line=index))
                header_line = pending_start if header else index
                result.block_headers.setdefault(header_line, (kind, header))
                stack.append(Block(kind=kind, header=header, header_line=header_line, is_do=is_do))
                pending = ""
                pending_start = -1
            elif ch == "}" and paren_depth == 0:
                closed = stack.pop() if stack else Block(kind="aggregate", header="", header_line=index)
                if code_chars and "".join(code_chars).strip() == "}" and line.closes is None:
                    line.closes = closed.kind
                if closed.kind == "function" and functions:
                    func = functions[-1]
                    if func.last_is_return:
                        result.final_returns.append((func.last_statement_start, func.statements))
                if closed.is_do:
                    skip_semicolon_count = True
                pending = ""
                pending_start = -1
            elif ch == ";" and paren_depth == 0:
                statement = (pending + ";").strip()
                start = pending_start if pending_start >= 0 else index
                result.statement_start[index] = start
                result.statement_text[index] = statement
                if at_function_body():
                    func = functions[-1]
                    if skip_semicolon_count:
                        skip_semicolon_count = False
                    else:
                        func.statements += 1
                    func.last_statement_line = index
                    func.last_statement_start = start
                    func.last_is_return = re.match(r"^return\b", statement) is not None
                elif skip_semicolon_count:
                    skip_semicolon_count = False
                pending = ""
                pending_start = -1
            else:
                pending += ch
            i += 1
        if quote:
            quote = ""
        line.code = "".join(code_chars).strip()
        line.ends_regular_block_comment = ended_regular_block_comment and not in_comment and not line.code
        if pending.strip():
            pending += " "
    return result


def classify_block(header: str, stack: list[Block]) -> str:
    """'{' の前の見出しから、ブロックの種類を決める。"""
    inside_function = any(block.kind == "function" for block in stack)
    if inside_function:
        if header == "" or CONTROL_RE.match(header) or header.startswith("else") or header.endswith(":"):
            return "control"
        return "aggregate"
    if "(" in header and "=" not in header.split("(")[0] and not re.match(r"^(struct|union|enum|typedef)\b", header):
        return "function"
    return "aggregate"


def assigned_lvalue(statement: str) -> str | None:
    """文が代入 (初期化子付きの宣言を含む) であれば、代入先の式を返す。"""
    depth = 0
    for pos, ch in enumerate(statement):
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif ch == "=" and depth == 0:
            before = statement[pos - 1] if pos > 0 else ""
            after = statement[pos + 1] if pos + 1 < len(statement) else ""
            # ==、!=、<=、>= は比較であり、<<= と >>= は代入である
            if after == "=":
                continue
            if before and before in "=!<>" and not statement[:pos].endswith(("<<", ">>")):
                continue
            left = statement[:pos].rstrip("+-*/%&|^<> \t")
            match = re.search(r"([A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*|\s*\[[^\]]*\])*)\s*$", left)
            return re.sub(r"\s+", "", match.group(1)) if match else None
    return None


def block_condition(header: str) -> str | None:
    """if、while、switch の式と、for の条件を返す。do 文と、その他のブロックは None を返す。"""
    match = re.match(r"^(if|while|switch|for)\s*\(", header)
    if not match:
        return None
    start = header.index("(", match.start(1))
    depth = 0
    for pos in range(start, len(header)):
        if header[pos] == "(":
            depth += 1
        elif header[pos] == ")":
            depth -= 1
            if depth == 0:
                inner = header[start + 1 : pos]
                if match.group(1) == "for":
                    parts = split_top_level(inner, ";")
                    return parts[1] if len(parts) == 3 else inner
                return inner
    return header[start + 1 :]


def uses_lvalue(condition: str, lvalue: str) -> bool:
    """条件式に代入先の式が現れるかを、空白を除いて判定する。"""
    compact = re.sub(r"\s+", "", condition)
    return re.search(r"(?<![\w.>])" + re.escape(lvalue) + r"(?![\w\[])", compact) is not None


def split_top_level(text: str, separator: str) -> list[str]:
    parts = []
    depth = 0
    current = ""
    for ch in text:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == separator and depth == 0:
            parts.append(current)
            current = ""
            continue
        current += ch
    parts.append(current)
    return parts


def is_comment_start(line: Line) -> bool:
    stripped = line.text.strip()
    return not line.starts_in_comment and not line.code and stripped.startswith(("/*", "//"))


def is_comment_line(line: Line) -> bool:
    stripped = line.text.strip()
    return line.starts_in_comment or (not line.code and stripped.startswith(("/*", "//", "*")))


def is_attached_to_code_above(line: Line, previous: Line) -> bool:
    """コメント行が、下の処理ではなく、直前の行のコードに付くかを返す。"""
    stripped = line.text.strip()
    if SUBPROCEDURE_END_RE.match(stripped):
        return True
    if SUBPROCEDURE_REFERENCE_RE.match(stripped) and previous.closes == "function":
        return True
    # 行末のコメントの下に桁をそろえて続けたコメントは、行末のコメントの続きである。
    return stripped.startswith("//") and line.indent == previous.trailing_comment_column


def is_doxygen_marker(line: Line) -> bool:
    return (
        not line.starts_in_comment
        and not line.is_preprocessor
        and not line.code
        and line.text.strip() == DOXYGEN_MARKER
    )


def is_comment_before_else(lines: list[Line], index: int) -> bool:
    """コメントの開始行の後ろの最初のコード行が else で始まるかを返す。

    直前の行が空行であるかは見ない。空行を挟む場合も、挟まない場合と同じ条件で判定する。
    """
    cur = lines[index]
    prev = lines[index - 1]
    if not cur.text.strip() or is_doxygen_marker(prev):
        return False
    if cur.is_preprocessor or prev.is_preprocessor or cur.starts_in_comment:
        return False
    if not is_comment_start(cur):
        return False
    if is_doxygen_marker(cur) and prev.ends_regular_block_comment:
        return False
    if cur.paren_depth_at_start > 0:
        return False
    following = index
    while following < len(lines) and (is_comment_line(lines[following]) or not lines[following].text.strip()):
        following += 1
    return following < len(lines) and re.match(r"^else\b", lines[following].code) is not None


def find_gaps(text: str) -> list[tuple[int, str]]:
    """空行を挿入すべき位置 (挿入後に空行の次になる行の 0 始まりの番号) と種別を返す。"""
    analysis = analyze(text)
    lines = analysis.lines
    gaps: dict[int, str] = {}

    def add(index: int, kind: str) -> None:
        gaps.setdefault(index, kind)

    final_return_counts = dict(analysis.final_returns)

    for index in range(1, len(lines)):
        cur = lines[index]
        prev = lines[index - 1]
        if not cur.text.strip() or not prev.text.strip():
            # 隣り合う 2 行のどちらかが空行のときは、comment-before-else 以外を検査しない。
            # 直前が空行のコメント開始行も、空行を挟まない場合と同じ条件で報告する。
            if not prev.text.strip() and is_comment_before_else(lines, index):
                add(index, "comment-before-else")
            continue
        if is_doxygen_marker(prev):
            add(index, "doxygen-marker-blank")
            continue
        if cur.is_preprocessor or prev.is_preprocessor:
            continue
        if cur.starts_in_comment:
            continue

        # 前置コメントの直前
        if is_comment_start(cur):
            if is_doxygen_marker(cur) and prev.ends_regular_block_comment:
                add(index, "comment-before-marker")
                continue
            if cur.paren_depth_at_start > 0:
                continue
            # 閉じ波括弧と else の間のコメントは、間に空行があっても、空行の挿入では直せないため別の種別とする。
            if is_comment_before_else(lines, index):
                add(index, "comment-before-else")
                continue
            if is_comment_line(prev) or prev.code.endswith("{") or LABEL_RE.match(prev.code):
                continue
            if is_attached_to_code_above(cur, prev):
                continue
            add(index, "comment")
            continue

        # 閉じ波括弧の後
        if (prev.code == "}" and prev.closes == "control") or DO_WHILE_END_RE.match(prev.code):
            if cur.indent == prev.indent and not re.match(r"^(\}|else\b|while\b)", cur.code) and not LABEL_RE.match(cur.code):
                add(index, "after-block")
            continue

        # 通常の文の後のブロック。ラベルは文と字下げが異なる行であり、対象にしない。
        if LABEL_RE.match(cur.code):
            continue
        header = analysis.block_headers.get(index)
        if header and header[0] == "control" and prev.code.endswith(";") and not prev.code.startswith("}"):
            start = analysis.statement_start.get(index - 1, index - 1)
            if lines[start].indent != cur.indent:
                continue
            # 直前の文で代入した値をブロックの条件で判定する場合は、取得と判定のまとまりとして詰める
            lvalue = assigned_lvalue(analysis.statement_text.get(index - 1, ""))
            condition = block_condition(header[1])
            if lvalue and condition is not None and uses_lvalue(condition, lvalue):
                continue
            add(index, "before-block")
            continue

        # 関数末尾の return
        if index in final_return_counts:
            if prev.code.endswith("{") or is_comment_line(prev) or LABEL_RE.match(prev.code):
                continue
            if final_return_counts[index] <= 2 and not prev.code.startswith("}"):
                continue
            add(index, "final-return")

    return sorted(gaps.items())


def insert_gaps(text: str, gaps: list[tuple[int, str]]) -> str:
    lines = text.split("\n")
    for index, kind in sorted(gaps, reverse=True):
        if kind in NO_FIX_KINDS:
            continue
        lines.insert(index, "")
    return "\n".join(lines)


def default_files() -> list[Path]:
    """Git で追跡されている第一者のソースを、サブモジュールを含めて返す。"""
    result = subprocess.run(
        ["git", "-C", str(WORKSPACE_ROOT), "ls-files", "-z", "--recurse-submodules", "--", *DEFAULT_PATHSPECS],
        capture_output=True,
        check=False,
    )
    if result.returncode != 0:
        raise OSError("git ls-files に失敗しました: " + result.stderr.decode("utf-8", "replace").strip())
    names = sorted(name for name in result.stdout.decode("utf-8").split("\0") if name and not name.startswith(THIRD_PARTY_PREFIX))
    # 作業ツリーで削除したファイルと、ほかのソースへのシンボリック リンクは対象にしない。
    paths = [WORKSPACE_ROOT / name for name in names]
    return [Path(os.path.relpath(path)) for path in paths if path.is_file() and not path.is_symlink()]


def collect_files(paths: list[str]) -> list[Path]:
    files: list[Path] = []
    for name in paths:
        path = Path(name)
        if path.is_dir():
            files.extend(sorted(p for p in path.rglob("*") if p.is_file() and p.suffix in SOURCE_SUFFIXES))
        else:
            files.append(path)
    return files


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="処理を区切る空行がない箇所を検出し、必要に応じて挿入します。")
    parser.add_argument("paths", nargs="*", help="対象のファイルまたはディレクトリ (省略時は第一者のソースの全体)")
    parser.add_argument("--fix", action="store_true", help="空行がない箇所に空行を挿入する")
    args = parser.parse_args(argv)

    try:
        files = collect_files(args.paths) if args.paths else default_files()
    except OSError as error:
        print(f"エラー: {error}", file=sys.stderr)
        return 2

    found = 0
    for path in files:
        text = path.read_text(encoding="utf-8")
        gaps = find_gaps(text)
        if not gaps:
            continue
        if args.fix:
            fixed_count = sum(1 for _, kind in gaps if kind not in NO_FIX_KINDS)
            if fixed_count == 0:
                continue
            path.write_text(insert_gaps(text, gaps), encoding="utf-8", newline="\n")
            print(f"{path}: {fixed_count} 件の空行を挿入しました")
            continue
        lines = text.split("\n")
        for index, kind in gaps:
            print(f"{path}:{index + 1}: {kind}: {lines[index].strip()}")
        found += len(gaps)
    if args.fix:
        return 0
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
