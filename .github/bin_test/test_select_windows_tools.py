#!/usr/bin/env python3
"""select_windows_tools.py の変換とエラー、および CI の設定との整合を検証する。"""

from __future__ import annotations

import contextlib
import io
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

GITHUB_DIRECTORY = Path(__file__).resolve().parents[1]
SCRIPT = GITHUB_DIRECTORY / "scripts/select_windows_tools.py"

sys.path.insert(0, str(SCRIPT.parent))

import select_windows_tools as selector  # noqa: E402

SAMPLE = """
[purposes]
first = ["alpha", "beta"]
second = ["beta", "gamma"]
empty = []
"""


class SelectToolsTest(unittest.TestCase):
    def run_main(self, arguments: list[str], content: str | bytes | None = SAMPLE) -> tuple[int, str, str]:
        """一時ファイルの一覧で main を動かし、終了コード、標準出力、標準エラー出力を返す。"""
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "windows-tools.toml"
            if content is not None:
                path.write_bytes(content.encode("utf-8") if isinstance(content, str) else content)
            output, error = io.StringIO(), io.StringIO()
            with contextlib.redirect_stdout(output), contextlib.redirect_stderr(error):
                code = selector.main(arguments, path)
        return code, output.getvalue(), error.getvalue()

    def assert_error(self, expected: str, arguments: list[str], content: str | bytes | None = SAMPLE) -> None:
        code, output, error = self.run_main(arguments, content)
        self.assertEqual((1, ""), (code, output))
        self.assertIn(expected, error)

    def test_purposes_are_converted_in_order(self) -> None:
        self.assertEqual((0, "tools=alpha beta\n", ""), self.run_main(["first"]))
        self.assertEqual((0, "tools=beta gamma alpha\n", ""), self.run_main(["second", "first"]))

    def test_duplicate_tools_and_purposes_are_merged(self) -> None:
        self.assertEqual((0, "tools=alpha beta gamma\n", ""), self.run_main(["first", "second", "first"]))

    def test_missing_purpose_is_an_error(self) -> None:
        self.assert_error("用途が指定されていません", [])

    def test_unknown_purposes_are_all_reported(self) -> None:
        self.assert_error("一覧にない用途です: third --fourth", ["first", "third", "--fourth"])

    def test_empty_purpose_is_an_error(self) -> None:
        self.assert_error("道具が書かれていない用途です: empty", ["first", "empty"])

    def test_unreadable_list_is_an_error(self) -> None:
        contents = {
            "ファイルがない": None,
            "TOML の誤り": "[purposes",
            "UTF-8 でない": b'[purposes]\nfirst = ["\x83"]\n',
        }
        for label, content in contents.items():
            with self.subTest(label):
                self.assert_error("を読めません", ["first"], content)

    def test_invalid_list_is_an_error(self) -> None:
        self.assert_error("[purposes] の表がありません", ["first"], 'first = ["alpha"]\n')
        for value in ('"alpha"', "[1]", '[""]', '["alpha beta"]', '["alpha\\nbeta"]'):
            with self.subTest(value):
                self.assert_error("道具の名前の配列ではありません", ["first"], f"[purposes]\nfirst = {value}\n")


class CommandTest(unittest.TestCase):
    """コマンドとして起動し、GITHUB_OUTPUT に保存する内容をバイト単位で確かめる。"""

    def run_command(self, *arguments: str) -> subprocess.CompletedProcess[bytes]:
        return subprocess.run([sys.executable, str(SCRIPT), *arguments], capture_output=True, check=False, timeout=60)

    def test_output_is_one_line(self) -> None:
        result = self.run_command("openssl", "test")
        self.assertEqual(0, result.returncode, result.stderr)
        self.assertEqual(b"tools=nasm strawberry-perl opencppcoverage reportgenerator\n", result.stdout)

    def test_error_is_written_to_standard_error(self) -> None:
        result = self.run_command("unknown")
        self.assertEqual((1, b""), (result.returncode, result.stdout))
        self.assertIn("一覧にない用途です: unknown", result.stderr.decode("utf-8"))


class WorkflowTest(unittest.TestCase):
    """ワークフローと自作の部品の設定が、一覧と合うことを確かめる。"""

    def test_workflow_purposes_are_listed(self) -> None:
        workflow = (GITHUB_DIRECTORY / "workflows/ci.yml").read_text(encoding="utf-8")
        calls = re.findall(r"^ *(?:- )?uses: \./\.github/actions/setup-windows-tools$", workflow, re.M)
        purposes = re.findall(r"^ *purposes: (.+)$", workflow, re.M)
        self.assertTrue(calls)
        self.assertEqual(len(calls), len(purposes), "setup-windows-tools の呼び出しと用途の数が合わない")
        listed = selector.load_purposes(selector.TOOL_LIST)
        for value in purposes:
            with self.subTest(value):
                self.assertTrue(selector.select_tools(listed, value.split()))

    def test_devbin_win_version_is_written_once(self) -> None:
        lines = [
            f"{path.relative_to(GITHUB_DIRECTORY).as_posix()}: {line.strip()}"
            for path in sorted(GITHUB_DIRECTORY.rglob("*.y*ml"))
            for line in path.read_text(encoding="utf-8").splitlines()
            if re.search(r"Hondarer/devbin-win@", line, re.I)
        ]
        self.assertEqual(1, len(lines), lines)
        self.assertRegex(lines[0], r"^actions/setup-windows-tools/action\.yml: uses: Hondarer/devbin-win@\S+")


if __name__ == "__main__":
    unittest.main()
