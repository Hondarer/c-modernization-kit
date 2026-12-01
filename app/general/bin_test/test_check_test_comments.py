#!/usr/bin/env python3
"""check_test_comments.py の単体テスト。"""

from __future__ import annotations

from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


SCRIPT_PATH = Path(__file__).resolve().parent.parent / "bin" / "check_test_comments.py"

UNTAGGED = """#include <gtest/gtest.h>

TEST(sampleTest, adds)
{
    // Arrange
    int a = 1;

    // Act
    int b = a + 1;

    // Assert
    EXPECT_EQ(2, b);
}
"""

TAGGED = UNTAGGED.replace("EXPECT_EQ(2, b);", "EXPECT_EQ(2, b); // [確認_正常系] - b が 2 であること。")


def run_check(*args: str) -> subprocess.CompletedProcess:
    return subprocess.run(
        [sys.executable, str(SCRIPT_PATH), *args],
        capture_output=True,
        text=True,
        encoding="utf-8",
        check=False,
    )


class CheckTestCommentsTest(unittest.TestCase):
    def setUp(self) -> None:
        self._temp = tempfile.TemporaryDirectory()
        self.root = Path(self._temp.name)
        nested = self.root / "nested" / "deeper"
        nested.mkdir(parents=True)
        self.bad = nested / "badTest.cc"
        self.good = self.root / "goodTest.cc"
        self.bad.write_text(UNTAGGED, encoding="utf-8")
        self.good.write_text(TAGGED, encoding="utf-8")

    def tearDown(self) -> None:
        self._temp.cleanup()

    def test_reports_untagged_assertion_with_exit_code_1(self) -> None:
        result = run_check(str(self.bad))
        self.assertEqual(result.returncode, 1, result.stderr)
        self.assertEqual(
            result.stdout.splitlines(),
            [
                f"{self.bad}:12:5: test-comment-assertion-check",
                "対象 1 ファイル、指摘のあるファイル 1 本、指摘 1 件",
            ],
        )

    def test_tagged_file_returns_0(self) -> None:
        result = run_check(str(self.good))
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.splitlines(), ["対象 1 ファイル、指摘のあるファイル 0 本、指摘 0 件"])

    def test_other_findings_are_not_counted(self) -> None:
        # 辞書の規則 (規則名の後に辞書のファイル名が続く) の指摘は数えず、実行の失敗にもしない。
        other = self.root / "otherTest.cc"
        other.write_text(TAGGED.replace("// Act", "// Act (溢れを確かめる)"), encoding="utf-8")
        result = run_check(str(other))
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.splitlines(), ["対象 1 ファイル、指摘のあるファイル 0 本、指摘 0 件"])

    def test_directory_is_searched_recursively(self) -> None:
        result = run_check(str(self.root))
        self.assertEqual(result.returncode, 1, result.stderr)
        self.assertIn(f"{self.bad}:12:5: test-comment-assertion-check", result.stdout)
        self.assertIn("対象 2 ファイル、指摘のあるファイル 1 本、指摘 1 件", result.stdout)

    def test_output_does_not_depend_on_jobs(self) -> None:
        (self.root / "extraTest.cc").write_text(UNTAGGED, encoding="utf-8")
        serial = run_check("--jobs", "1", str(self.root))
        parallel = run_check("--jobs", "2", str(self.root))
        self.assertEqual(serial.returncode, 1, serial.stderr)
        self.assertEqual(serial.stdout, parallel.stdout)
        self.assertEqual(parallel.returncode, 1, parallel.stderr)

    def test_missing_path_returns_2(self) -> None:
        result = run_check(str(self.root / "missing.cc"))
        self.assertEqual(result.returncode, 2)
        self.assertIn("見つかりません", result.stderr)


if __name__ == "__main__":
    unittest.main()
