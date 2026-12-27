#!/usr/bin/env python3
"""check_c_all.py の単体テスト。"""

from __future__ import annotations

import contextlib
import importlib.util
import io
from pathlib import Path
import sys
import tempfile
import unittest


SCRIPT_PATH = Path(__file__).resolve().parent.parent / "bin/check_c_all.py"
SPEC = importlib.util.spec_from_file_location("check_c_all", SCRIPT_PATH)
assert SPEC is not None
assert SPEC.loader is not None
CHECKER = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = CHECKER
SPEC.loader.exec_module(CHECKER)


class RunChecksTest(unittest.TestCase):
    def run_with(self, *returncodes: int) -> tuple[int, list[str], str]:
        """指定した終了コードを返す検査を順に実行し、終了コード、実行した検査、結果の出力を返す。"""
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            checks = []
            for index, returncode in enumerate(returncodes):
                name = f"check_{index}.py"
                (root / name).write_text(
                    "import sys\n"
                    "with open('log.txt', 'a', encoding='utf-8') as log:\n"
                    f"    log.write('{name} ' + ' '.join(sys.argv[1:]) + '\\n')\n"
                    f"sys.exit({returncode})\n",
                    encoding="utf-8",
                )
                checks.append((name, [f"target{index}"]))
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                result = CHECKER.run_checks(checks, root, root)
            return result, (root / "log.txt").read_text(encoding="utf-8").splitlines(), output.getvalue()

    def test_all_succeed(self) -> None:
        result, log, output = self.run_with(0, 0)
        self.assertEqual(result, 0)
        self.assertEqual(log, ["check_0.py target0", "check_1.py target1"])
        self.assertIn("check_1.py: 指摘なし", output)

    def test_findings_do_not_stop_the_following_checks(self) -> None:
        result, log, output = self.run_with(1, 0, 1)
        self.assertEqual(result, 1)
        self.assertEqual(len(log), 3)
        self.assertIn("check_0.py: 指摘あり\ncheck_1.py: 指摘なし\ncheck_2.py: 指摘あり\n", output)

    def test_execution_failure_takes_precedence_over_findings(self) -> None:
        result, log, output = self.run_with(2, 1)
        self.assertEqual(result, 2)
        self.assertEqual(len(log), 2)
        self.assertIn("check_0.py: 実行の失敗 (終了コード 2)", output)


class CommandsTest(unittest.TestCase):
    def test_five_checks_exist(self) -> None:
        names = [name for name, _ in CHECKER.commands(CHECKER.WORKSPACE_ROOT)]
        self.assertEqual(len(names), 5)
        for name in names:
            self.assertTrue((CHECKER.SCRIPT_DIRECTORY / name).is_file(), name)

    def test_marker_targets_are_first_party_apps_and_testfw(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            for name in ("b", "a", "zlib"):
                (root / "app" / name).mkdir(parents=True)
            (root / "app/makefile").write_text("", encoding="utf-8")
            self.assertEqual(CHECKER.doxygen_marker_targets(root), ["app/a", "app/b", "framework/testfw"])


if __name__ == "__main__":
    unittest.main()
