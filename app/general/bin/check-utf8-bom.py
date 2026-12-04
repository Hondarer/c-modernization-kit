#!/usr/bin/env python3
"""`.editorconfig` が `charset = utf-8-bom` と定めるファイルに、UTF-8 の BOM があることを検査する。

BOM のないファイルがあれば、パスを示して非 0 で終わる。
対象のパターンは、ワークスペース ルートの `.editorconfig` から読む。
検査対象は、Git 管理下 (サブモジュールを含む) のファイルである。

使い方:
  check-utf8-bom.py                 カレント ディレクトリを含む Git ワークスペース全体を検査する
  check-utf8-bom.py --root PATH     PATH を Git ワークスペースのルートとして検査する
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

UTF8_BOM = b"\xef\xbb\xbf"
BOM_CHARSET = "utf-8-bom"


def configure_stdio() -> None:
    """Windows でも日本語のメッセージを UTF-8 で出力する。"""
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, "reconfigure"):
            stream.reconfigure(encoding="utf-8")


def expand_braces(pattern: str) -> list[str]:
    """`{a,b}` を展開した文字列の一覧を返す (入れ子は外側から順に展開する)。"""
    match = re.search(r"\{([^{}]*)\}", pattern)
    if match is None:
        return [pattern]
    results: list[str] = []
    for alternative in match.group(1).split(","):
        results.extend(expand_braces(pattern[: match.start()] + alternative + pattern[match.end() :]))
    return results


def glob_to_regex(pattern: str) -> re.Pattern[str]:
    """EditorConfig のグロブを正規表現へ変換する。`*` は `/` 以外、`**` は `/` を含む任意の文字列に一致する。"""
    regex = ""
    index = 0
    while index < len(pattern):
        char = pattern[index]
        if char == "*":
            if pattern.startswith("**", index):
                regex += ".*"
                index += 2
                continue
            regex += "[^/]*"
        elif char == "?":
            regex += "[^/]"
        else:
            regex += re.escape(char)
        index += 1
    return re.compile(regex + r"\Z")


def parse_bom_patterns(editorconfig_text: str) -> list[str]:
    """`charset = utf-8-bom` を持つ節のパターン (波括弧の展開後) を返す。"""
    patterns: list[str] = []
    section: str | None = None
    for raw_line in editorconfig_text.splitlines():
        line = raw_line.strip()
        if not line or line.startswith(("#", ";")):
            continue
        if line.startswith("[") and line.endswith("]"):
            section = line[1:-1]
            continue
        if section is None or "=" not in line:
            continue
        key, value = (part.strip().lower() for part in line.split("=", 1))
        if key == "charset" and value == BOM_CHARSET:
            patterns.extend(expand_braces(section))
    return patterns


def matches_any(rel_path: str, patterns: list[str]) -> bool:
    """スラッシュを含まないパターンはファイル名に、含むパターンはルートからのパスに一致させる。"""
    name = rel_path.rsplit("/", 1)[-1]
    for pattern in patterns:
        if "/" in pattern:
            target = rel_path
            glob = pattern.lstrip("/")
        else:
            target = name
            glob = pattern
        if glob_to_regex(glob).match(target):
            return True
    return False


def git_tracked_paths(root: Path) -> list[str]:
    """サブモジュールを含む Git 管理下のファイルを、ルートからの相対パスで返す。"""
    result = subprocess.run(
        ["git", "ls-files", "--recurse-submodules", "-z"],
        cwd=root,
        check=True,
        stdout=subprocess.PIPE,
    )
    # パスは UTF-8 とは限らないため、置き換えて表示用の文字列にする。
    return [raw.decode("utf-8", errors="replace") for raw in result.stdout.split(b"\0") if raw]


def find_missing_bom(root: Path, patterns: list[str]) -> list[str]:
    """パターンに一致するのに BOM で始まらないファイルを返す。"""
    missing: list[str] = []
    for rel_path in git_tracked_paths(root):
        if not matches_any(rel_path, patterns):
            continue
        path = root / rel_path
        if not path.is_file():
            continue
        with path.open("rb") as stream:
            head = stream.read(len(UTF8_BOM))
        if head != UTF8_BOM:
            missing.append(rel_path)
    return missing


def main() -> int:
    configure_stdio()
    parser = argparse.ArgumentParser(description="charset = utf-8-bom のファイルに BOM があることを検査する。")
    parser.add_argument("--root", type=Path, default=Path.cwd(), help="Git ワークスペースのルート (既定はカレント ディレクトリ)。")
    args = parser.parse_args()

    root = args.root.resolve()
    editorconfig = root / ".editorconfig"
    if not editorconfig.is_file():
        print(f"ERROR: .editorconfig が見つかりません: {editorconfig}", file=sys.stderr)
        return 2

    patterns = parse_bom_patterns(editorconfig.read_text(encoding="utf-8"))
    if not patterns:
        print("INFO: .editorconfig に charset = utf-8-bom の節がないため、検査をスキップします。")
        return 0

    missing = find_missing_bom(root, patterns)
    for rel_path in missing:
        print(f"{rel_path}: UTF-8 BOM がありません")
    if missing:
        print(f"ERROR: UTF-8 BOM のないファイルが {len(missing)} 件見つかりました。", file=sys.stderr)
        return 1

    print(f"INFO: charset = utf-8-bom のファイルは、すべて BOM で始まっています (パターン: {', '.join(patterns)})。")
    return 0


if __name__ == "__main__":
    sys.exit(main())
