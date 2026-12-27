#!/usr/bin/env python3
"""テスト ファイルのタグの不足と、タグの置き場所の誤りを検査し、必要に応じてタグを移す。

検査する内容は次のとおりである。

- framework/docsfw/bin_internal/text_style_jp_frontends.py が判定する、確認のタグ、フェーズのコメント、
  サブ手順の参照などの不足 (``text_style_jp.py --mode cpp --dry-run`` と同じ判定)
- このファイルが判定する、タグの置き場所と種類
    test-comment-folded-by-tag      タグを除けば 1 行に収まるのに、折り返されている文
    test-comment-too-long-trailing  行末のタグが 120 桁を超える文
    test-comment-below-statement    行末のコメントの下に桁をそろえて続けたコメントに、タグが付く文
    test-comment-unknown-tag        使えないタグ ([手順 回数=4]、[手順_2] など)

タグの規則は framework/testfw/docs/about-test-phase.md を参照。

--fix を指定すると、置き場所の指摘のタグを文の直前の行へ移し、変更したファイルに clang-format をかける。
折り返された文とタグが 1 行で 120 桁に収まる場合は、タグを行末に残して 1 行に直す。
対象がなくなるまで繰り返す。タグの不足と、使えないタグは直さない。
移した後に残った指摘を出力し、終了コードは残った指摘の有無で決める。
--fix には clang-format が必要である。ない場合は、どのファイルも変えずに終了する。

使い方:
  check_test_comments.py            app/*/test/ と framework/testfw/test/ の Git 管理下の .cc と .h を検査する
  check_test_comments.py PATH ...   指定したファイル、またはディレクトリの配下の .cc と .h を検査する
  check_test_comments.py --fix ...  タグを移してから検査する

終了コード: 0 は指摘なし、1 は指摘あり、2 は検査または修正を実行できなかったこと。
"""

from __future__ import annotations

import argparse
from bisect import bisect_left
from dataclasses import dataclass
from pathlib import Path
import re
import shutil
import subprocess
import sys

# 埋め込み版 Python (._pth) はスクリプトのディレクトリを sys.path に入れないため、明示的に追加する。
# see: app/general/docs/python-import-path-guideline.md
sys.path.insert(0, str(Path(__file__).resolve().parent))
WORKSPACE_ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(WORKSPACE_ROOT / "framework" / "docsfw" / "bin_internal"))
sys.path.insert(0, str(WORKSPACE_ROOT / "framework" / "testfw" / "bin_internal"))

from check_c_blank_lines import display_width
from test_summary import CHECK, TAG, TAG_START
from text_style_jp_engine import DiagnosticCollector
import text_style_jp_frontends as frontends


SOURCE_SUFFIXES = (".cc", ".h")

#: 省略時の対象 (ワークスペース ルートからの Git の pathspec)。
DEFAULT_PATHSPECS = tuple(
    f"{directory}/*{suffix}" for directory in ("app/*/test", "framework/testfw/test") for suffix in SOURCE_SUFFIXES
)

#: 1 行の桁数の上限。.clang-format の ColumnLimit と合わせる。
COLUMN_LIMIT = 120

#: 属性を持たないタグの名前。
PLAIN_TAG_NAMES = frozenset({"状態", "状態確認", "手順", "Pre-Assert手順"})

#: 1 ファイルの修正を繰り返す回数の上限。
MAX_FIX_ROUNDS = 20

FOLDED_RULE = "test-comment-folded-by-tag"
TOO_LONG_RULE = "test-comment-too-long-trailing"
BELOW_RULE = "test-comment-below-statement"
UNKNOWN_RULE = "test-comment-unknown-tag"

_LABEL_RE = re.compile(r"(?:case\b[^;{}]*?|default\s*):(?!:)\s*")
# つないでも 1 行にならない改行。clang-format は、行を分けて並べた文字列リテラルと、文字列リテラルの間の << の改行を保つ。
# 前処理の指令、行の継続、生文字列を含む文もつながない。
_KEPT_BREAK_RE = re.compile(r'"\s*\n\s*(?:<<\s*)?(?:u8|[uUL])?"|\n\s*#|\\\n|\b(?:u8|[uUL])?R"')


