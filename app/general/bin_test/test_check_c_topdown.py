#!/usr/bin/env python3
"""check_c_topdown.py の単体テスト。"""

from __future__ import annotations

import contextlib
import importlib.util
import io
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import textwrap
import unittest


SCRIPT_PATH = Path(__file__).resolve().parent.parent / "bin/check_c_topdown.py"
SPEC = importlib.util.spec_from_file_location("check_c_topdown", SCRIPT_PATH)
assert SPEC is not None
assert SPEC.loader is not None
CHECKER = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = CHECKER
SPEC.loader.exec_module(CHECKER)


def source(text: str) -> str:
    return textwrap.dedent(text).lstrip("\n")


def findings(text: str) -> list[tuple[int, str, str]]:
    """検出結果を、1 始まりの行番号、レベル、種別の組で返す。"""
    return [(item.line, item.level, item.rule) for item in CHECKER.check_text(source(text), "sample.c")]


class MissingPrototypeTest(unittest.TestCase):
    def test_static_definition_without_prototype(self) -> None:
        text = """
            #include "sample.h"

            static int helper(int value)
            {
                return value + 1;
            }

            int sample_run(int value)
            {
                return helper(value);
            }
            """
        self.assertEqual(findings(text), [
            (3, "error", "missing-prototype"),
            (8, "error", "non-topdown-order"),
        ])

    def test_topdown_file_has_no_finding(self) -> None:
        text = """
            #include "sample.h"

            static int helper(int value);
            static void unused_helper(void);

            static int counter = 0;

            int sample_run(int value)
            {
                return helper(value);
            }

            static int helper(int value)
            {
                return value + counter;
            }

            static void unused_helper(void)
            {
            }
            """
        self.assertEqual(findings(text), [])

    def test_macro_invocation_without_semicolon_is_parsed(self) -> None:
        text = """
            #include "sample.h"

            static int helper(int value);

            DEFINE_GETTER(sample_get_a, a, int)
            DEFINE_GETTER(sample_get_b,
                          b, int)

            int sample_run(int value)
            {
                return helper(value);
            }

            static int helper(int value)
            {
                return value + 1;
            }
            """
        self.assertEqual(findings(text), [])

    def test_prototype_after_first_definition_is_missing(self) -> None:
        text = """
            int sample_run(void)
            {
                return 0;
            }

            static void helper(void);

            static void helper(void)
            {
            }
            """
        self.assertEqual(findings(text), [(8, "error", "missing-prototype")])

    def test_prototype_without_static_is_not_accepted(self) -> None:
        text = """
            void helper(void);

            int sample_run(void)
            {
                return 0;
            }

            static void helper(void)
            {
            }
            """
        self.assertEqual(findings(text), [(8, "error", "missing-prototype")])

    def test_static_inline_is_treated_as_static(self) -> None:
        text = """
            static inline int twice(int value);

            int sample_run(int value)
            {
                return twice(value);
            }

            static inline int twice(int value)
            {
                return value * 2;
            }

            static inline int missing(void)
            {
                return 0;
            }
            """
        self.assertEqual(findings(text), [(13, "error", "missing-prototype")])

    def test_attributes_and_multiline_declarators(self) -> None:
        text = """
            static void fail(const char *message) __attribute__((noreturn));
            static int
            compute(int left,
                    int right);

            int sample_run(void)
            {
                compute(1, 2);
                fail("x");
            }

            static void fail(const char *message)
            {
            }

            static int
            compute(int left,
                    int right)
            {
                return left + right;
            }
            """
        self.assertEqual(findings(text), [])

    def test_function_pointer_variable_is_not_prototype(self) -> None:
        text = """
            static void (*callback)(void);
            static int (*const table[2])(int) = {0};

            int sample_run(void)
            {
                return 0;
            }

            static void callback_impl(void)
            {
            }
            """
        self.assertEqual(findings(text), [(9, "error", "missing-prototype")])

    def test_comments_and_literals_are_ignored(self) -> None:
        text = """
            /* static void ghost(void) { } */
            // static void ghost2(void) { }
            static const char *text = "static void ghost3(void) { }";
            static const char brace = '{';

            int sample_run(void)
            {
                return text[0] == brace;
            }
            """
        self.assertEqual(findings(text), [])


