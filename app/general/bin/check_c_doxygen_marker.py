#!/usr/bin/env python3
"""C / C++ ソースで、Doxygen の誘導マーカーと宣言側の Doxygen コメントの対応を検出する。

規則の正本は app/general/docs/doxygen-comment-guideline.md の
「定義側の誘導マーカー」節と「静的関数とファイル内シンボル」節である。

検出する種別:
    old-marker-text          従来の文言 (ヘッダーに記載) のマーカーが残っている
    marker-missing           宣言側に Doxygen コメントがあるのに、定義側にマーカーがない
    marker-unnecessary       宣言側に Doxygen コメントがないのに、定義側にマーカーがある
    doc-duplicate            宣言側が存在し、定義側の Doxygen コメントが @details で始まらない (公開関数と内部共有関数)
    static-no-forward-decl   static 関数に、定義より前の前方宣言がない (app/<name>/prod/ 配下の .c に限る)
    static-doc-on-definition 前方宣言が存在し、定義側の Doxygen コメントが @details で始まらない (static 関数)

宣言側は、同じファイル内で定義より前にある宣言と、同じ app の prod/ 配下のヘッダー、およびソースと同じディレクトリのヘッダーの宣言である。
前処理の条件は評価せず、すべての分岐を 1 つの並びとして扱う。

ディレクトリを指定した場合は、Git で追跡されている .c / .cc / .cpp だけを対象にする。
app/<name>/ からの相対パスの先頭が test のファイルは、ディレクトリ指定でもファイルの直接指定でも検査しない。
宣言側がある関数では、定義側の Doxygen コメントが @details で始まらないとき
(タグなしの 1 行コメント、@copydoc、@brief など) に、doc-duplicate または static-doc-on-definition とする。
検出結果があれば終了コード 1 を返す。
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass, field
import os
from pathlib import Path
import re
import subprocess
import sys


SOURCE_SUFFIXES = (".c", ".cc", ".cpp")
HEADER_SUFFIXES = (".h", ".hpp")
MARKER = "/* Doxygen コメントは、宣言に記載 */"
LEGACY_MARKER = "/* Doxygen コメントは、ヘッダーに記載 */"
TRANSPARENT_RE = re.compile(r'^(extern\s+"[^"]*"|namespace\b[^;{}]*)$')
ATTRIBUTE_TAIL_RE = re.compile(r"\s*(__attribute__|__declspec|_Pragma)\s*\(\((?:[^()]|\([^()]*\))*\)\)\s*$")
# 引数の並びの後ろに置く、大文字の名前の属性のマクロ (例: CPLAT_PRINTF_FORMAT(3, 4))。
# 直前の閉じ括弧は残すため、括弧の後ろからを取り除く。
ATTRIBUTE_MACRO_TAIL_RE = re.compile(r"(?<=\))\s*[A-Z][A-Z0-9_]*\s*\((?:[^()]|\([^()]*\))*\)\s*$")
KEYWORDS = frozenset({"if", "for", "while", "switch", "return", "sizeof", "defined", "typeof", "alignof"})
SKIP_DIR_NAMES = frozenset({".git", "node_modules", "__pycache__"})


@dataclass
class Comment:
    """トップ レベルのコメント 1 件。"""

    kind: str  # marker / legacy-marker / doxygen / plain
    text: str
    start_line: int
    end_line: int


@dataclass
class Item:
    """トップ レベルの関数の宣言または定義。"""

    kind: str  # decl / def
    name: str
    is_static: bool
    line: int
    comments: list[Comment] = field(default_factory=list)

    @property
    def doc(self) -> Comment | None:
        if self.comments and self.comments[-1].kind == "doxygen":
            return self.comments[-1]
        return None

    @property
    def marker(self) -> Comment | None:
        comments = self.comments[:-1] if self.doc else self.comments
        if comments and comments[-1].kind in ("marker", "legacy-marker"):
            return comments[-1]
        return None


def classify_comment(text: str) -> str:
    stripped = text.strip()
    if stripped == MARKER:
        return "marker"
    if stripped == LEGACY_MARKER:
        return "legacy-marker"
    if stripped.startswith(("/**", "/*!", "///", "//!")):
        return "doxygen"
    return "plain"


def function_name(text: str) -> tuple[str, bool] | None:
    """宣言または定義の先頭部分 (本体や ; を除く) から関数名と static の有無を返す。"""
    text = text.strip()
    # 末尾の属性指定 (__attribute__((...)) や大文字の名前の属性のマクロ) を取り除く。
    while True:
        stripped = ATTRIBUTE_MACRO_TAIL_RE.sub("", ATTRIBUTE_TAIL_RE.sub("", text))
        if stripped == text:
            break
        text = stripped.rstrip()
    if not text.endswith(")") or "=" in text:
        return None
    if re.match(r"^(typedef|using)\b", text):
        return None
    depth = 0
    open_index = -1
    for index in range(len(text) - 1, -1, -1):
        char = text[index]
        if char == ")":
            depth += 1
        elif char == "(":
            depth -= 1
            if depth == 0:
                open_index = index
                break
    if open_index <= 0:
        return None
    head = text[:open_index].rstrip()
    match = re.search(r"([A-Za-z_]\w*)$", head)
    if match is None:
        return None
    name = match.group(1)
    if name in KEYWORDS:
        return None
    # 関数ポインターの宣言 (例: int (*fp)(int)) は対象外にする。
    before = head[: match.start()].rstrip()
    if before.endswith("("):
        return None
    is_static = re.search(r"(^|\W)static\b", head) is not None
    return name, is_static


MACRO_INVOCATION_RE = re.compile(r"^[A-Z_][A-Z0-9_]*\s*\(.*\)$")


def is_macro_invocation_end(text: str, next_index: int, head: str) -> bool:
    """行末までの項目が、; のないマクロ呼び出しだけで完結しているかを返す。

    項目が大文字の名前と引数だけで、次の空白以外の文字が `{` でない場合に真とする。
    次が `{` の場合は、マクロで関数の頭部を書く形 (例: TEST(a, b) の後の本体) とみなし、項目を続ける。
    """
    if MACRO_INVOCATION_RE.match(head.strip()) is None:
        return False
    match = re.compile(r"\S").search(text, next_index)
    return match is None or match.group(0) != "{"


def parse_items(text: str) -> list[Item]:
    """ソース全体から、トップ レベルの関数の宣言と定義を字句の単位で取り出す。"""
    items: list[Item] = []
    pending: list[Comment] = []
    item_chars: list[str] = []
    item_comments: list[Comment] = []
    item_line = 0
    stack: list[str] = []  # 透明なブロック (extern "C" など) の深さ
    paren = 0
    line = 1
    index = 0
    length = len(text)
    at_line_start = True

    def reset_item() -> None:
        nonlocal item_chars, item_comments, item_line, paren
        item_chars = []
        item_comments = []
        item_line = 0
        paren = 0

    def skip_body(start: int, start_line: int) -> tuple[int, int]:
        """start は '{' の位置。対応する '}' の次の位置と行番号を返す。"""
        depth = 0
        pos = start
        cur = start_line
        bol = False
        while pos < length:
            char = text[pos]
            if char == "\n":
                cur += 1
                bol = True
                pos += 1
                continue
            if bol and char == "#":
                pos, cur = skip_preprocessor(pos, cur)
                bol = True
                continue
            if char not in " \t\r":
                bol = False
            if char == "/" and text.startswith("/*", pos):
                end = text.find("*/", pos + 2)
                end = length if end < 0 else end + 2
                cur += text.count("\n", pos, end)
                pos = end
                continue
            if char == "/" and text.startswith("//", pos):
                end = text.find("\n", pos)
                pos = length if end < 0 else end
                continue
            if char in "\"'":
                pos, cur = skip_literal(pos, cur)
                continue
            if char == "{":
                depth += 1
            elif char == "}":
                depth -= 1
                if depth == 0:
                    return pos + 1, cur
            pos += 1
        return pos, cur

    def skip_literal(start: int, start_line: int) -> tuple[int, int]:
        quote = text[start]
        pos = start + 1
        cur = start_line
        while pos < length:
            char = text[pos]
            if char == "\\":
                if text.startswith("\\\n", pos):
                    cur += 1
                pos += 2
                continue
            if char == "\n":
                cur += 1
                return pos, cur  # 閉じていない場合は行末で打ち切る
            if char == quote:
                return pos + 1, cur
            pos += 1
        return pos, cur

    def skip_preprocessor(start: int, start_line: int) -> tuple[int, int]:
        pos = start
        cur = start_line
        while pos < length:
            char = text[pos]
            if char == "/" and text.startswith("/*", pos):
                end = text.find("*/", pos + 2)
                end = length if end < 0 else end + 2
                cur += text.count("\n", pos, end)
                pos = end
                continue
            if char == "\\" and text.startswith("\\\n", pos):
                cur += 1
                pos += 2
                continue
            if char == "\r" and text.startswith("\\\r\n", pos - 1):
                pos += 1
                continue
            if char == "\n":
                return pos, cur
            pos += 1
        return pos, cur

    while index < length:
        char = text[index]
        if char == "\n":
            line += 1
            at_line_start = True
            index += 1
            if item_chars and paren <= 0 and is_macro_invocation_end(text, index, "".join(item_chars)):
                # 末尾に ; のないマクロ呼び出し (例: 定義を生成する GETTER(name, ...)) は、行末で項目を閉じる。
                reset_item()
                pending = []
                continue
            if item_chars:
                item_chars.append(" ")
            continue
        if char in " \t\r":
            if item_chars:
                item_chars.append(" ")
            index += 1
            continue
        if at_line_start and char == "#":
            index, line = skip_preprocessor(index, line)
            if not item_chars:
                pending = []
            at_line_start = False
            continue
        at_line_start = False
        if char == "/" and text.startswith("/*", index):
            end = text.find("*/", index + 2)
            end = length if end < 0 else end + 2
            raw = text[index:end]
            end_line = line + raw.count("\n")
            if not item_chars:
                pending.append(Comment(classify_comment(raw), raw, line, end_line))
            line = end_line
            index = end
            continue
        if char == "/" and text.startswith("//", index):
            end = text.find("\n", index)
            end = length if end < 0 else end
            raw = text[index:end].rstrip("\r")
            if not item_chars:
                pending.append(Comment(classify_comment(raw), raw, line, line))
            index = end
            continue
        if char in "\"'":
            index, line = skip_literal(index, line)
            item_chars.append('""')
            if not item_line:
                item_line = line
            continue
        if not item_line:
            item_line = line
            item_comments = pending
            pending = []
        if char == "(":
            paren += 1
        elif char == ")":
            paren -= 1
        if char == "{" and paren <= 0:
            head = "".join(item_chars).strip()
            if TRANSPARENT_RE.match(head):
                stack.append("T")
                reset_item()
                pending = []
                index += 1
                continue
            info = function_name(head)
            body_end, body_line = skip_body(index, line)
            if info is not None:
                items.append(Item("def", info[0], info[1], item_line, item_comments))
                line = body_line
                index = body_end
                reset_item()
                pending = []
                continue
            # 構造体、列挙体、初期化子。本体を読み飛ばし、; まで同じ項目として続ける。
            item_chars.append(" {} ")
            line = body_line
            index = body_end
            continue
        if char == "}" and not item_chars and stack:
            stack.pop()
            reset_item()
            pending = []
            index += 1
            continue
        if char == ";" and paren <= 0:
            head = "".join(item_chars).strip()
            info = function_name(head)
            if info is not None:
                items.append(Item("decl", info[0], info[1], item_line, item_comments))
            reset_item()
            pending = []
            index += 1
            continue
        item_chars.append(char)
        index += 1
    return items


def find_app_root(path: Path) -> Path | None:
    for parent in path.resolve().parents:
        if parent.parent.name == "app":
            return parent
    return None


def is_app_test_tree(path: Path) -> bool:
    """app/<name>/ からの相対パスの先頭が test なら True。"""
    resolved = path.resolve()
    app_root = find_app_root(resolved)
    if app_root is None:
        return False
    try:
        relative = resolved.relative_to(app_root)
    except ValueError:
        return False
    return bool(relative.parts) and relative.parts[0] == "test"


_HEADER_CACHE: dict[Path, dict[str, bool]] = {}


def local_header_docs(directory: Path) -> dict[str, bool]:
    """ソースと同じディレクトリのヘッダーで宣言された関数名ごとに、Doxygen コメントの有無を返す。"""
    docs: dict[str, bool] = {}
    for header in sorted(directory.glob("*")):
        if not header.name.endswith(HEADER_SUFFIXES) or header.is_symlink():
            continue
        try:
            items = parse_items(header.read_text(encoding="utf-8"))
        except OSError:
            continue
        for item in items:
            if item.kind == "decl":
                docs[item.name] = docs.get(item.name, False) or item.doc is not None
    return docs


def header_docs(app_root: Path | None) -> dict[str, bool]:
    """app の prod/ 配下のヘッダーで宣言された関数名ごとに、Doxygen コメントの有無を返す。"""
    if app_root is None:
        return {}
    if app_root in _HEADER_CACHE:
        return _HEADER_CACHE[app_root]
    docs: dict[str, bool] = {}
    prod = app_root / "prod"
    if prod.is_dir():
        for current, dirs, files in os.walk(prod):
            dirs[:] = [d for d in dirs if d not in SKIP_DIR_NAMES]
            for name in files:
                if not name.endswith(HEADER_SUFFIXES):
                    continue
                header = Path(current) / name
                if header.is_symlink():
                    continue
                try:
                    items = parse_items(header.read_text(encoding="utf-8"))
                except OSError:
                    continue
                for item in items:
                    if item.kind == "decl":
                        docs[item.name] = docs.get(item.name, False) or item.doc is not None
    _HEADER_CACHE[app_root] = docs
    return docs


def starts_with_details(comment: Comment) -> bool:
    """Doxygen コメントの最初の本文が @details または \\details なら True。"""
    text = comment.text.strip()
    if text.startswith(("/**", "/*!")):
        text = text[3:]
        if text.endswith("*/"):
            text = text[:-2]
    elif text.startswith(("///", "//!")):
        text = text[3:]
    else:
        return False
    for raw_line in text.splitlines():
        line = raw_line.strip()
        if line.startswith("*"):
            line = line[1:].strip()
        if not line:
            continue
        return re.match(r"[@\\]details\b", line) is not None
    return False


def check_text(
    text: str, header_doc: dict[str, bool], require_forward_decl: bool = True
) -> list[tuple[int, str, str]]:
    """(行番号, 種別, 関数名) の一覧を返す。"""
    results: list[tuple[int, str, str]] = []
    items = parse_items(text)
    seen_decl: dict[str, Item] = {}
    for item in items:
        if item.kind == "decl":
            seen_decl.setdefault(item.name, item)
            continue
        marker = item.marker
        doc = item.doc
        if item.is_static:
            forward = seen_decl.get(item.name)
            if forward is None or not forward.is_static:
                if require_forward_decl:
                    results.append((item.line, "static-no-forward-decl", item.name))
                decl_has_doc = False
            else:
                decl_has_doc = forward.doc is not None
        else:
            file_decl = seen_decl.get(item.name)
            decl_has_doc = (file_decl is not None and file_decl.doc is not None) or header_doc.get(item.name, False)
        if marker is not None and marker.kind == "legacy-marker":
            results.append((marker.start_line, "old-marker-text", item.name))
        if decl_has_doc:
            if marker is None:
                results.append((item.line, "marker-missing", item.name))
            if doc is not None and not starts_with_details(doc):
                kind = "static-doc-on-definition" if item.is_static else "doc-duplicate"
                results.append((doc.start_line, kind, item.name))
        else:
            if marker is not None:
                results.append((marker.start_line, "marker-unnecessary", item.name))
            forward = seen_decl.get(item.name)
            if item.is_static and doc is not None and not starts_with_details(doc) and forward is not None:
                results.append((doc.start_line, "static-doc-on-definition", item.name))
    results.sort(key=lambda r: (r[0], r[1]))
    return results


def check_file(path: Path) -> list[tuple[int, str, str]]:
    text = path.read_text(encoding="utf-8")
    app_root = find_app_root(path)
    # 前方宣言の必須は、トップ ダウン規範の適用範囲 (app/<name>/prod/ 配下の .c) に限る。
    in_scope = path.suffix == ".c" and app_root is not None and (app_root / "prod") in path.resolve().parents
    docs = dict(header_docs(app_root))
    for name, has_doc in local_header_docs(path.resolve().parent).items():
        docs[name] = docs.get(name, False) or has_doc
    return check_text(text, docs, in_scope)


def tracked_files(directory: Path) -> set[Path] | None:
    """directory を含む Git リポジトリで追跡されているファイルの絶対パスの集合を返す。取得できなければ None。"""
    try:
        top = subprocess.run(
            ["git", "-C", str(directory), "rev-parse", "--show-toplevel"],
            capture_output=True,
            check=True,
        ).stdout.decode("utf-8").strip()
        listed = subprocess.run(
            ["git", "-C", top, "ls-files", "-z"], capture_output=True, check=True
        ).stdout.decode("utf-8")
    except (OSError, subprocess.CalledProcessError):
        return None
    root = Path(top).resolve()
    return {root / name for name in listed.split("\0") if name}


def iter_sources(paths: list[Path]) -> list[Path]:
    found: list[Path] = []
    for path in paths:
        if path.is_file():
            if not is_app_test_tree(path):
                found.append(path)
            continue
        cache: dict[Path, set[Path] | None] = {}
        for current, dirs, files in os.walk(path):
            dirs[:] = sorted(d for d in dirs if d not in SKIP_DIR_NAMES)
            current_path = Path(current)
            for name in sorted(files):
                if not name.endswith(SOURCE_SUFFIXES):
                    continue
                candidate = current_path / name
                if candidate.is_symlink():
                    continue
                if is_app_test_tree(candidate):
                    continue
                if current_path not in cache:
                    cache[current_path] = tracked_files(current_path)
                tracked = cache[current_path]
                if tracked is not None and candidate.resolve() not in tracked:
                    continue
                found.append(candidate)
    return found


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Doxygen の誘導マーカーと宣言側のコメントの対応を検出します。")
    parser.add_argument("paths", nargs="+", type=Path, help="対象のファイルまたはディレクトリ")
    args = parser.parse_args(argv)
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8")
    count = 0
    for source in iter_sources(args.paths):
        try:
            results = check_file(source)
        except OSError as error:
            print(f"{source}: error: {error}", file=sys.stderr)
            return 2
        for line, kind, name in results:
            print(f"{source}:{line}: {kind}: {name}")
            count += 1
    return 1 if count else 0


if __name__ == "__main__":
    sys.exit(main())
