#!/usr/bin/env python3
"""テスト ファイルに、テスト エビデンスのタグの不足がないことを検査する。

各 .cc に ``framework/docsfw/bin/text_style_jp.py --mode cpp --dry-run`` を実行し、
規則名が ``test-comment-`` で始まる指摘 (確認のタグ、フェーズのコメント、サブ手順の
参照などの不足) を数える。``text_style_jp.py`` は 1 回に 1 ファイルだけを受け取るため、
ファイルごとに子プロセスを並列に起動する。

CI と make には組み込まない。テストを作成または変更したときと、任意の時点の全件の
確認に使う。タグの規則は framework/testfw/docs/about-test-phase.md を参照。

使い方:
  check_test_comments.py                 app/*/test/ と framework/testfw/test/ の Git 管理下の .cc を検査する
  check_test_comments.py PATH ...        指定したファイル、またはディレクトリの配下の .cc を検査する
  check_test_comments.py --jobs N ...    並列数を指定する (既定は CPU の数)

終了コード: 0 は指摘なし、1 は指摘あり、2 は検査を実行できなかったこと。
"""

from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

#: ワークスペース ルートを示す目印。
WORKSPACE_MARKER = ".workspaceRoot"

#: 対象にする指摘の規則名の接頭辞。
RULE_PREFIX = "test-comment-"

#: 省略時の対象 (ワークスペース ルートからの Git の pathspec)。
DEFAULT_PATHSPECS = ("app/*/test/*.cc", "framework/testfw/test/*.cc")

# text_style_jp.py --dry-run の指摘の行 (「  <行>:<桁>\t<変更前> → <変更後>\t<規則名>」)。
# 辞書の規則は、規則名の後に「 (<辞書のファイル名>)」が続く。
_FINDING_RE = re.compile(r"^\s+(\d+):(\d+)\t.*\t(\S+)(?: \([^)]*\))?\s*$")


class CheckError(Exception):
    """検査を実行できなかったことを表す。"""


def find_workspace_root(start: Path) -> Path | None:
    """目印をたどってワークスペース ルートを返す。"""
    for directory in [start.resolve()] + list(start.resolve().parents):
        if (directory / WORKSPACE_MARKER).is_file():
            return directory
    return None


def default_targets(root: Path) -> list[Path]:
    """ワークスペースの Git 管理下のテストの .cc を、サブモジュールを含めて返す。"""
    result = subprocess.run(
        ["git", "-C", str(root), "ls-files", "-z", "--recurse-submodules", "--", *DEFAULT_PATHSPECS],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        check=False,
    )
    if result.returncode != 0:
        raise CheckError("git ls-files に失敗しました: " + result.stderr.decode("utf-8").strip())
    names = [name for name in result.stdout.decode("utf-8").split("\0") if name]
    return sorted(root / name for name in names)


def collect_targets(paths: list[str]) -> list[Path]:
    """引数のファイルとディレクトリから、検査する .cc をパスの順に返す。"""
    targets: set[Path] = set()
    for raw in paths:
        path = Path(raw)
        if path.is_dir():
            targets.update(child for child in path.rglob("*.cc") if child.is_file())
        elif path.is_file():
            targets.add(path)
        else:
            raise CheckError(f"ファイルまたはディレクトリが見つかりません: {raw}")
    return sorted(targets)


def check_file(text_style: Path, path: Path) -> list[tuple[int, int, str]]:
    """1 ファイルを検査し、タグの指摘を (行, 桁, 規則名) の並びで返す。"""
    try:
        result = subprocess.run(
            [sys.executable, str(text_style), "--mode", "cpp", "--dry-run", str(path)],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            check=False,
        )
    except OSError as exc:
        raise CheckError(f"{path}: text_style_jp.py を起動できません: {exc}") from exc
    stdout = result.stdout.decode("utf-8")
    findings = []
    other_findings = 0
    for line in stdout.splitlines():
        match = _FINDING_RE.match(line)
        if not match:
            continue
        rule = match.group(3)
        if rule.startswith(RULE_PREFIX):
            findings.append((int(match.group(1)), int(match.group(2)), rule))
        else:
            other_findings += 1
    # text_style_jp.py --dry-run は、指摘がなければ 0、指摘があれば 1 を返す。
    # 指摘を読み取れない 1 や、それ以外の終了コードは、実行の失敗として扱う。
    if result.returncode == 0 or (result.returncode == 1 and (findings or other_findings)):
        return findings
    detail = result.stderr.decode("utf-8").strip() or stdout.strip()
    raise CheckError(f"{path}: text_style_jp.py が終了コード {result.returncode} で終了しました: {detail}")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="テスト ファイルのテスト エビデンスのタグの不足を検査します。")
    parser.add_argument(
        "paths",
        nargs="*",
        help="対象のファイルまたはディレクトリ (省略時は app/*/test/ と framework/testfw/test/ の Git 管理下の .cc)",
    )
    parser.add_argument("--jobs", type=int, default=os.cpu_count() or 1, help="並列数 (既定は CPU の数)")
    args = parser.parse_args(argv)
    if args.jobs < 1:
        parser.error("--jobs には 1 以上を指定してください")

    root = find_workspace_root(Path(__file__).resolve().parent)
    if root is None:
        print(f"エラー: ワークスペース ルート ({WORKSPACE_MARKER}) が見つかりません", file=sys.stderr)
        return 2
    text_style = root / "framework" / "docsfw" / "bin" / "text_style_jp.py"

    try:
        targets = collect_targets(args.paths) if args.paths else default_targets(root)
        with ThreadPoolExecutor(max_workers=args.jobs) as executor:
            results = list(executor.map(lambda path: check_file(text_style, path), targets))
    except CheckError as exc:
        print(f"エラー: {exc}", file=sys.stderr)
        return 2

    files = 0
    count = 0
    for path, findings in zip(targets, results):
        if findings:
            files += 1
            count += len(findings)
        # 省略時の対象は、ワークスペース ルートからの相対パスで表示する。
        shown = path if args.paths else path.relative_to(root)
        for line, column, rule in findings:
            print(f"{shown}:{line}:{column}: {rule}")
    print(f"対象 {len(targets)} ファイル、指摘のあるファイル {files} 本、指摘 {count} 件")
    return 1 if count else 0


if __name__ == "__main__":
    sys.exit(main())