class NonTopdownOrderTest(unittest.TestCase):
    def test_public_function_after_static_function(self) -> None:
        text = """
            static void helper(void);

            static void helper(void)
            {
            }

            void sample_open(void)
            {
                helper();
            }

            void sample_close(void)
            {
            }
            """
        self.assertEqual(findings(text), [
            (7, "error", "non-topdown-order"),
            (12, "error", "non-topdown-order"),
        ])

    def test_entry_function_must_be_first_definition(self) -> None:
        text = """
            int sample_internal_value(void)
            {
                return 0;
            }

            int main(void)
            {
                return sample_internal_value();
            }
            """
        self.assertEqual(findings(text), [(6, "error", "non-topdown-order")])

    def test_entry_function_first_is_accepted(self) -> None:
        text = """
            static int helper(void);

            int main(void)
            {
                return helper();
            }

            int sample_value(void)
            {
                return 0;
            }

            static int helper(void)
            {
                return sample_value();
            }
            """
        self.assertEqual(findings(text), [])

    def test_wmain_is_entry_function(self) -> None:
        text = """
            int sample_value(void)
            {
                return 0;
            }

            int wmain(void)
            {
                return 0;
            }
            """
        self.assertEqual(findings(text), [(6, "error", "non-topdown-order")])

    def test_call_direction_is_not_checked(self) -> None:
        text = """
            static int is_odd(int value);
            static int is_even(int value);

            int sample_parity(int value)
            {
                return is_even(value);
            }

            static int is_odd(int value)
            {
                return value == 0 ? 0 : is_even(value - 1);
            }

            static int is_even(int value)
            {
                return value == 0 ? 1 : is_odd(value - 1);
            }
            """
        self.assertEqual(findings(text), [])


class ConditionalCompilationTest(unittest.TestCase):
    def test_duplicated_definitions_in_branches(self) -> None:
        text = """
            static int platform_value(void);

            int sample_value(void)
            {
                return platform_value();
            }

            #if defined(PLATFORM_LINUX)
            static int platform_value(void)
            {
                return 1;
            }
            #else
            static int platform_value(void)
            {
                return 2;
            }
            #endif
            """
        self.assertEqual(findings(text), [])

    def test_each_duplicated_main_definition_is_evaluated(self) -> None:
        text = """
            static int helper(void);

            static int helper(void)
            {
                return 0;
            }

            #if defined(PLATFORM_LINUX)
            int sample_value(void)
            {
                return helper();
            }
            #else
            int sample_value(void)
            {
                return helper();
            }
            #endif
            """
        self.assertEqual(findings(text), [
            (9, "error", "non-topdown-order"),
            (14, "error", "non-topdown-order"),
        ])

    def test_prototype_in_any_branch_counts(self) -> None:
        text = """
            #if defined(PLATFORM_WINDOWS)
            static int windows_only(void);
            #endif

            int sample_value(void)
            {
                return 0;
            }

            #if defined(PLATFORM_WINDOWS)
            static int windows_only(void)
            {
                return 0;
            }
            #endif
            """
        self.assertEqual(findings(text), [])

    def test_whole_file_condition(self) -> None:
        text = """
            #include <cplat/base/platform.h>

            #if defined(PLATFORM_LINUX)

                #include <unistd.h>

            static int helper(void);

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return 0;
            }

            #elif defined(PLATFORM_WINDOWS)
                #pragma warning(disable : 4206)
            #endif
            """
        self.assertEqual(findings(text), [])

    def test_each_branch_of_whole_file_condition_is_evaluated(self) -> None:
        text = """
            #include "sample.h"

            #if defined(PLATFORM_WINDOWS)

            static int helper(void);

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return 2;
            }

            #elif defined(PLATFORM_LINUX)

            static int helper(void);

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return 1;
            }

            #endif
            """
        self.assertEqual(findings(text), [])

    def test_missing_prototype_is_detected_in_each_branch(self) -> None:
        text = """
            #if defined(PLATFORM_WINDOWS)

            static int helper(void);

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return 2;
            }

            #else

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return 1;
            }

            #endif
            """
        self.assertEqual(findings(text), [(22, "error", "missing-prototype")])

    def test_non_topdown_order_is_detected_in_each_branch(self) -> None:
        text = """
            #if defined(PLATFORM_WINDOWS)

            static int helper(void);

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return 2;
            }

            #else

            static int helper(void);

            static int helper(void)
            {
                return 1;
            }

            int sample_value(void)
            {
                return helper();
            }

            #endif
            """
        self.assertEqual(findings(text), [(24, "error", "non-topdown-order")])

    def test_order_mismatch_is_detected_in_each_branch(self) -> None:
        text = """
            #if defined(PLATFORM_WINDOWS)

            static int first(void);
            static int second(void);

            int sample_value(void)
            {
                return first() + second();
            }

            static int first(void)
            {
                return 1;
            }

            static int second(void)
            {
                return 2;
            }

            #else

            static int second(void);
            static int first(void);

            int sample_value(void)
            {
                return first() + second();
            }

            static int first(void)
            {
                return 1;
            }

            static int second(void)
            {
                return 2;
            }

            #endif
            """
        self.assertEqual(findings(text), [(23, "warning", "order-mismatch")])

    def test_prototype_before_whole_file_condition_counts(self) -> None:
        text = """
            #include "sample.h"

            static int helper(void);

            #if defined(PLATFORM_WINDOWS)

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return 2;
            }

            #else

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return 1;
            }

            #endif
            """
        self.assertEqual(findings(text), [])

    def test_nested_whole_file_condition_is_evaluated(self) -> None:
        text = """
            #if defined(SAMPLE_FEATURE)

            #include "sample.h"

            #if defined(PLATFORM_WINDOWS)

            static int helper(void);

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return 2;
            }

            #else

            static int helper(void);

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return 1;
            }

            #endif

            #endif
            """
        self.assertEqual(findings(text), [])


