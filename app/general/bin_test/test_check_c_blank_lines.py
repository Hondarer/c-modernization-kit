#!/usr/bin/env python3
"""check_c_blank_lines.py の単体テスト。"""

from __future__ import annotations

import contextlib
import importlib.util
import io
from pathlib import Path
import subprocess
import sys
import tempfile
import textwrap
import unittest
from unittest import mock


SCRIPT_PATH = Path(__file__).resolve().parent.parent / "bin/check_c_blank_lines.py"
SPEC = importlib.util.spec_from_file_location("check_c_blank_lines", SCRIPT_PATH)
assert SPEC is not None
assert SPEC.loader is not None
CHECKER = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = CHECKER
SPEC.loader.exec_module(CHECKER)


def source(text: str) -> str:
    return textwrap.dedent(text).lstrip("\n")


def kinds(text: str) -> list[tuple[int, str]]:
    """検出結果を、1 始まりの行番号と種別の組で返す。"""
    return [(index + 1, kind) for index, kind in CHECKER.find_gaps(source(text))]


class GapDetectionTest(unittest.TestCase):
    def test_consecutive_blocks(self) -> None:
        text = """
            int f(int rc)
            {
                if (rc == 0)
                {
                    return 1;
                }
                if (rc == 1)
                {
                    return 2;
                }

                return 0;
            }
            """
        self.assertEqual(kinds(text), [(7, "after-block")])

    def test_statement_after_block(self) -> None:
        text = """
            void f(int *p)
            {
                if (p == NULL)
                {
                    return;
                }
                *p = 1;
                g();
            }
            """
        self.assertEqual(kinds(text), [(7, "after-block")])

    def test_do_while_end_is_block_end(self) -> None:
        text = """
            void f(void)
            {
                do
                {
                    g();
                } while (h() != 0);
                g();
                g();
            }
            """
        self.assertEqual(kinds(text), [(7, "after-block")])

    def test_block_after_statement(self) -> None:
        text = """
            void f(int a)
            {
                g();
                if (a != 0)
                {
                    g();
                }
            }
            """
        self.assertEqual(kinds(text), [(4, "before-block")])

    def test_block_after_assignment_judged_in_condition_is_exempt(self) -> None:
        text = """
            int f(void)
            {
                int rc;

                rc = g();
                if (rc != 0)
                {
                    return rc;
                }

                ctx->state = h();
                while (ctx->state == 0)
                {
                    ctx->state = h();
                }

                for (int i = g(); i < 3; i++)
                {
                    g();
                }

                return 0;
            }
            """
        self.assertEqual(kinds(text), [])

    def test_block_after_assignment_not_in_condition(self) -> None:
        text = """
            int f(void)
            {
                int rc = g();
                if (h() != 0)
                {
                    return rc;
                }

                return 0;
            }
            """
        self.assertEqual(kinds(text), [(4, "before-block")])

    def test_do_is_not_exempt(self) -> None:
        text = """
            void f(void)
            {
                int deadline = g();
                do
                {
                    h();
                } while (now() < deadline);
            }
            """
        self.assertEqual(kinds(text), [(4, "before-block")])

    def test_preceding_comment(self) -> None:
        text = """
            void f(void)
            {
                /* ブロックの先頭は対象外。 */
                g();
                /* 前の処理と切り離す。 */
                g();
                /*
                 * 複数行の前置コメント。
                 */
                /* 別のコメントの直後は対象外。 */
                g(); /* 後置コメントは対象外 */
                switch (h())
                {
                case 0:
                    /* ラベルの直後は対象外。 */
                    break;
                default:
                    break;
                }
            }
            """
        self.assertEqual(kinds(text), [(5, "comment"), (7, "comment"), (12, "before-block")])

    def test_tag_comments_follow_the_same_rule(self) -> None:
        text = """
            TEST(sampleTest, runs)
            {
                // Arrange
                // [状態] - 段階のコメントの直後は対象外。
                int a = 1;
                // [状態] - 文の後は対象。
                int b = 2; // [状態] - 行末は対象外。
                // [手順] - 行末にタグがある文の後も対象。
                run(a, b);
                EXPECT_CALL(mock, f(_))
                    .WillOnce(
                        [&](int value)
                        {
                            keep(value);
                            // [Pre-Assert確認_正常系] - 引数の括弧の中は対象外。
                            EXPECT_EQ(1, value);
                        });
            }
            """
        self.assertEqual(kinds(text), [(6, "comment"), (8, "comment")])

    def test_subprocedure_marks_belong_to_the_code_above(self) -> None:
        text = """
            class sampleTest : public Test
            {
                // [サブ手順 名前=sampleTest.TearDown]
                void TearDown() override
                {
                    dispose_all();
                }
                // [サブ手順終了]
            };

            TEST_F(sampleTest, runs)
            {
                prepare();
                // [サブ手順参照 名前=sampleTest.Check]
                check();
            }
            // [サブ手順参照 名前=sampleTest.TearDown]
            // [サブ手順参照 名前=sampleTest.Base]
            """
        self.assertEqual(kinds(text), [(14, "comment")])

    def test_ordinary_comment_after_function_is_reported(self) -> None:
        text = """
            void f(void)
            {
            }
            // 次の関数の説明。
            void g(void);
            """
        self.assertEqual(kinds(text), [(4, "comment")])

    def test_comment_aligned_with_trailing_comment_is_its_continuation(self) -> None:
        # 2 つ目の文は全角の文字を含むため、文字数ではなく桁数でそろう。
        text = """
            void f(void)
            {
                g(); // 後置コメント。
                     // 後置コメントの続き。
                h("あ"); // 後置コメント。
                         // 後置コメントの続き。
                g(); // 後置コメント。
                // 前置コメント。
                g();
            }
            """
        self.assertEqual(kinds(text), [(8, "comment")])

    def test_raw_string_contents_are_not_code(self) -> None:
        text = """
            TEST(sampleTest, runs)
            {
                const char *a = R"({"key": "}")";
                const wchar_t *b = LR"x(
            // 文字列の中のコメント
            #define 文字列の中の指令
            }}} ")" )x";
                g("R\\"(", 'a');
                // 前置コメント。
                g();
            }
            // [サブ手順参照 名前=sampleTest.TearDown]
            """
        self.assertEqual(kinds(text), [(9, "comment")])

    def test_case_label_after_single_statement_case(self) -> None:
        text = """
            int f(int a)
            {
                switch (a)
                {
                case 0:
                    return 1;
                case 1:
                {
                    return 2;
                }
                default:
                    return 3;
                }
            }
            """
        self.assertEqual(kinds(text), [])

    def test_comment_after_block(self) -> None:
        text = """
            void f(int a)
            {
                if (a != 0)
                {
                    g();
                }
                /* ブロックの後の前置コメント。 */
                g();
            }
            """
        self.assertEqual(kinds(text), [(7, "comment")])

    def test_comment_before_else_is_reported_and_not_fixed(self) -> None:
        text = source(
            """
            void f(int a)
            {
                if (a == 0)
                {
                    g();
                }
                /* else 側の説明 */
                else
                {
                    g();
                }
            }
            """
        )
        self.assertEqual([(index + 1, kind) for index, kind in CHECKER.find_gaps(text)], [(7, "comment-before-else")])
        self.assertEqual(CHECKER.insert_gaps(text, CHECKER.find_gaps(text)), text)

    def test_comment_before_else_across_blank_line_is_reported_and_not_fixed(self) -> None:
        text = source(
            """
            void f(int a)
            {
                if (a)
                {
                    g();
                }

                /* else 側の説明 */
                else
                {
                    g();
                }
            }
            """
        )
        self.assertEqual([(index + 1, kind) for index, kind in CHECKER.find_gaps(text)], [(8, "comment-before-else")])
        self.assertEqual(CHECKER.insert_gaps(text, CHECKER.find_gaps(text)), text)

    def test_comment_before_else_reports_each_comment_separated_by_blank(self) -> None:
        text = source(
            """
            void f(int a)
            {
                if (a)
                {
                    g();
                }
                /* 1 つ目の説明 */

                /* 2 つ目の説明 */
                else
                {
                    g();
                }
            }
            """
        )
        self.assertEqual(
            [(index + 1, kind) for index, kind in CHECKER.find_gaps(text)],
            [(7, "comment-before-else"), (9, "comment-before-else")],
        )

    def test_blank_line_and_comment_before_other_statement_is_not_comment_before_else(self) -> None:
        text = """
            void f(int a)
            {
                if (a)
                {
                    g();
                }

                /* 次の処理の説明 */
                g();
            }
            """
        self.assertEqual(kinds(text), [])

    def test_comment_inside_parentheses_is_exempt(self) -> None:
        text = """
            void f(void)
            {
                g(1,
                  /* 引数の説明 */
                  2);
            }
            """
        self.assertEqual(kinds(text), [])

    def test_final_return(self) -> None:
        text = """
            int f(int a)
            {
                int b = a + 1;
                int c = b + 1;
                return c;
            }
            """
        self.assertEqual(kinds(text), [(5, "final-return")])

    def test_final_return_in_short_function_is_exempt(self) -> None:
        text = """
            int f(const struct s *c)
            {
                int state = c->state;
                return state;
            }

            int g(void)
            {
                return 0;
            }

            int h(void)
            {
                g();
                g();

                /* 前置コメントの直後は対象外。 */
                return 0;
            }
            """
        self.assertEqual(kinds(text), [])

    def test_final_return_counts_statements_per_preprocessor_branch(self) -> None:
        text = """
            void *f(void *p, int order)
            {
            #if defined(COMPILER_GCC)
                return g(p, order);
            #elif defined(COMPILER_MSVC)
                (void)order;
                return h(p);
            #endif
            }
            """
        self.assertEqual(kinds(text), [])

    def test_final_return_after_block_in_short_function(self) -> None:
        text = """
            int f(int rc)
            {
                if (rc != 0)
                {
                    return 1;
                }
                return 0;
            }
            """
        self.assertEqual(kinds(text), [(7, "after-block")])

    def test_final_return_after_label_is_exempt(self) -> None:
        text = """
            int f(void)
            {
                int ret = g();

                g();
            cleanup:
                return ret;
            }
            """
        self.assertEqual(kinds(text), [])

    def test_else_and_outer_brace_and_label_are_exempt(self) -> None:
        text = """
            void f(int a)
            {
                if (a == 0)
                {
                    g();
                }
                else if (a == 1)
                {
                    g();
                }
                else
                {
                    switch (a)
                    {
                    case 2:
                    {
                        g();
                    }
                    case 3:
                        break;
                    default:
                        break;
                    }
                }
            }
            """
        self.assertEqual(kinds(text), [])

    def test_preprocessor_and_strings_are_ignored(self) -> None:
        text = """
            #define M(x) \\
                do \\
                { \\
                    g(x); \\
                } while (0)

            void f(void)
            {
                const char *s = "{ /* not a comment */";
                char c = '}';
            #if defined(A)
                g();
            #endif
                g();
            }
            """
        self.assertEqual(kinds(text), [])

    def test_aggregate_and_function_end_are_not_blocks(self) -> None:
        text = """
            struct s
            {
                int a;
            };
            static const int table[] = {
                1,
                2,
            };
            int f(void)
            {
                return 0;
            }
            int g(void)
            {
                return 0;
            }
            """
        self.assertEqual(kinds(text), [])

    def test_doxygen_marker_valid_patterns(self) -> None:
        text = """
            /* ファイルの見出し */

            /* Doxygen コメントは、宣言に記載 */

            int f(void)
            {
                return 0;
            }

            /* Doxygen コメントは、宣言に記載 */

            /**
             * @details 実装に固有の補足です。
             */
            int g(void)
            {
                return 0;
            }
            """
        self.assertEqual(kinds(text), [])

    def test_doxygen_marker_current_text(self) -> None:
        text = """
            /* Doxygen コメントは、宣言に記載 */

            static int f(void)
            {
                return 0;
            }

            /* Doxygen コメントは、宣言に記載 */
            static int g(void)
            {
                return 0;
            }
            """
        self.assertEqual(kinds(text), [(9, "doxygen-marker-blank")])

    def test_doxygen_marker_blank_detection_and_fix(self) -> None:
        text = source(
            """
            /* Doxygen コメントは、宣言に記載 */
            int f(void)
            {
                return 0;
            }

              /* Doxygen コメントは、宣言に記載 */
            /**
             * @details 実装に固有の補足です。
             */
            int g(void)
            {
                return 0;
            }
            """
        )
        self.assertEqual(
            [(index + 1, kind) for index, kind in CHECKER.find_gaps(text)],
            [(2, "doxygen-marker-blank"), (8, "doxygen-marker-blank")],
        )
        fixed = CHECKER.insert_gaps(text, CHECKER.find_gaps(text))
        expected = source(
            """
            /* Doxygen コメントは、宣言に記載 */

            int f(void)
            {
                return 0;
            }

              /* Doxygen コメントは、宣言に記載 */

            /**
             * @details 実装に固有の補足です。
             */
            int g(void)
            {
                return 0;
            }
            """
        )
        self.assertEqual(fixed, expected)
        self.assertEqual(CHECKER.find_gaps(fixed), [])

    def test_comment_before_marker_detection_and_not_fixed(self) -> None:
        text = source(
            """
            /* 1 行の説明。 */
            /* Doxygen コメントは、宣言に記載 */

            int f(void)
            {
                return 0;
            }

            /*
             * 複数行の説明。
             */
            /* Doxygen コメントは、宣言に記載 */

            int g(void)
            {
                return 0;
            }
            """
        )
        self.assertEqual(
            [(index + 1, kind) for index, kind in CHECKER.find_gaps(text)],
            [(2, "comment-before-marker"), (12, "comment-before-marker")],
        )
        self.assertEqual(CHECKER.insert_gaps(text, CHECKER.find_gaps(text)), text)

    def test_comment_before_marker_and_blank_together(self) -> None:
        text = source(
            """
            /* 関数の説明。 */
            /* Doxygen コメントは、宣言に記載 */
            int f(void)
            {
                return 0;
            }
            """
        )
        gaps = CHECKER.find_gaps(text)
        self.assertEqual(
            [(index + 1, kind) for index, kind in gaps],
            [(2, "comment-before-marker"), (3, "doxygen-marker-blank")],
        )
        fixed = CHECKER.insert_gaps(text, gaps)
        expected = source(
            """
            /* 関数の説明。 */
            /* Doxygen コメントは、宣言に記載 */

            int f(void)
            {
                return 0;
            }
            """
        )
        self.assertEqual(fixed, expected)
        self.assertEqual(
            [(index + 1, kind) for index, kind in CHECKER.find_gaps(fixed)],
            [(2, "comment-before-marker")],
        )

    def test_doxygen_comment_before_marker_is_exempt(self) -> None:
        text = """
            /** @brief 1 行の Doxygen コメントです。 */
            /* Doxygen コメントは、宣言に記載 */

            int f(void)
            {
                return 0;
            }

            /**
             * @brief 複数行の Doxygen コメントです。
             */
            /* Doxygen コメントは、宣言に記載 */

            int g(void)
            {
                return 0;
            }
            """
        self.assertEqual(kinds(text), [])

    def test_marker_text_inside_comment_or_string_is_ignored(self) -> None:
        text = """
            /*
            /* Doxygen コメントは、宣言に記載 */
             * コメントの中の文字列はマーカーではない。
             */
            int f(void)
            {
                const char *s =
                    "/* Doxygen コメントは、宣言に記載 */";
                return s != NULL;
            }
            """
        self.assertEqual(kinds(text), [])


