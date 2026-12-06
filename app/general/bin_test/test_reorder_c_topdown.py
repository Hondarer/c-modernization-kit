#!/usr/bin/env python3
"""reorder_c_topdown.py の単体テスト。"""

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


BIN_DIRECTORY = Path(__file__).resolve().parent.parent / "bin"


def load(name: str):
    spec = importlib.util.spec_from_file_location(name, BIN_DIRECTORY / f"{name}.py")
    assert spec is not None
    assert spec.loader is not None
    module = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = module
    spec.loader.exec_module(module)
    return module


CHECKER = load("check_c_topdown")
REORDER = load("reorder_c_topdown")


def source(text: str) -> str:
    return textwrap.dedent(text).lstrip("\n")


class ReorderTestCase(unittest.TestCase):
    def reorder(self, text: str) -> str:
        """並べ替え、結果がチェッカーと等価性の検証に合格し、再実行で変わらないことを確かめる。"""
        before = source(text)
        after = REORDER.reorder_text(before)
        self.assertEqual(REORDER.verify_texts(before, after), [])
        self.assertEqual([finding.format() for finding in CHECKER.check_text(after, "sample.c")], [])
        self.assertEqual(REORDER.reorder_text(after), after)
        return after


class ReorderTest(ReorderTestCase):
    def test_bottom_up_command(self) -> None:
        after = self.reorder(
            """
            #include <stdio.h>

            #define SAMPLE_LIMIT 3

            /* 使い方を表示する。 */
            static void print_usage(void)
            {
                puts("usage");
            }

            static int run(int count)
            {
                return count < SAMPLE_LIMIT ? 0 : 1;
            }

            int sample_value(void)
            {
                return 1;
            }

            int main(void)
            {
                print_usage();
                return run(sample_value());
            }
            """
        )
        self.assertEqual(after, source(
            """
            #include <stdio.h>

            #define SAMPLE_LIMIT 3

            static void print_usage(void);
            static int run(int count);

            int main(void)
            {
                print_usage();
                return run(sample_value());
            }

            int sample_value(void)
            {
                return 1;
            }

            /* 使い方を表示する。 */
            static void print_usage(void)
            {
                puts("usage");
            }

            static int run(int count)
            {
                return count < SAMPLE_LIMIT ? 0 : 1;
            }
            """
        ))

    def test_prototypes_precede_variables_that_use_helpers(self) -> None:
        after = self.reorder(
            """
            #include "sample.h"

            static int handle(int value)
            {
                return value;
            }

            static const sample_handler handlers[] = {handle};

            void sample_run(void)
            {
                handlers[0](0);
            }
            """
        )
        self.assertEqual(after, source(
            """
            #include "sample.h"

            static int handle(int value);

            static const sample_handler handlers[] = {handle};

            void sample_run(void)
            {
                handlers[0](0);
            }

            static int handle(int value)
            {
                return value;
            }
            """
        ))

    def test_existing_prototypes_are_kept_in_definition_order(self) -> None:
        after = self.reorder(
            """
            static void second(void);
            static void first(void) __attribute__((unused));

            static void first(void)
            {
            }

            static void second(void)
            {
            }

            void sample_run(void)
            {
                first();
                second();
            }
            """
        )
        self.assertEqual(after, source(
            """
            static void first(void) __attribute__((unused));
            static void second(void);

            void sample_run(void)
            {
                first();
                second();
            }

            static void first(void)
            {
            }

            static void second(void)
            {
            }
            """
        ))

    def test_multiline_header_and_static_inline(self) -> None:
        after = self.reorder(
            """
            static inline int
            add(int left, /* 左辺 */
                int right)
            {
                return left + right;
            }

            int sample_add(int value)
            {
                return add(value, 1);
            }
            """
        )
        self.assertIn("static inline int\nadd(int left,\n    int right);\n", after)
        self.assertEqual(after.count("/* 左辺 */"), 1)

    def test_whole_file_condition(self) -> None:
        after = self.reorder(
            """
            #include <cplat/base/platform.h>

            #if defined(PLATFORM_LINUX)

                #include <unistd.h>

            static int helper(void)
            {
                return 0;
            }

            int sample_value(void)
            {
                return helper();
            }

            #elif defined(PLATFORM_WINDOWS)
                #pragma warning(disable : 4206)
            #endif
            """
        )
        self.assertEqual(after, source(
            """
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
        ))

    def test_partial_condition_is_moved_as_a_unit(self) -> None:
        after = self.reorder(
            """
            #include "sample.h"

            #if defined(PLATFORM_WINDOWS)
            static int platform_value(void)
            {
                return 2;
            }
            #else
            static int platform_value(void)
            {
                return 1;
            }
            #endif /* PLATFORM_ */

            int sample_value(void)
            {
                return platform_value();
            }
            """
        )
        self.assertEqual(after, source(
            """
            #include "sample.h"

            #if defined(PLATFORM_WINDOWS)
            static int platform_value(void);
            #else
            static int platform_value(void);
            #endif /* PLATFORM_ */

            int sample_value(void)
            {
                return platform_value();
            }

            #if defined(PLATFORM_WINDOWS)
            static int platform_value(void)
            {
                return 2;
            }
            #else
            static int platform_value(void)
            {
                return 1;
            }
            #endif /* PLATFORM_ */
            """
        ))

    def test_mixed_condition_is_split(self) -> None:
        after = self.reorder(
            """
            static void install(void)
            {
            }

            #if defined(_WIN32)
            int sample_attach(void)
            {
                install();
                return 1;
            }
            #else
            static void on_load(void)
            {
                install();
            }
            #endif

            int sample_value(void)
            {
                return 0;
            }
            """
        )
        self.assertEqual(after, source(
            """
            static void install(void);
            #if defined(_WIN32)
            #else
            static void on_load(void);
            #endif

            #if defined(_WIN32)
            int sample_attach(void)
            {
                install();
                return 1;
            }
            #endif

            int sample_value(void)
            {
                return 0;
            }

            static void install(void)
            {
            }

            #if defined(_WIN32)
            #else
            static void on_load(void)
            {
                install();
            }
            #endif
            """
        ))

    def test_compliant_file_is_unchanged(self) -> None:
        text = source(
            """
            static int helper(void);

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return 0;
            }
            """
        )
        self.assertEqual(REORDER.reorder_text(text), text)

    def test_each_branch_of_whole_file_condition_is_reordered(self) -> None:
        after = self.reorder(
            """
            #include "sample.h"

            #if defined(PLATFORM_WINDOWS)

            static int helper(void)
            {
                return 2;
            }

            int sample_value(void)
            {
                return helper();
            }

            #elif defined(PLATFORM_LINUX)

                #include <unistd.h>

            static int helper(void)
            {
                return (int)getpid();
            }

            int sample_value(void)
            {
                return helper();
            }

            #endif
            """
        )
        self.assertEqual(after, source(
            """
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

                #include <unistd.h>

            static int helper(void);

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return (int)getpid();
            }

            #endif
            """
        ))

class UnsupportedTest(unittest.TestCase):
    def test_pragma_between_functions(self) -> None:
        text = source(
            """
            static void helper(void)
            {
            }

            #pragma warning(push)
            int sample_value(void)
            {
                return 0;
            }
            #pragma warning(pop)
            """
        )
        with self.assertRaisesRegex(REORDER.Unsupported, "#pragma"):
            REORDER.reorder_text(text)

    def test_variable_before_type_uses_helper(self) -> None:
        text = source(
            """
            static void helper(void)
            {
            }

            static void (*callback)(void) = helper;

            #define SAMPLE_LATE 1

            void sample_run(void)
            {
                callback();
            }
            """
        )
        with self.assertRaisesRegex(REORDER.Unsupported, "helper"):
            REORDER.reorder_text(text)

    def test_static_functions_mixed_in_partial_condition(self) -> None:
        text = source(
            """
            #define _POSIX_C_SOURCE 200809L
            #include <stddef.h>

            #if defined(PLATFORM_LINUX)
            #include <unistd.h>
            #define PLATFORM_TAG 1
            typedef struct platform_state
            {
                uid_t uid;
            } platform_state;
            static int s_platform_count = 0;

            static uid_t get_current_uid(const platform_state *state)
            {
                return state->uid;
            }
            #elif defined(PLATFORM_WINDOWS)
            #define PLATFORM_TAG 2
            typedef struct platform_state
            {
                unsigned long uid;
            } platform_state;
            static int s_platform_count = 0;

            static unsigned long get_current_uid(const platform_state *state)
            {
                return state->uid;
            }
            #endif

            int sample_public_api(void)
            {
                platform_state state;
            #if defined(PLATFORM_LINUX)
                state.uid = geteuid();
            #elif defined(PLATFORM_WINDOWS)
                state.uid = 0UL;
            #endif
                s_platform_count += PLATFORM_TAG;
                return (int)get_current_uid(&state);
            }
            """
        )
        with self.assertRaises(REORDER.Unsupported) as raised:
            REORDER.reorder_text(text)
        self.assertIn("4 行目の条件付きコンパイルの分岐に、関数定義と関数定義以外の要素が混在しています", str(raised.exception))
        self.assertIn("5 行目の #include", str(raised.exception))

    def test_static_and_public_functions_mixed_in_partial_condition(self) -> None:
        text = source(
            """
            #include <stddef.h>

            #if defined(PLATFORM_LINUX)
            #define SAMPLE_BASE 10
            typedef struct local_info
            {
                int value;
            } local_info;

            static int helper_fn(const local_info *info)
            {
                return info->value + SAMPLE_BASE;
            }

            int platform_entry(void)
            {
                local_info info = {1};
                return helper_fn(&info);
            }
            #endif

            int main(void)
            {
            #if defined(PLATFORM_LINUX)
                return platform_entry() + SAMPLE_BASE;
            #else
                return 0;
            #endif
            }
            """
        )
        with self.assertRaises(REORDER.Unsupported) as raised:
            REORDER.reorder_text(text)
        self.assertIn("3 行目の条件付きコンパイルの分岐に", str(raised.exception))
        self.assertIn("4 行目の #define", str(raised.exception))

    def test_public_function_mixed_in_partial_condition(self) -> None:
        text = source(
            """
            static void helper(void)
            {
            }

            #if defined(PLATFORM_LINUX)
            #define SAMPLE_LIMIT 4
            int sample_limit(void)
            {
                return SAMPLE_LIMIT;
            }
            #endif

            int sample_value(void)
            {
                helper();
                return 0;
            }
            """
        )
        with self.assertRaises(REORDER.Unsupported) as raised:
            REORDER.reorder_text(text)
        self.assertIn("5 行目の条件付きコンパイルの分岐に", str(raised.exception))
        self.assertIn("6 行目の #define", str(raised.exception))

    def test_each_kind_of_other_element_in_partial_condition(self) -> None:
        template = source(
            """
            static void helper(void)
            {
            }

            #if defined(PLATFORM_LINUX)
            {element}
            static void platform_helper(void)
            {
            }
            #endif

            void sample_run(void)
            {
                helper();
            }
            """
        )
        cases = (
            ("#pragma pack(push, 1)", "6 行目の #pragma"),
            ("#undef SAMPLE_LIMIT", "6 行目の #undef"),
            ("#ifndef SAMPLE_LIMIT\n#define SAMPLE_LIMIT 4\n#endif", "7 行目の #define"),
            ("static void platform_helper(void);", "6 行目のプロトタイプ宣言"),
        )
        for element, expected in cases:
            with self.subTest(element=element):
                with self.assertRaises(REORDER.Unsupported) as raised:
                    REORDER.reorder_text(template.replace("{element}", element))
                self.assertIn("5 行目の条件付きコンパイルの分岐に", str(raised.exception))
                self.assertIn(expected, str(raised.exception))

class VerifyTest(unittest.TestCase):
    BEFORE = source(
        """
        #include "sample.h"

        /* 補助。 */
        static int helper(int value)
        {
            return value + 1;
        }

        #if defined(PLATFORM_LINUX)
        int sample_value(void)
        {
            return helper(1);
        }
        #endif
        """
    )

    def test_reordered_text_is_equivalent(self) -> None:
        self.assertEqual(REORDER.verify_texts(self.BEFORE, REORDER.reorder_text(self.BEFORE)), [])

    def test_changed_token_is_detected(self) -> None:
        after = REORDER.reorder_text(self.BEFORE).replace("value + 1", "value + 2")
        problems = REORDER.verify_texts(self.BEFORE, after)
        self.assertEqual(len(problems), 2)
        self.assertIn("改修前の 4 行目の要素が、同じ条件の下で改修後にありません", problems[0])

    def test_changed_comment_is_detected(self) -> None:
        after = REORDER.reorder_text(self.BEFORE).replace("/* 補助。 */", "/* 補助関数。 */")
        self.assertEqual(REORDER.verify_texts(self.BEFORE, after), [
            "改修後にないコメント: /* 補助。 */",
            "改修前にないコメント: /* 補助関数。 */",
        ])

    def test_element_moved_across_condition_is_detected(self) -> None:
        after = self.BEFORE.replace("#endif\n", "").replace("#if defined(PLATFORM_LINUX)\n", "")
        problems = REORDER.verify_texts(self.BEFORE, after)
        self.assertEqual(len(problems), 2)
        self.assertIn("同じ条件の下で", problems[0])

    def test_prototype_must_match_definition(self) -> None:
        after = self.BEFORE.replace("/* 補助。 */", "static int helper(long value);\n\n/* 補助。 */")
        problems = REORDER.verify_texts(self.BEFORE, after)
        self.assertEqual(len(problems), 1)
        self.assertIn("前方プロトタイプ宣言が、同じ条件の定義の宣言部と一致しません", problems[0])

    def test_prototype_outside_branch_is_accepted(self) -> None:
        before = source(
            """
            #if defined(PLATFORM_LINUX)
            static int helper(void)
            {
                return 1;
            }
            #else
            static int helper(void)
            {
                return 2;
            }
            #endif
            """
        )
        after = "static int helper(void);\n\n" + before
        self.assertEqual(REORDER.verify_texts(before, after), [])


class MixedPartialGroupsTest(unittest.TestCase):
    def test_compliant_file_with_mixed_condition_is_reported(self) -> None:
        text = source(
            """
            static void first(void);
            static void second(void);

            void sample_run(void)
            {
                first();
            }

            #if defined(PLATFORM_LINUX)
            static void first(void)
            {
            }

                #ifndef SAMPLE_LIMIT
                    #define SAMPLE_LIMIT 4
                #endif

            static void second(void)
            {
            }
            #endif
            """
        )
        self.assertEqual(REORDER.reorder_text(text), text)
        messages = REORDER.mixed_partial_groups(text)
        self.assertEqual(len(messages), 1)
        self.assertIn("9 行目の条件付きコンパイルの分岐に", messages[0])
        self.assertIn("15 行目の #define", messages[0])

    def test_pure_partial_condition_is_not_reported(self) -> None:
        text = source(
            """
            #include "sample.h"

            #if defined(PLATFORM_WINDOWS)
            static int platform_value(void)
            {
                return 2;
            }
            #else
            static int platform_value(void)
            {
                return 1;
            }
            #endif /* PLATFORM_ */

            int sample_value(void)
            {
                return platform_value();
            }
            """
        )
        self.assertEqual(REORDER.mixed_partial_groups(text), [])


class VerifyOrderTest(unittest.TestCase):
    V0 = source(
        """
        #include "sample.h"

        #define SAMPLE_BASE 10

        typedef struct sample_info
        {
            int value;
        } sample_info;

        static int helper(const sample_info *info);

        static int s_count = 0;

        int sample_value(const sample_info *info)
        {
            return helper(info) + s_count;
        }

        static int helper(const sample_info *info)
        {
            return info->value + SAMPLE_BASE;
        }
        """
    )
    VARIABLE = "static int s_count = 0;\n\n"
    TYPE = "typedef struct sample_info\n{\n    int value;\n} sample_info;\n\n"
    MACRO = "#define SAMPLE_BASE 10\n\n"

    def assert_single_problem(self, before: str, after: str, expected: str) -> None:
        problems = REORDER.verify_texts(before, after)
        self.assertEqual(len(problems), 1, problems)
        self.assertIn(expected, problems[0])

    def test_unchanged_text_is_accepted(self) -> None:
        self.assertEqual(REORDER.verify_texts(self.V0, self.V0), [])

    def test_element_moved_behind_function_is_detected(self) -> None:
        after = self.V0.replace(self.VARIABLE, "").replace(
            "static int helper(const sample_info *info)\n{",
            self.VARIABLE + "static int helper(const sample_info *info)\n{",
        )
        self.assert_single_problem(self.V0, after, "改修前の 12 行目の要素が、改修後に関数定義より後ろへ移っています")

    def test_element_moved_behind_prototype_is_detected(self) -> None:
        after = self.V0.replace(self.TYPE, "").replace(self.VARIABLE, self.TYPE + self.VARIABLE)
        self.assert_single_problem(
            self.V0, after,
            "改修前の 5 行目の要素が、改修後に static 関数の前方プロトタイプ宣言 (改修後の 5 行目) より後ろへ移っています",
        )

    def test_changed_relative_order_is_detected(self) -> None:
        after = self.V0.replace(self.MACRO + self.TYPE, self.TYPE + self.MACRO)
        self.assert_single_problem(self.V0, after, "改修前の 3 行目の要素の順序が、同じ条件の要素の間で改修後に入れ替わっています")

    def test_changed_variable_order_is_detected(self) -> None:
        before = source(
            """
            static int s_first = 0;
            static int s_second = 0;

            int sample_value(void)
            {
                return s_first + s_second;
            }
            """
        )
        after = before.replace(
            "static int s_first = 0;\nstatic int s_second = 0;\n", "static int s_second = 0;\nstatic int s_first = 0;\n"
        )
        self.assert_single_problem(before, after, "改修前の 1 行目の変数の順序が、同じ条件の変数の間で改修後に入れ替わっています")

    def test_variable_moved_ahead_of_preceding_element_is_detected(self) -> None:
        after = self.V0.replace(self.VARIABLE, "").replace(self.TYPE, self.VARIABLE + self.TYPE)
        self.assert_single_problem(
            self.V0, after, "改修前の 12 行目の変数が、改修後に、同じ条件で前にあった要素 (改修前の 5 行目) より前へ移っています"
        )

    def test_variable_moved_behind_following_macro_is_accepted(self) -> None:
        before = source(
            """
            #include "sample.h"

            typedef int (*sample_fn)(int value);

            static int sample_default(int value)
            {
                return value;
            }

            static sample_fn s_fn = sample_default;

            #define SAMPLE_LIMIT 100

            int sample_value(int value)
            {
                return s_fn(value) + SAMPLE_LIMIT;
            }
            """
        )
        after = source(
            """
            #include "sample.h"

            typedef int (*sample_fn)(int value);

            #define SAMPLE_LIMIT 100

            static int sample_default(int value);

            static sample_fn s_fn = sample_default;

            int sample_value(int value)
            {
                return s_fn(value) + SAMPLE_LIMIT;
            }

            static int sample_default(int value)
            {
                return value;
            }
            """
        )
        self.assertEqual(REORDER.verify_texts(before, after), [])

    def test_variable_moved_behind_following_elements_is_accepted(self) -> None:
        before = source(
            """
            #include "sample.h"

            #define SAMPLE_FLAG_A "--a"

            static char s_path[SAMPLE_PATH_MAX] = {0};

            #define SAMPLE_FLAG_B "--b"
            #define SAMPLE_FLAG_C "--c"

            static_assert(sizeof(SAMPLE_FLAG_B) == sizeof(SAMPLE_FLAG_C), "same length");

            static int helper(void)
            {
                return s_path[0];
            }

            int sample_value(void)
            {
                return helper();
            }
            """
        )
        after = source(
            """
            #include "sample.h"

            #define SAMPLE_FLAG_A "--a"

            #define SAMPLE_FLAG_B "--b"
            #define SAMPLE_FLAG_C "--c"

            static_assert(sizeof(SAMPLE_FLAG_B) == sizeof(SAMPLE_FLAG_C), "same length");

            static int helper(void);

            static char s_path[SAMPLE_PATH_MAX] = {0};

            int sample_value(void)
            {
                return helper();
            }

            static int helper(void)
            {
                return s_path[0];
            }
            """
        )
        self.assertEqual(REORDER.verify_texts(before, after), [])

    def test_element_moved_behind_function_in_branch_is_detected(self) -> None:
        before = source(
            """
            #if defined(PLATFORM_WINDOWS)

            int sample_value(void)
            {
                return 2;
            }

            #else

            #include <unistd.h>

            int sample_value(void)
            {
                return (int)getpid();
            }

            #endif
            """
        )
        after = before.replace("#include <unistd.h>\n\n", "").replace("#endif\n", "#include <unistd.h>\n\n#endif\n")
        self.assert_single_problem(before, after, "改修前の 10 行目の要素が、改修後に関数定義より後ろへ移っています")

class MainTest(unittest.TestCase):
    BOTTOM_UP = source(
        """
        /* 日本語のコメント。 */
        static void helper(void)
        {
        }

        void sample_run(void)
        {
            helper();
        }
        """
    )

    def make_repository(self, root: Path) -> Path:
        path = root / "app/sample/prod/src/sample.c"
        path.parent.mkdir(parents=True)
        path.write_text(self.BOTTOM_UP, encoding="utf-8")
        subprocess.run(["git", "-C", str(root), "init", "-q"], check=True, capture_output=True)
        subprocess.run(["git", "-C", str(root), "add", "-f", "app"], check=True, capture_output=True)
        return path

    def test_diff_in_place_and_verify(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = self.make_repository(Path(directory))
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(REORDER.main([str(path.parent)]), 0)
            self.assertIn("+static void helper(void);", output.getvalue())
            self.assertIn("対象 1 ファイル、変更 1 ファイル、並べ替えられない 0 ファイル", output.getvalue())
            self.assertEqual(path.read_text(encoding="utf-8"), self.BOTTOM_UP)

            before = Path(directory) / "before.c"
            before.write_text(self.BOTTOM_UP, encoding="utf-8")
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(REORDER.main(["--in-place", str(path)]), 0)
                self.assertEqual(REORDER.main(["--verify", str(before), str(path)]), 0)
                self.assertEqual(CHECKER.main([str(path)]), 0)
            self.assertIn("sample.c: 並べ替えました", output.getvalue())
            self.assertIn("等価性の検証に合格しました", output.getvalue())
            self.assertIn("/* 日本語のコメント。 */", path.read_text(encoding="utf-8"))

            changed = path.read_text(encoding="utf-8").replace("helper();", "helper(); helper();")
            path.write_text(changed, encoding="utf-8")
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(REORDER.main(["--verify", str(before), str(path)]), 1)
            self.assertIn("等価性の検証に失敗しました", output.getvalue())

    def test_unsupported_file_is_not_changed(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = self.make_repository(Path(directory))
            text = self.BOTTOM_UP + "#pragma once_more\n\nvoid sample_last(void)\n{\n}\n"
            path.write_text(text, encoding="utf-8")
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(REORDER.main(["--in-place", str(path)]), 1)
            self.assertIn("自動で並べ替えられません", output.getvalue())
            self.assertEqual(path.read_text(encoding="utf-8"), text)

    def test_mixed_partial_condition_is_not_changed(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = self.make_repository(Path(directory))
            text = source(
                """
                #define _POSIX_C_SOURCE 200809L
                #include <stddef.h>

                #if defined(PLATFORM_LINUX)
                #include <unistd.h>
                #define PLATFORM_TAG 1
                typedef struct platform_state
                {
                    uid_t uid;
                } platform_state;
                static int s_platform_count = 0;

                static uid_t get_current_uid(const platform_state *state)
                {
                    return state->uid;
                }
                #elif defined(PLATFORM_WINDOWS)
                #define PLATFORM_TAG 2
                typedef struct platform_state
                {
                    unsigned long uid;
                } platform_state;
                static int s_platform_count = 0;

                static unsigned long get_current_uid(const platform_state *state)
                {
                    return state->uid;
                }
                #endif

                int sample_public_api(void)
                {
                    platform_state state;
                #if defined(PLATFORM_LINUX)
                    state.uid = geteuid();
                #elif defined(PLATFORM_WINDOWS)
                    state.uid = 0UL;
                #endif
                    s_platform_count += PLATFORM_TAG;
                    return (int)get_current_uid(&state);
                }
                """
            )
            path.write_text(text, encoding="utf-8")
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(REORDER.main(["--in-place", str(path)]), 1)
            self.assertIn("自動で並べ替えられません", output.getvalue())
            self.assertIn("混在しています", output.getvalue())
            self.assertEqual(path.read_text(encoding="utf-8"), text)


class MacroInvocationTest(ReorderTestCase):
    GETTER = "#define SAMPLE_GETTER(name) int name(void) { return 1; }\n\n"

    def test_macro_invocation_between_functions_is_unsupported(self) -> None:
        text = source(
            """
            #define SAMPLE_GETTER(name) int name(void) { return 1; }

            static void helper(void)
            {
            }

            SAMPLE_GETTER(sample_get)

            void sample_run(void)
            {
                helper();
            }
            """
        )
        with self.assertRaises(REORDER.Unsupported) as context:
            REORDER.reorder_text(text)
        self.assertIn("7 行目のマクロ呼び出しが関数定義の間にあります", str(context.exception))

    def test_macro_invocation_before_first_function_is_kept(self) -> None:
        after = self.reorder(
            """
            #define SAMPLE_GETTER(name) int name(void) { return 1; }

            SAMPLE_GETTER(sample_get)

            static void helper(void)
            {
            }

            void sample_run(void)
            {
                helper();
            }
            """
        )
        self.assertLess(after.index("SAMPLE_GETTER(sample_get)"), after.index("static void helper(void)\n{"))

    def test_compliant_file_with_macro_invocation_is_unchanged(self) -> None:
        text = source(
            """
            #define SAMPLE_GETTER(name) int name(void) { return 1; }

            static void helper(void);

            void sample_run(void)
            {
                helper();
            }

            SAMPLE_GETTER(sample_get)

            static void helper(void)
            {
            }
            """
        )
        self.assertEqual(REORDER.reorder_text(text), text)

    def test_main_stops_without_changing_file(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "app/sample/prod/src/sample.c"
            path.parent.mkdir(parents=True)
            text = source(
                """
                #define SAMPLE_GETTER(name) int name(void) { return 1; }

                static void helper(void)
                {
                }

                SAMPLE_GETTER(sample_get)

                void sample_run(void)
                {
                    helper();
                }
                """
            )
            path.write_text(text, encoding="utf-8")
            subprocess.run(["git", "-C", directory, "init", "-q"], check=True, capture_output=True)
            subprocess.run(["git", "-C", directory, "add", "-f", "app"], check=True, capture_output=True)
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(REORDER.main(["--in-place", str(path)]), 1)
            self.assertIn("sample.c: 自動で並べ替えられません: 7 行目のマクロ呼び出しが関数定義の間にあります", output.getvalue())
            self.assertEqual(path.read_text(encoding="utf-8"), text)


class VerifyMacroInvocationTest(unittest.TestCase):
    BEFORE = source(
        """
        #define SAMPLE_GETTER(name) int name(void) { return 1; }

        int sample_run(void)
        {
            return 0;
        }

        SAMPLE_GETTER(sample_get)

        static int helper(void)
        {
            return 1;
        }
        """
    )
    MACRO = "SAMPLE_GETTER(sample_get)\n\n"

    def test_macro_moved_before_function_is_detected(self) -> None:
        after = self.BEFORE.replace(self.MACRO, "").replace("int sample_run(void)", self.MACRO + "int sample_run(void)")
        problems = REORDER.verify_texts(self.BEFORE, after)
        self.assertEqual(len(problems), 1, problems)
        self.assertIn("改修前の 8 行目のマクロ呼び出しが、改修後に関数定義との前後関係を変えています", problems[0])
        self.assertIn("SAMPLE_GETTER ( sample_get )", problems[0])

    def test_macro_moved_behind_another_function_is_detected(self) -> None:
        after = self.BEFORE.replace(self.MACRO, "") + "\n" + self.MACRO.rstrip("\n") + "\n"
        problems = REORDER.verify_texts(self.BEFORE, after)
        self.assertEqual(len(problems), 1, problems)
        self.assertIn("改修前の 8 行目のマクロ呼び出しが、改修後に関数定義との前後関係を変えています", problems[0])

    def test_adding_prototype_is_accepted(self) -> None:
        after = self.BEFORE.replace("int sample_run(void)", "static int helper(void);\n\nint sample_run(void)", 1)
        self.assertEqual(REORDER.verify_texts(self.BEFORE, after), [])


class MixedMessageTest(unittest.TestCase):
    def test_space_only_before_directive_label(self) -> None:
        text = source(
            """
            #if defined(PLATFORM_LINUX)
            #include <unistd.h>
            static int s_count = 0;
            static void helper(void);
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
        messages = REORDER.mixed_partial_groups(text)
        self.assertEqual(len(messages), 1)
        self.assertIn("(2 行目の #include、3 行目の変数、4 行目のプロトタイプ宣言)", messages[0])

    def test_compliant_file_with_only_mixed_condition_is_unchanged(self) -> None:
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
        self.assertEqual(REORDER.reorder_text(text), text)
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "app/sample/prod/src/sample.c"
            path.parent.mkdir(parents=True)
            path.write_text(text, encoding="utf-8")
            subprocess.run(["git", "-C", directory, "init", "-q"], check=True, capture_output=True)
            subprocess.run(["git", "-C", directory, "add", "-f", "app"], check=True, capture_output=True)
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(REORDER.main(["--in-place", str(path)]), 0)
            self.assertEqual(path.read_text(encoding="utf-8"), text)


class UntrackedFileTest(unittest.TestCase):
    def test_main_does_not_process_explicit_untracked_file(self) -> None:
        bottom_up = source(
            """
            static void helper(void)
            {
            }

            void sample_run(void)
            {
                helper();
            }
            """
        )
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "app/sample/prod/src/new.c"
            path.parent.mkdir(parents=True)
            path.write_text(bottom_up, encoding="utf-8")
            subprocess.run(["git", "-C", directory, "init", "-q"], check=True, capture_output=True)
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(REORDER.main(["--in-place", str(path)]), 0)
            self.assertIn("対象外のため処理しません (Git で追跡されていません)", output.getvalue())
            self.assertEqual(path.read_text(encoding="utf-8"), bottom_up)


if __name__ == "__main__":
    unittest.main()