class OrderMismatchTest(unittest.TestCase):
    def test_declaration_order_differs(self) -> None:
        text = """
            static void first(void);
            static void second(void);

            void sample_run(void)
            {
            }

            static void second(void)
            {
            }

            static void first(void)
            {
            }
            """
        self.assertEqual(findings(text), [(1, "warning", "order-mismatch")])

    def test_warning_does_not_fail(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = make_repository(Path(directory), {
                "app/sample/prod/src/sample.c": source(
                    """
                    static void b(void);
                    static void a(void);

                    static void a(void)
                    {
                    }

                    static void b(void)
                    {
                    }
                    """
                ),
            })
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(CHECKER.main([str(path / "app/sample/prod")]), 0)
            self.assertIn("sample.c:1: warning: [order-mismatch]", output.getvalue())
            self.assertIn("対象 1 ファイル、エラー 0 件、警告 1 件", output.getvalue())


class ParseErrorTest(unittest.TestCase):
    def test_unbalanced_braces(self) -> None:
        text = """
            int sample_run(void)
            {
                if (1)
                {
                    return 0;
            }
            """
        self.assertEqual(findings(text), [(1, "error", "parse-error")])

    def test_unbalanced_conditional_directive(self) -> None:
        definition = """
            int sample_value(void)
            {
                return 0;
            }
            """
        cases = (
            (source(definition) + "#endif\n", "5 行目の #endif に対応する #if がありません"),
            ("#if defined(PLATFORM_LINUX)\n" + source(definition), "1 行目の #if が閉じていません"),
            (source(definition) + "#else\n", "5 行目の #else に対応する #if がありません"),
        )
        for text, message in cases:
            with self.subTest(message=message):
                self.assertEqual(findings(text), [(1, "error", "parse-error")])
                self.assertIn(message, CHECKER.check_text(source(text), "sample.c")[0].message)


def make_repository(root: Path, files: dict[str, str]) -> Path:
    """一時ディレクトリに Git リポジトリを作り、ファイルを追跡させる。"""
    run_git(root, "init", "-q")
    for name, content in files.items():
        path = root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8")
        run_git(root, "add", "-f", name)
    return root


def run_git(root: Path, *arguments: str) -> None:
    subprocess.run(["git", "-C", str(root), *arguments], check=True, capture_output=True)


class MixedPartialGroupTest(unittest.TestCase):
    def test_mixed_partial_condition_is_reported_as_warning(self) -> None:
        text = """
            #include "sample.h"

            #if defined(PLATFORM_LINUX)
            #include <unistd.h>
            int sample_linux(void)
            {
                return 1;
            }
            #endif

            int sample_run(void)
            {
                return 0;
            }
            """
        self.assertEqual(findings(text), [(3, "warning", "mixed-partial-group")])
        result = CHECKER.check_text(source(text), "sample.c")
        self.assertEqual(
            result[0].format(),
            "sample.c:3: warning: [mixed-partial-group] 3 行目の条件付きコンパイルの分岐に、"
            "関数定義と関数定義以外の要素が混在しています (4 行目の #include)",
        )

    def test_pure_partial_condition_and_whole_file_condition_are_not_reported(self) -> None:
        pure = """
            #include "sample.h"

            #if defined(PLATFORM_LINUX)
            int sample_value(void)
            {
                return 2;
            }
            #else
            int sample_value(void)
            {
                return 1;
            }
            #endif

            int sample_run(void)
            {
                return sample_value();
            }
            """
        whole = """
            #if defined(PLATFORM_LINUX)
            #include <unistd.h>
            int sample_run(void)
            {
                return 0;
            }
            #endif
            """
        self.assertEqual(findings(pure), [])
        self.assertEqual(findings(whole), [])

    def test_element_in_nested_condition_is_reported_for_outer_condition(self) -> None:
        text = """
            #if defined(PLATFORM_LINUX)
            int sample_linux(void)
            {
                return 1;
            }
            #  if defined(SAMPLE_DEBUG)
            #define SAMPLE_TAG 1
            #  endif
            #endif

            int sample_run(void)
            {
                return 0;
            }
            """
        self.assertEqual(findings(text), [(1, "warning", "mixed-partial-group")])
        result = CHECKER.check_text(source(text), "sample.c")
        self.assertIn("7 行目の #define", result[0].message)

    def test_main_returns_zero_for_warning_only(self) -> None:
        text = source(
            """
            #if defined(PLATFORM_LINUX)
            #include <unistd.h>
            int sample_linux(void)
            {
                return 1;
            }
            #endif

            int sample_run(void)
            {
                return 0;
            }
            """
        )
        with tempfile.TemporaryDirectory() as directory:
            root = make_repository(Path(directory), {"app/sample/prod/src/sample.c": text})
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(CHECKER.main([str(root / "app/sample/prod/src/sample.c")]), 0)
            self.assertIn("[mixed-partial-group]", output.getvalue())
            self.assertIn("対象 1 ファイル、エラー 0 件、警告 1 件", output.getvalue())


class TargetSelectionTest(unittest.TestCase):
    BAD = source(
        """
        static void helper(void)
        {
        }
        """
    )

    def test_only_tracked_regular_files_under_app_prod(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = make_repository(Path(directory), {
                "app/sample/prod/src/tracked.c": self.BAD,
                "app/sample/prod/src/ignored.c": self.BAD,
                "app/sample/test/src/test_only.c": self.BAD,
                ".gitignore": "ignored.c\nuntracked.c\n",
            })
            prod = root / "app/sample/prod/src"
            (prod / "untracked.c").write_text(self.BAD, encoding="utf-8")
            (prod / "new.c").write_text(self.BAD, encoding="utf-8")
            selector = CHECKER.TargetSelector()
            targets, excluded = CHECKER.collect_targets([str(root / "app")], selector)
            self.assertEqual([path.name for path in targets], ["tracked.c"])
            self.assertEqual(excluded, [])
            self.assertEqual(selector.exclusion_reason(prod / "ignored.c"), "ignore 対象です")
            self.assertEqual(selector.exclusion_reason(prod / "new.c"), "Git で追跡されていません")
            self.assertEqual(
                selector.exclusion_reason(root / "app/sample/test/src/test_only.c"),
                "app/<name>/prod/ 配下ではありません",
            )

    def test_symbolic_link_is_excluded(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = make_repository(Path(directory), {"app/sample/prod/src/real.c": self.BAD})
            link = root / "app/sample/prod/lib/link.c"
            link.parent.mkdir(parents=True)
            try:
                os.symlink(root / "app/sample/prod/src/real.c", link)
            except OSError as error:
                self.skipTest(f"[Privilege] シンボリック リンクを作成できません: {error}")
            run_git(root, "add", "-f", "app/sample/prod/lib/link.c")
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(CHECKER.main([str(link)]), 0)
            self.assertIn("link.c: 対象外のため検査しません (シンボリック リンクです)", output.getvalue())
            self.assertIn("対象 0 ファイル", output.getvalue())
            targets, _ = CHECKER.collect_targets([str(root / "app")], CHECKER.TargetSelector())
            self.assertEqual([path.name for path in targets], ["real.c"])

    def test_main_reports_errors_with_japanese_messages(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = make_repository(Path(directory), {
                "app/sample/prod/src/sample.c": "/* 日本語のコメント。 */\n" + self.BAD,
            })
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(CHECKER.main([str(root / "app/sample/prod/src/sample.c")]), 1)
            self.assertIn(
                "sample.c:2: error: [missing-prototype] static 関数 helper の前方プロトタイプ宣言が、"
                "最初の関数定義より前にありません",
                output.getvalue(),
            )
            self.assertIn("対象 1 ファイル、エラー 1 件、警告 0 件", output.getvalue())


    def test_untracked_file_is_target_only_when_explicitly_allowed(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = make_repository(Path(directory), {
                "app/sample/prod/src/tracked.c": self.BAD,
                ".gitignore": "ignored.c\n",
            })
            prod = root / "app/sample/prod/src"
            (prod / "new.c").write_text(self.BAD, encoding="utf-8")
            selector = CHECKER.TargetSelector()
            targets, excluded = CHECKER.collect_targets([str(prod / "new.c")], selector, allow_untracked=True)
            self.assertEqual([path.name for path in targets], ["new.c"])
            self.assertEqual(excluded, [])
            targets, excluded = CHECKER.collect_targets([str(prod / "new.c")], selector)
            self.assertEqual(targets, [])
            self.assertEqual(excluded, [(prod / "new.c", "Git で追跡されていません")])

    def test_untracked_ignored_file_is_excluded(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = make_repository(Path(directory), {
                "app/sample/prod/src/tracked.c": self.BAD,
                ".gitignore": "ignored.c\n",
            })
            prod = root / "app/sample/prod/src"
            (prod / "ignored.c").write_text(self.BAD, encoding="utf-8")
            targets, excluded = CHECKER.collect_targets(
                [str(prod / "ignored.c")], CHECKER.TargetSelector(), allow_untracked=True,
            )
            self.assertEqual(targets, [])
            self.assertEqual(excluded, [(prod / "ignored.c", "ignore 対象です")])

    def test_directory_does_not_include_untracked_file_even_if_allowed(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = make_repository(Path(directory), {"app/sample/prod/src/tracked.c": self.BAD})
            prod = root / "app/sample/prod/src"
            (prod / "new.c").write_text(self.BAD, encoding="utf-8")
            targets, excluded = CHECKER.collect_targets([str(prod)], CHECKER.TargetSelector(), allow_untracked=True)
            self.assertEqual([path.name for path in targets], ["tracked.c"])
            self.assertEqual(excluded, [])

    def test_untracked_symbolic_link_is_excluded(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = make_repository(Path(directory), {"app/sample/prod/src/real.c": self.BAD})
            link = root / "app/sample/prod/lib/link.c"
            link.parent.mkdir(parents=True)
            try:
                os.symlink(root / "app/sample/prod/src/real.c", link)
            except OSError as error:
                self.skipTest(f"[Privilege] シンボリック リンクを作成できません: {error}")
            targets, excluded = CHECKER.collect_targets([str(link)], CHECKER.TargetSelector(), allow_untracked=True)
            self.assertEqual(targets, [])
            self.assertEqual(excluded, [(link, "シンボリック リンクです")])

    def test_main_checks_explicit_untracked_file(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = make_repository(Path(directory), {"app/sample/prod/src/tracked.c": self.BAD})
            path = root / "app/sample/prod/src/new.c"
            path.write_text(self.BAD, encoding="utf-8")
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(CHECKER.main([str(path)]), 1)
            self.assertIn("new.c:1: error: [missing-prototype]", output.getvalue())
            self.assertIn("対象 1 ファイル、エラー 1 件、警告 0 件", output.getvalue())


if __name__ == "__main__":
    unittest.main()
