#!/usr/bin/env python3
"""check_test_comments.py の単体テスト。"""

from __future__ import annotations

import contextlib
import importlib.util
import io
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import textwrap
import unittest
from unittest import mock


SCRIPT_PATH = Path(__file__).resolve().parent.parent / "bin" / "check_test_comments.py"
SPEC = importlib.util.spec_from_file_location("check_test_comments", SCRIPT_PATH)
assert SPEC is not None
assert SPEC.loader is not None
CHECKER = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = CHECKER
SPEC.loader.exec_module(CHECKER)

PLACEMENT_RULES = {CHECKER.FOLDED_RULE, CHECKER.TOO_LONG_RULE, CHECKER.BELOW_RULE, CHECKER.UNKNOWN_RULE}
LONG = "長い説明" * 12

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


def wrap_test(body: str) -> str:
    """テストの本体に置いたソースを返す。"""
    return "TEST(sampleTest, runs)\n{\n" + textwrap.indent(textwrap.dedent(body).strip("\n"), "    ") + "\n}\n"


def placements(text: str) -> list[tuple[int, str]]:
    """タグの置き場所と種類の指摘を、行番号と規則名の組で返す。"""
    return [(line, rule) for line, _, rule in CHECKER.check_text(text) if rule in PLACEMENT_RULES]


def fix_without_format(text: str) -> str:
    """整形を省いて修正する。整形の結果に依存しない部分だけを確かめる。"""
    with mock.patch.object(CHECKER, "format_source", side_effect=lambda _command, source, _path: source):
        return CHECKER.fix_text("clang-format", text, Path("sampleTest.cc"))[0]


class PlacementTest(unittest.TestCase):
    def test_tag_that_fits_on_the_line_is_valid(self) -> None:
        text = wrap_test("""
            int a = 1; // [状態] - 値を用意する。
            // [手順] - f() を呼び出す。
            f(a);
            """)
        self.assertEqual(placements(text), [])
        self.assertEqual(fix_without_format(text), text)

    def test_statement_folded_by_tag_is_moved_above(self) -> None:
        for statement in (
            "int actual_ret =\n        run(argc,\n            argv);",
            "EXPECT_CALL(mock, f(_))\n        .Times(0);",
            "ON_CALL(mock, f(_))\n        .WillByDefault(Return(0));",
            "values = {\n        {1, 2}, {3, 4}};",
        ):
            with self.subTest(statement=statement):
                text = wrap_test(f"g();\n{statement} // [手順] - {LONG}")
                line = text[: text.index("// [手順]")].count("\n") + 1
                self.assertEqual(placements(text), [(line, CHECKER.FOLDED_RULE)])
                fixed = fix_without_format(text)
                self.assertIn(f"    g();\n    // [手順] - {LONG}\n    {statement.splitlines()[0]}\n", fixed)
                self.assertEqual(placements(fixed), [])

    def test_folded_statement_that_fits_with_tag_is_joined(self) -> None:
        text = wrap_test("""
            int actual_ret = run(argc,
                                 argv); // [手順] - 呼び出す。
            """)
        self.assertEqual(placements(text), [(4, CHECKER.FOLDED_RULE)])
        self.assertIn("    int actual_ret = run(argc, argv); // [手順] - 呼び出す。\n", fix_without_format(text))

    def test_width_counts_full_width_characters_as_two(self) -> None:
        # 「    f(); // [手順] - 」は 21 桁である。
        for count, expected in ((49, []), (50, [(3, CHECKER.TOO_LONG_RULE)])):
            with self.subTest(count=count):
                self.assertEqual(placements(wrap_test(f"f(); // [手順] - {'あ' * count}x")), expected)

    def test_long_tag_of_multi_line_statement_is_moved_above_the_statement(self) -> None:
        text = wrap_test(f"""
            for (int i = 0; i < 3; i++)
            {{
                g(i);
            }}
            thread = std::thread(
                [&]()
                {{
                    f();
                }}); // [状態] - {LONG}
            """)
        self.assertEqual(placements(text), [])
        text = text.replace(LONG, LONG * 2)
        self.assertEqual(placements(text), [(11, CHECKER.TOO_LONG_RULE)])
        self.assertIn(f"    }}\n    // [状態] - {LONG * 2}\n    thread = std::thread(\n", fix_without_format(text))

    def test_multi_line_statements_are_not_joined(self) -> None:
        for statement in (
            "f([]()\n      { g(); });",
            'f("a"\n      "b");',
            'out << "a"\n        << "b";',
            "f(1, // 1 つ目\n      2);",
        ):
            with self.subTest(statement=statement):
                self.assertEqual(placements(wrap_test(f"{statement} // [手順] - 呼び出す。")), [])

    def test_tag_below_the_statement_is_moved_with_the_trailing_tag(self) -> None:
        text = wrap_test("""
            EXPECT_CALL(mock, f()).WillOnce(Return(0)); // [Pre-Assert確認_正常系] - 1 回呼び出されること。
                                                        // [Pre-Assert手順] - 0 を返す。
            """)
        self.assertEqual(placements(text), [(3, CHECKER.BELOW_RULE)])
        self.assertEqual(
            fix_without_format(text),
            wrap_test("""
                // [Pre-Assert確認_正常系] - 1 回呼び出されること。
                // [Pre-Assert手順] - 0 を返す。
                EXPECT_CALL(mock, f()).WillOnce(Return(0));
                """),
        )

    def test_nested_statements_are_moved_from_the_inside(self) -> None:
        text = wrap_test(f"""
            f([]()
              {{
                  g(); // [手順] - 内側 {LONG}
              }}); // [手順] - 外側 {LONG}{LONG}
            """)
        fixed = fix_without_format(text)
        self.assertEqual(placements(fixed), [])
        self.assertEqual(
            fixed,
            wrap_test(f"""
                // [手順] - 外側 {LONG}{LONG}
                f([]()
                  {{
                      // [手順] - 内側 {LONG}
                      g();
                  }});
                """),
        )

    def test_statement_after_directive_and_label(self) -> None:
        text = wrap_test(f"""
            #if defined(_WIN32) || \\
                defined(OTHER)
            f(); // [手順] - {LONG}{LONG}
            #endif
            g(); // [手順] - {LONG}{LONG}
            switch (a)
            {{
            case 1:
                h(); // [手順] - {LONG}{LONG}
            }}
            """)
        fixed = fix_without_format(text)
        self.assertEqual(placements(fixed), [])
        self.assertIn(f"defined(OTHER)\n    // [手順] - {LONG}{LONG}\n    f();", fixed)
        self.assertIn(f"#endif\n    // [手順] - {LONG}{LONG}\n    g();", fixed)
        self.assertIn(f"case 1:\n        // [手順] - {LONG}{LONG}\n        h();", fixed)

    def test_comments_without_tags_and_outside_tests_are_ignored(self) -> None:
        self.assertEqual(placements(wrap_test(f"f(); // {LONG}{LONG}")), [])
        self.assertEqual(placements(f"void helper()\n{{\n    f(); // [手順] - {LONG}{LONG}\n}}\n"), [])