class CheckError(Exception):
    """検査または修正を実行できなかったことを表す。"""


@dataclass(frozen=True)
class MisplacedTag:
    """行末のコメントのタグの置き場所を直す箇所。値はソースの先頭からの位置である。"""

    rule: str
    statement_start: int
    statement_end: int  # 文末の ';' の次
    comment_start: int
    comment_end: int  # 桁をそろえて続くコメント行を含む終わり
    one_line: str | None = None  # 文とタグが 1 行に収まる場合の、1 行につないだ文。タグは移さない


def default_targets() -> list[Path]:
    """ワークスペースの Git 管理下のテストのソースを、サブモジュールを含めて返す。"""
    result = subprocess.run(
        ["git", "-C", str(WORKSPACE_ROOT), "ls-files", "-z", "--recurse-submodules", "--", *DEFAULT_PATHSPECS],
        capture_output=True,
        check=False,
    )
    if result.returncode != 0:
        raise CheckError("git ls-files に失敗しました: " + result.stderr.decode("utf-8", "replace").strip())
    paths = (WORKSPACE_ROOT / name for name in sorted(result.stdout.decode("utf-8").split("\0")) if name)
    # 作業ツリーで削除したファイルと、ほかのソースへのシンボリック リンクは対象にしない。
    return [path for path in paths if path.is_file() and not path.is_symlink()]


def collect_targets(paths: list[str]) -> list[Path]:
    """引数のファイルとディレクトリから、検査するファイルをパスの順に返す。"""
    targets: set[Path] = set()
    for raw in paths:
        path = Path(raw)
        if path.is_dir():
            targets.update(child for child in path.rglob("*") if child.suffix in SOURCE_SUFFIXES and child.is_file())
        elif path.is_file():
            targets.add(path)
        else:
            raise CheckError(f"ファイルまたはディレクトリが見つかりません: {raw}")
    return sorted(targets)


def has_tag(comment: str) -> bool:
    return any(TAG_START.match(comment, tag.start()) for tag in TAG.finditer(comment))


def find_unknown_tags(text: str, comment_ranges: list[tuple[int, int]]) -> list[int]:
    """使えないタグの位置を返す。サブ手順のタグの形は、結果の集計が検証する。"""
    found = []
    for start, end in comment_ranges:
        comment = text[start:end]
        if not comment.startswith("//"):
            continue
        for tag in TAG.finditer(comment):
            name = tag.group(1)
            if not TAG_START.match(comment, tag.start()) or name.startswith("サブ手順"):
                continue
            if name not in PLAIN_TAG_NAMES and CHECK.fullmatch(name) is None:
                found.append(start + tag.start())
    return found


def line_start_of(text: str, index: int) -> int:
    return text.rfind("\n", 0, index) + 1


def find_statement_start(masked: str, end: int, limit: int) -> int | None:
    """文末の ';' の位置から前へたどり、文の先頭を返す。文の範囲を決められない場合は None を返す。"""
    depth = 0
    start = limit
    for index in range(end - 1, limit - 1, -1):
        ch = masked[index]
        if ch == "}" and depth == 0:
            # 文の途中の波括弧 (初期化子とラムダの本体) の後ろには、記号が続く。
            # 識別子などが続く場合は、前のブロックの終わりである。
            following = masked[index + 1 : end].lstrip()
            if re.match(r"while\b", following):
                return None
            if following and re.match(r"[A-Za-z_*#~]|::|\+\+|--", following):
                start = index + 1
                break
        if ch in ")]}":
            depth += 1
        elif ch in "([{":
            if depth == 0:
                start = index + 1
                break
            depth -= 1
        elif ch == ";" and depth == 0:
            start = index + 1
            break

    while start < end:
        while start < end and masked[start].isspace():
            start += 1
        if masked[start] == "#":
            # 文の前にある前処理の指令 (継続行を含む) を飛ばす。
            while start < end:
                newline = masked.find("\n", start, end)
                if newline < 0:
                    return None
                continued = masked[start:newline].rstrip().endswith("\\")
                start = newline + 1
                if not continued:
                    break
            continue
        label = _LABEL_RE.match(masked, start, end)
        if label is None:
            return start
        start = label.end()
    return None


