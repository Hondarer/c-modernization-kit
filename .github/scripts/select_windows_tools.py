#!/usr/bin/env python3
"""用途を、devbin-win の道具の短い名前に変える。

使い方:
  select_windows_tools.py 用途 [用途 ...]

用途と道具の対応は、.github/windows-tools.toml に書く。
標準出力に、GITHUB_OUTPUT へ保存する形 (tools=名前 名前 ...) で 1 行を書く。

終了コード:
  0  道具の名前を書いた
  1  用途の指定がない、知らない用途、道具が空の用途、または読めないファイル (理由は標準エラー出力に書く)
"""

from __future__ import annotations

import sys
import tomllib
from collections.abc import Sequence
from pathlib import Path

TOOL_LIST = Path(__file__).resolve().parents[1] / "windows-tools.toml"


class SelectionError(Exception):
    """用途から道具を決められない。"""


def load_purposes(path: Path) -> dict[str, list[str]]:
    """用途ごとの道具の名前を読む。"""
    try:
        document = tomllib.loads(path.read_text(encoding="utf-8"))
    # TOML の書き方の誤りと、UTF-8 として読めない内容は、どちらも ValueError になる。
    except (OSError, ValueError) as error:
        raise SelectionError(f"{path} を読めません: {error}") from error
    purposes = document.get("purposes")
    if not isinstance(purposes, dict):
        raise SelectionError(f"{path} に [purposes] の表がありません。")
    for purpose, tools in purposes.items():
        # 名前は空白で区切って渡すため、空白や改行を含む名前は認めない。
        if not isinstance(tools, list) or not all(isinstance(tool, str) and tool.split() == [tool] for tool in tools):
            raise SelectionError(f"{path} の用途 {purpose} は、道具の名前の配列ではありません。")
    return purposes


def select_tools(purposes: dict[str, list[str]], names: Sequence[str]) -> list[str]:
    """指定した用途の道具を、指定と一覧の順に、重複を除いて返す。"""
    if not names:
        raise SelectionError("用途が指定されていません。")
    unknown = [name for name in names if name not in purposes]
    if unknown:
        raise SelectionError(f"一覧にない用途です: {' '.join(unknown)} (一覧の用途: {' '.join(purposes)})")
    empty = [name for name in names if not purposes[name]]
    if empty:
        raise SelectionError(f"道具が書かれていない用途です: {' '.join(empty)}")
    return list(dict.fromkeys(tool for name in names for tool in purposes[name]))


def main(arguments: Sequence[str] | None = None, path: Path = TOOL_LIST) -> int:
    """コマンドの入口。"""
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, "reconfigure"):
            stream.reconfigure(encoding="utf-8", newline="\n")
    try:
        tools = select_tools(load_purposes(path), sys.argv[1:] if arguments is None else arguments)
    except SelectionError as error:
        print(f"ERROR: {error}", file=sys.stderr)
        return 1
    print(f"tools={' '.join(tools)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