class FixTest(unittest.TestCase):
    def test_insert_gaps(self) -> None:
        text = source(
            """
            int f(int rc)
            {
                g();
                if (rc == 0)
                {
                    return 1;
                }
                g();
                /* 説明。 */
                g();
                g();
                return 0;
            }
            """
        )
        fixed = CHECKER.insert_gaps(text, CHECKER.find_gaps(text))
        expected = source(
            """
            int f(int rc)
            {
                g();

                if (rc == 0)
                {
                    return 1;
                }

                g();

                /* 説明。 */
                g();
                g();

                return 0;
            }
            """
        )
        self.assertEqual(fixed, expected)
        self.assertEqual(CHECKER.find_gaps(fixed), [])


class MainTest(unittest.TestCase):
    def test_check_and_fix_with_japanese(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "sample.c"
            path.write_text(source(
                """
                void f(void)
                {
                    g();
                    /* 日本語の前置コメント。 */
                    g();
                }
                """
            ), encoding="utf-8")

            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(CHECKER.main([directory]), 1)
            self.assertIn("sample.c:4: comment: /* 日本語の前置コメント。 */", output.getvalue())

            with contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(CHECKER.main(["--fix", str(path)]), 0)
                self.assertEqual(CHECKER.main([str(path)]), 0)
            self.assertIn("    g();\n\n    /* 日本語", path.read_text(encoding="utf-8"))

    def test_default_targets_are_first_party_sources(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            names = ["app/a/prod/a.c", "app/a/test/a.cc", "framework/testfw/include/a.h", "framework/testfw/gtest/a.h",
                     "framework/other/a.c", "app/a/prod/a.txt"]
            for name in names:
                (root / name).parent.mkdir(parents=True, exist_ok=True)
                (root / name).write_text("void f(void)\n{\n    g();\n    /* a */\n    g();\n}\n", encoding="utf-8")
            subprocess.run(["git", "-C", directory, "init", "-q"], check=True)
            subprocess.run(["git", "-C", directory, "add", "-A"], check=True)
            (root / "app/a/prod/untracked.c").write_text("", encoding="utf-8")

            output = io.StringIO()
            with (
                mock.patch.object(CHECKER, "WORKSPACE_ROOT", root),
                mock.patch.object(CHECKER.os.path, "relpath", side_effect=lambda path: path),
                contextlib.redirect_stdout(output),
            ):
                self.assertEqual([path.relative_to(root).as_posix() for path in CHECKER.default_files()],
                                 ["app/a/prod/a.c", "app/a/test/a.cc", "framework/testfw/include/a.h"])
                self.assertEqual(CHECKER.main([]), 1)
            self.assertEqual(len(output.getvalue().splitlines()), 3)

    def test_default_targets_outside_repository_return_2(self) -> None:
        with tempfile.TemporaryDirectory() as directory, contextlib.redirect_stderr(io.StringIO()) as error:
            # 親のディレクトリの Git リポジトリを探させない。
            with (
                mock.patch.object(CHECKER, "WORKSPACE_ROOT", Path(directory)),
                mock.patch.dict(CHECKER.os.environ, {"GIT_CEILING_DIRECTORIES": str(Path(directory).resolve().parent)}),
            ):
                self.assertEqual(CHECKER.main([]), 2)
            self.assertIn("git ls-files に失敗しました", error.getvalue())

    def test_fix_twice_changes_nothing(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "sampleTest.cc"
            path.write_text(source(
                """
                TEST(sampleTest, runs)
                {
                    int a = 1;
                    // [手順] - f() を呼び出す。
                    f(a);
                }
                // [サブ手順参照 名前=sampleTest.TearDown]
                """
            ), encoding="utf-8")
            with contextlib.redirect_stdout(io.StringIO()):
                CHECKER.main(["--fix", str(path)])
                fixed = path.read_text(encoding="utf-8")
                self.assertEqual(CHECKER.main([str(path)]), 0)
                CHECKER.main(["--fix", str(path)])
            self.assertIn("int a = 1;\n\n    // [手順]", fixed)
            self.assertIn("}\n// [サブ手順参照", fixed)
            self.assertEqual(path.read_text(encoding="utf-8"), fixed)

    def test_fix_skips_comment_before_marker(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "marker.c"
            original = source(
                """
                /* 関数の説明。 */
                /* Doxygen コメントは、宣言に記載 */

                int f(void)
                {
                    return 0;
                }
                """
            )
            path.write_text(original, encoding="utf-8")

            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(CHECKER.main([str(path)]), 1)
            self.assertIn(
                "marker.c:2: comment-before-marker: /* Doxygen コメントは、宣言に記載 */",
                output.getvalue(),
            )

            fix_output = io.StringIO()
            with contextlib.redirect_stdout(fix_output):
                self.assertEqual(CHECKER.main(["--fix", str(path)]), 0)
            self.assertEqual(fix_output.getvalue(), "")
            self.assertEqual(path.read_text(encoding="utf-8"), original)


if __name__ == "__main__":
    unittest.main()