def join_statement(statement: str, masked_statement: str) -> str | None:
    """折り返された文を 1 行につなぐ。もともと複数行で書く文では None を返す。"""
    if _KEPT_BREAK_RE.search(statement):
        return None
    # 初期化子の波括弧を内側から除く。残った波括弧は、文を含む波括弧 (ラムダの本体など) である。
    previous = None
    while previous != masked_statement:
        previous = masked_statement
        masked_statement = re.sub(r"\{[^{};]*\}", "", masked_statement)
    if "{" in masked_statement:
        return None
    joined = re.sub(r"\s*\n\s*", " ", statement)
    joined = re.sub(r"([(\[]) ", r"\1", joined)
    return re.sub(r" (\.[A-Za-z]|->)", r"\1", joined)


def find_misplaced_tags(text: str, masked: str, comment_ranges: list[tuple[int, int]]) -> list[MisplacedTag]:
    """行末のコメントのうち、文の直前の行へ移すタグを持つものを、位置の順に返す。"""
    bodies = frontends._find_cpp_test_bodies(masked) + frontends._find_cpp_subprocedure_bodies(text, comment_ranges)
    starts = [start for start, _ in comment_ranges]
    found: list[MisplacedTag] = []
    for comment_start, first_end in comment_ranges:
        if not text.startswith("//", comment_start):
            continue
        body_start = max((start for start, end in bodies if start <= comment_start < end), default=None)
        if body_start is None:
            continue
        line_start = line_start_of(text, comment_start)
        code = masked[line_start:comment_start].rstrip()
        if not code.endswith(";"):
            continue

        # 行末のコメントの下に桁をそろえて続けたコメント行を、同じコメントとして扱う。
        column = display_width(text[line_start:comment_start])
        comment_end = first_end
        while True:
            next_end = text.find("\n", comment_end + 1)
            next_line = text[comment_end + 1 : len(text) if next_end < 0 else next_end]
            stripped = next_line.lstrip()
            if not stripped.startswith("//") or len(next_line) - len(stripped) != column:
                break
            comment_end += 1 + len(next_line)
        if not has_tag(text[comment_start:comment_end]):
            continue

        semicolon = line_start + len(code) - 1
        statement_start = find_statement_start(masked, semicolon, body_start)
        if statement_start is None:
            continue
        statement_end = semicolon + 1
        rule = None
        one_line = None
        if comment_end != first_end:
            rule = BELOW_RULE
        else:
            comment = text[comment_start:comment_end]
            has_inner_comment = bisect_left(starts, statement_start) != bisect_left(starts, statement_end)
            statement = text[statement_start:statement_end]
            joined = None
            if "\n" in statement and not has_inner_comment:
                joined = join_statement(statement, masked[statement_start:statement_end])
            width = display_width(text[line_start_of(text, statement_start) : statement_start] + (joined or ""))
            if joined is not None and width <= COLUMN_LIMIT:
                rule = FOLDED_RULE
                one_line = joined if width + 1 + display_width(comment) <= COLUMN_LIMIT else None
            elif column + display_width(comment) > COLUMN_LIMIT:
                rule = TOO_LONG_RULE
        if rule is not None:
            found.append(MisplacedTag(rule, statement_start, statement_end, comment_start, comment_end, one_line))
    return found


def move_tags(text: str) -> tuple[str, int]:
    """置き場所の指摘を直す。直した後のソースと、直した数を返す。"""
    masked, comment_ranges = frontends._mask_cpp_test_scan_text(text)
    moved = 0
    lowest = len(text) + 1
    # 後ろから移し、前の位置を保つ。ほかの箇所を含む外側の文は、次の繰り返しで移す。
    for tag in sorted(find_misplaced_tags(text, masked, comment_ranges), key=lambda tag: tag.statement_start, reverse=True):
        indent = text[line_start_of(text, tag.statement_start) : tag.statement_start]
        if tag.comment_end > lowest or indent.strip():
            continue
        if tag.one_line is not None:
            replacement = f"{tag.one_line} {text[tag.comment_start : tag.comment_end]}"
        else:
            comments = text[tag.comment_start : tag.comment_end].split("\n")
            replacement = "".join(line.strip() + "\n" + indent for line in comments)
            replacement += text[tag.statement_start : tag.statement_end]
        text = text[: tag.statement_start] + replacement + text[tag.comment_end :]
        lowest = tag.statement_start
        moved += 1
    return text, moved


