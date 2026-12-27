#!/usr/bin/env python3
"""第一者の C / C++ のソースの全体に、5 つの検査を順に実行する。

実行する検査は次のとおりである。

- check_test_comments.py      テストのタグの不足と、タグの置き場所
- check_c_blank_lines.py      処理を区切る空行
- check_c_string_size.py      文字列の大きさを表す名前と書き方
- check_c_topdown.py          関数の記載順と前方宣言
- check_c_doxygen_marker.py   Doxygen の誘導マーカー

指摘があっても止めずに、5 つの検査をすべて実行する。最後に、検査ごとの結果を出力する。
対象を絞る場合は、それぞれの検査を直接実行する。

終了コード: 0 は指摘なし、1 は指摘あり、2 は実行できなかった検査があること。
"""

from __future__ import annotations

import argparse
from pathlib import Path
import subprocess
import sys

# 埋め込み版 Python (._pth) はスクリプトのディレクトリを sys.path に入れないため、明示的に追加する。
# see: app/general/docs/python-import-path-guideline.md
sys.path.insert(0, str(Path(__file__).resolve().parent))

from check_c_string_size import THIRD_PARTY_APPS


SCRIPT_DIRECTORY = Path(__file__).resolve().parent
WORKSPACE_ROOT = Path(__file__).resolve().parents[3]


def doxygen_marker_targets(root: Path) -> list[str]:
    """誘導マーカーの検査の対象として、第一者の app と testfw を返す。"""
    apps = sorted(path for path in (root / "app").iterdir() if path.is_dir() and path.name not in THIRD_PARTY_APPS)
    return [path.relative_to(root).as_posix() for path in apps] + ["framework/testfw"]


def commands(root: Path) -> list[tuple[str, list[str]]]:
    """実行する検査の名前と引数を、実行する順に返す。"""
    return [
        ("check_test_comments.py", []),
        ("check_c_blank_lines.py", []),
        ("check_c_string_size.py", []),
        ("check_c_topdown.py", []),
        ("check_c_doxygen_marker.py", doxygen_marker_targets(root)),
    ]


def describe(returncode: int) -> str:
    if returncode == 0:
        return "指摘なし"
    if returncode == 1:
        return "指摘あり"
    return f"実行の失敗 (終了コード {returncode})"


def run_checks(checks: list[tuple[str, list[str]]], directory: Path, root: Path) -> int:
    """検査を順に実行し、全体の終了コードを返す。"""
    results: list[tuple[str, int]] = []
    for name, arguments in checks:
        # 子プロセスの出力と順序が入れ替わらないように、先に書き出す。
        print(f"== {name}", flush=True)
        completed = subprocess.run([sys.executable, str(directory / name), *arguments], cwd=root, check=False)
        results.append((name, completed.returncode))

    print("== 結果")
    for name, returncode in results:
        print(f"{name}: {describe(returncode)}")
    if any(returncode not in (0, 1) for _, returncode in results):
        return 2
    return 1 if any(returncode == 1 for _, returncode in results) else 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="第一者の C / C++ のソースの全体に、5 つの検査を順に実行します。")
    parser.parse_args(argv)
    return run_checks(commands(WORKSPACE_ROOT), SCRIPT_DIRECTORY, WORKSPACE_ROOT)


if __name__ == "__main__":
    sys.exit(main())