class UnknownTagTest(unittest.TestCase):
    def test_unknown_tags_are_reported(self) -> None:
        for tag in ("手順 回数=4", "状態確認 回数=4", "手順_2", "状態_正常系", "確認_正常", "Pre-Assert手順 回数=2"):
            with self.subTest(tag=tag):
                text = wrap_test(f"f(); // [{tag}] - 説明。")
                self.assertEqual(placements(text), [(3, CHECKER.UNKNOWN_RULE)])
                self.assertEqual(fix_without_format(text), text)

    def test_known_tags_and_other_brackets_are_valid(self) -> None:
        for tag in ("状態", "状態確認", "手順", "Pre-Assert手順", "確認_正常系", "確認_異常系 回数=PARAM*2",
                    "Pre-Assert確認_正常系 回数=2", "サブ手順参照 名前=sampleTest.Check", "0", "byte"):
            with self.subTest(tag=tag):
                self.assertEqual(placements(wrap_test(f"f(); // [{tag}] - 説明。")), [])


class FixTest(unittest.TestCase):
    def setUp(self) -> None:
        self._temp = tempfile.TemporaryDirectory()
        self.addCleanup(self._temp.cleanup)
        self.path = Path(self._temp.name) / "sampleTest.cc"
        self.text = wrap_test(f"""
            // Act
            int actual_ret =
                run(argc, argv); // [手順] - {LONG}{LONG[:8]}

            // Assert
            EXPECT_EQ(0, actual_ret); // [確認_正常系] - 戻り値が 0 であること。
            """)
        self.path.write_text(self.text, encoding="utf-8")

    def run_main(self, *arguments: str) -> tuple[int, str, str]:
        output, error = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(output), contextlib.redirect_stderr(error):
            result = CHECKER.main([*arguments, str(self.path)])
        return result, output.getvalue(), error.getvalue()

    def test_missing_clang_format_changes_nothing(self) -> None:
        with mock.patch.object(CHECKER.shutil, "which", return_value=None):
            result, _, error = self.run_main("--fix")
            self.assertEqual(self.run_main()[0], 1)
        self.assertEqual(result, 2)
        self.assertIn("--fix には clang-format が必要です", error)
        self.assertEqual(self.path.read_text(encoding="utf-8"), self.text)

    def test_remaining_findings_decide_the_exit_code(self) -> None:
        self.path.write_text(self.text.replace(" // [確認_正常系] - 戻り値が 0 であること。", ""), encoding="utf-8")
        with (
            mock.patch.object(CHECKER.shutil, "which", return_value="clang-format"),
            mock.patch.object(CHECKER, "format_source", side_effect=lambda _command, source, _path: source),
        ):
            result, output, _ = self.run_main("--fix")
        self.assertEqual(result, 1)
        self.assertIn("1 件のタグの置き場所を直しました", output)
        self.assertIn("test-comment-assertion-check", output)
        self.assertNotIn(CHECKER.FOLDED_RULE, output)

    @unittest.skipIf(os.name == "nt", "[Linux] clang-format は、Linux の CI のイメージにだけある")
    def test_fix_with_clang_format_is_stable(self) -> None:
        shutil.copy(CHECKER.WORKSPACE_ROOT / ".clang-format", self._temp.name)
        self.assertEqual(self.run_main("--fix")[0], 0)
        fixed = self.path.read_text(encoding="utf-8")
        self.assertIn(f"    // [手順] - {LONG}{LONG[:8]}\n    int actual_ret = run(argc, argv);\n", fixed)
        result, output, _ = self.run_main("--fix")
        self.assertEqual(result, 0)
        self.assertNotIn("直しました", output)
        self.assertEqual(self.path.read_text(encoding="utf-8"), fixed)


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

    def test_headers_are_checked(self) -> None:
        header = self.root / "nested" / "shared_cases.h"
        header.write_text(UNTAGGED, encoding="utf-8")
        result = run_check(str(self.root / "nested"))
        self.assertEqual(result.returncode, 1, result.stderr)
        self.assertIn(f"{header}:12:5: test-comment-assertion-check", result.stdout)
        self.assertIn("対象 2 ファイル", result.stdout)

    def test_missing_path_returns_2(self) -> None:
        result = run_check(str(self.root / "missing.cc"))
        self.assertEqual(result.returncode, 2)
        self.assertIn("見つかりません", result.stderr)


if __name__ == "__main__":
    unittest.main()