def format_source(clang_format: str, text: str, path: Path) -> str:
    """ファイルのパスから決まる .clang-format の設定で、ソースを整形する。"""
    result = subprocess.run(
        [clang_format, "--style=file", "--fallback-style=none", f"--assume-filename={path.resolve()}"],
        input=text.encode("utf-8"),
        capture_output=True,
        check=False,
    )
    if result.returncode != 0:
        raise CheckError(f"{path}: clang-format に失敗しました: " + result.stderr.decode("utf-8", "replace").strip())
    return result.stdout.decode("utf-8")


def fix_text(clang_format: str, text: str, path: Path) -> tuple[str, int]:
    """置き場所の指摘がなくなるまで、修正と整形を繰り返す。"""
    total = 0
    for _ in range(MAX_FIX_ROUNDS):
        moved_text, moved = move_tags(text)
        if moved == 0:
            return text, total
        text = format_source(clang_format, moved_text, path)
        total += moved
    raise CheckError(f"{path}: 修正を {MAX_FIX_ROUNDS} 回繰り返しても、タグの置き場所が決まりません")


def check_text(text: str) -> list[tuple[int, int, str]]:
    """ソースを検査し、指摘を (行, 桁, 規則名) の順に並べて返す。"""
    collector = DiagnosticCollector()
    frontends._find_cpp_test_comment_findings(text, collector)
    findings = [(finding.line, finding.column, finding.rule) for finding in collector.findings]

    masked, comment_ranges = frontends._mask_cpp_test_scan_text(text)
    positions = [(tag.comment_start, tag.rule) for tag in find_misplaced_tags(text, masked, comment_ranges)]
    positions += [(position, UNKNOWN_RULE) for position in find_unknown_tags(text, comment_ranges)]
    findings += [
        (text.count("\n", 0, position) + 1, position - line_start_of(text, position) + 1, rule)
        for position, rule in positions
    ]
    return sorted(findings)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="テスト ファイルのタグの不足と、タグの置き場所を検査します。")
    parser.add_argument(
        "paths",
        nargs="*",
        help="対象のファイルまたはディレクトリ (省略時は app/*/test/ と framework/testfw/test/ の Git 管理下の .cc と .h)",
    )
    parser.add_argument("--fix", action="store_true", help="タグの置き場所を直す (clang-format が必要)")
    args = parser.parse_args(argv)

    files = 0
    count = 0
    try:
        clang_format = shutil.which("clang-format")
        if args.fix and clang_format is None:
            raise CheckError("--fix には clang-format が必要です")
        targets = collect_targets(args.paths) if args.paths else default_targets()
        for path in targets:
            # 省略時の対象は、ワークスペース ルートからの相対パスで表示する。
            shown = path if args.paths else path.relative_to(WORKSPACE_ROOT)
            text = path.read_text(encoding="utf-8")
            if args.fix:
                fixed, moved = fix_text(clang_format, text, path)
                if moved:
                    path.write_text(fixed, encoding="utf-8", newline="\n")
                    print(f"{shown}: {moved} 件のタグの置き場所を直しました")
                    text = fixed
            findings = check_text(text)
            files += 1 if findings else 0
            count += len(findings)
            for line, column, rule in findings:
                print(f"{shown}:{line}:{column}: {rule}")
    except (CheckError, OSError, UnicodeDecodeError) as exc:
        print(f"エラー: {exc}", file=sys.stderr)
        return 2

    print(f"対象 {len(targets)} ファイル、指摘のあるファイル {files} 本、指摘 {count} 件")
    return 1 if count else 0


if __name__ == "__main__":
    sys.exit(main())
