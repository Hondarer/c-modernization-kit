#!/usr/bin/env python3
"""check_c_string_size.py の単体テスト。"""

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


SCRIPT_PATH = Path(__file__).resolve().parent.parent / "bin/check_c_string_size.py"
SPEC = importlib.util.spec_from_file_location("check_c_string_size", SCRIPT_PATH)
assert SPEC is not None
assert SPEC.loader is not None
CHECKER = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = CHECKER
SPEC.loader.exec_module(CHECKER)


def source(text: str) -> str:
    return textwrap.dedent(text).lstrip("\n")


def kinds(text: str, is_mock: bool = False) -> list[tuple[int, str]]:
    """検出結果を、1 始まりの行番号と種別の組で返す。"""
    return [(finding.line, finding.kind) for finding in CHECKER.check_text(source(text), "sample.c", is_mock)]


def run_main(argv: list[str]) -> tuple[int, str]:
    output = io.StringIO()
    with contextlib.redirect_stdout(output), contextlib.redirect_stderr(io.StringIO()):
        code = CHECKER.main(argv)
    return code, output.getvalue()


class ArrayNameTest(unittest.TestCase):
    def test_char_array_with_non_size_name(self) -> None:
        self.assertEqual(kinds("char path[SAMPLE_PATH_MAX];\n"), [(1, "array-size-name")])

    def test_char_array_with_size_name_is_valid(self) -> None:
        self.assertEqual(kinds("char path[SAMPLE_PATH_SIZE];\n"), [])

    def test_wchar_array_with_non_count_name(self) -> None:
        text = """
            wchar_t name[SAMPLE_NAME_SIZE];
            WCHAR other[SAMPLE_NAME_MAX];
            """
        self.assertEqual(kinds(text), [(1, "wchar-count-name"), (2, "wchar-count-name")])

    def test_wchar_array_with_count_name_is_valid(self) -> None:
        text = """
            wchar_t name[SAMPLE_NAME_WCHAR_COUNT];
            WCHAR other[SAMPLE_OTHER_WCHAR_COUNT];
            """
        self.assertEqual(kinds(text), [])

    def test_char_array_with_wchar_count_name_is_reported(self) -> None:
        self.assertEqual(kinds("char name[SAMPLE_NAME_WCHAR_COUNT];\n"), [(1, "array-size-name")])

    def test_k_constant_uses_camel_case_suffix(self) -> None:
        text = """
            char a[kLineSize];
            char b[kLineCapacity];
            wchar_t c[kTempNameWcharCount];
            wchar_t d[kTempNameWcharLen];
            """
        self.assertEqual(kinds(text), [(2, "array-size-name"), (4, "wchar-count-name")])

    def test_two_dimensional_array_checks_last_dimension_only(self) -> None:
        text = """
            char rows[kLineCapacity][kLineSize];
            char bad[SAMPLE_ROWS_SIZE][SAMPLE_LINE_MAX];
            """
        self.assertEqual(kinds(text), [(2, "array-size-name")])

    def test_byte_arrays_are_not_checked(self) -> None:
        text = """
            unsigned char a[SAMPLE_BAD_MAX];
            signed char b[SAMPLE_BAD_MAX];
            uint8_t c[SAMPLE_BAD_MAX];
            """
        self.assertEqual(kinds(text), [])

    def test_declaration_without_element_count_is_not_checked(self) -> None:
        text = """
            int main(int argc, char *argv[])
            {
                char text[] = "abc";
                return 0;
            }
            """
        self.assertEqual(kinds(text), [])

    def test_pointer_arrays_and_casts_are_not_checked(self) -> None:
        text = """
            char *names[SAMPLE_NAME_MAX];
            const char *labels[SAMPLE_LABEL_MAX];
            x = (char)values[SAMPLE_INDEX_MAX];
            """
        self.assertEqual(kinds(text), [])

    def test_multiline_declaration_reports_the_dimension_line(self) -> None:
        text = """
            char path[
                SAMPLE_PATH_MAX];
            """
        self.assertEqual(kinds(text), [(1, "array-size-name")])


class ArrayExpressionTest(unittest.TestCase):
    def test_expression_is_reported(self) -> None:
        text = """
            char a[SAMPLE_NAME_MAX_LEN + 1U];
            char b[SAMPLE_A_SIZE * 2U];
            WCHAR c[MAX_COMPUTERNAME_LENGTH + 1U];
            wchar_t d[MAX_PATH + 1];
            """
        self.assertEqual(kinds(text), [(1, "array-size-expression"), (2, "array-size-expression"), (3, "array-size-expression"), (4, "array-size-expression")])

    def test_literal_and_sizeof_are_valid(self) -> None:
        text = """
            char a[16];
            char b[0x40U];
            char c[sizeof(struct sample_header)];
            char d[sizeof(other) + 0];
            """
        self.assertEqual(kinds(text), [(4, "array-size-expression")])

    def test_parenthesized_identifier_is_an_identifier(self) -> None:
        self.assertEqual(kinds("char a[(SAMPLE_NAME_SIZE)];\n"), [])


class SizeMinusOneTest(unittest.TestCase):
    def test_size_minus_one_outside_definition(self) -> None:
        text = """
            if (len > SAMPLE_NAME_SIZE - 1U)
            {
            }
            if (count >= SAMPLE_NAME_WCHAR_COUNT - 1)
            {
            }
            """
        self.assertEqual(kinds(text), [(1, "size-minus-one"), (4, "size-minus-one")])

    def test_length_plus_one_outside_definition(self) -> None:
        text = """
            n = SAMPLE_NAME_MAX_LEN + 1U;
            m = 1U + SAMPLE_PREFIX_LEN;
            """
        self.assertEqual(kinds(text), [(1, "size-minus-one"), (2, "size-minus-one")])

    def test_definition_is_exempt(self) -> None:
        text = """
            #define SAMPLE_NAME_MAX_LEN (SAMPLE_NAME_SIZE - 1U)
            #define SAMPLE_LABEL_SIZE   \\
                (SAMPLE_LABEL_MAX_LEN + 1U)
            static const size_t kLabelSize = kLabelMaxLen + 1U;
            enum { SAMPLE_BUFFER_SIZE_VALUE = SAMPLE_NAME_SIZE - 1U };
            """
        self.assertEqual(kinds(text), [])

    def test_other_names_and_other_numbers_are_not_reported(self) -> None:
        text = """
            a = SAMPLE_NAME_SIZE - 2U;
            b = SAMPLE_NAME_SIZE - 10;
            c = SAMPLE_COUNT - 1U;
            d = SAMPLE_NAME_LEN + 2U;
            """
        self.assertEqual(kinds(text), [])


class ConstantSuffixTest(unittest.TestCase):
    def test_define_with_forbidden_suffix(self) -> None:
        text = """
            #define SAMPLE_BUF_SIZE 64U
            #define SAMPLE_BUFFER_SIZE 64U
            #define SAMPLE_BLOCK_BYTES 64U
            #define SAMPLE_NAME_LENGTH 64U
            #define SAMPLE_NAME_STRLEN 64U
            #define SAMPLE_LINE_BUF_LEN 64U
            #define SAMPLE_NAME_WCHAR_CAP 64U
            #define SAMPLE_NAME_UTF8_CAP 64U
            """
        self.assertEqual([kind for _, kind in kinds(text)], ["constant-suffix"] * 8)

    def test_const_constexpr_and_enum(self) -> None:
        text = """
            static const size_t kBlockBytes = 64U;
            constexpr size_t kNameLength = 8U;
            enum
            {
                SAMPLE_READ_BUFFER_SIZE = 1,
                SAMPLE_NAME_SIZE = 2,
            };
            """
        self.assertEqual(kinds(text), [(1, "constant-suffix"), (2, "constant-suffix"), (5, "constant-suffix")])

    def test_valid_names_and_middle_bytes_are_not_reported(self) -> None:
        text = """
            #define SAMPLE_NAME_SIZE 64U
            #define SAMPLE_HEXDUMP_BYTES_PER_LINE 16U
            static const size_t kHexdumpBytesPerLine = 16U;
            #define SAMPLE_PREFIX_LEN 4U
            """
        self.assertEqual(kinds(text), [])

    def test_local_variable_is_not_a_constant(self) -> None:
        self.assertEqual(kinds("const size_t block_bytes = 64U;\n"), [])

    def test_declaration_in_array_dimension_is_reported_once(self) -> None:
        self.assertEqual(kinds("char a[SAMPLE_NAME_MAX_LEN + 1U];\n"), [(1, "array-size-expression")])


class ParamSuffixTest(unittest.TestCase):
    def test_parameters_and_members(self) -> None:
        text = """
            int f(const char *key, size_t key_length, size_t *length_out);
            struct sample
            {
                size_t length;
                size_t payload_bytes;
            };
            """
        self.assertEqual(kinds(text), [(1, "param-suffix"), (1, "param-suffix"), (4, "param-suffix"), (5, "param-suffix")])

    def test_out_suffix_is_included(self) -> None:
        self.assertEqual(kinds("void f(size_t *key_bytes_out);\n"), [(1, "param-suffix")])

    def test_uses_are_not_reported(self) -> None:
        text = """
            void g(void)
            {
                memcpy(dst, src, length);
                x = a.length;
                y = p->payload_bytes;
                z = n * length;
                return length;
            }
            """
        self.assertEqual(kinds(text), [])

    def test_valid_names_are_not_reported(self) -> None:
        self.assertEqual(kinds("int f(size_t key_len, size_t key_size, size_t count);\n"), [])

    def test_mock_directory_is_exempt_but_other_kinds_are_not(self) -> None:
        text = """
            void *mock_mmap(void *addr, size_t length);
            char path[SAMPLE_PATH_MAX];
            """
        self.assertEqual(kinds(text, is_mock=True), [(2, "array-size-name")])
        self.assertEqual(kinds(text), [(1, "param-suffix"), (2, "array-size-name")])

    def test_function_names(self) -> None:
        text = """
            #define sample_macro_length(x) (x)
            static size_t sample_key_length(const char *key);
            std::string sample_text_length(int value)
            {
                size_t key_len = sample_key_length(key);
                (void)sample_key_length(key);
                sample_key_length(key);
                return ns::sample_key_length(key) + text.length() + sample_macro_length(1);
            }
            size_t sample::length() const
            {
                return 0U;
            }
            size_t sample_bytes(void);
            size_t sample_len(void);
            """
        self.assertEqual(kinds(text), [(2, "function-name"), (3, "function-name"), (10, "function-name")])

    def test_local_names(self) -> None:
        text = """
            int f(const char *key, std::size_t key_len)
            {
                size_t length;
                const size_t key_length = strlen(key);
                std::vector<int>::size_type item_length{0U};
                int index = 0, name_length = 1;
                const uint8_t *payload_bytes = NULL;

                for (size_t part_length = 0U; part_length < 3U; part_length++)
                {
                    length = part_length;
                }
                for (const auto &row_length : rows)
                {
                    g(key, length = 2U, row_length);
                }
                if (key_length == 0U)
                {
                    const char *text = R"({"a": "; size_t raw_length = 1; })";
                }

                return length == 0U;
            }
            """
        self.assertEqual(
            kinds(text),
            [(3, "local-name"), (4, "local-name"), (5, "local-name"), (6, "local-name"), (9, "local-name"), (13, "local-name")],
        )

    def test_parameters_and_members_inside_functions_are_not_local_names(self) -> None:
        text = """
            void f(void)
            {
                struct local
                {
                    size_t length;
                };
                auto g = [](size_t length) { return length; };
            }
            """
        self.assertEqual(kinds(text), [(5, "param-suffix"), (7, "param-suffix")])

    def test_new_kinds_accept_exception_notes(self) -> None:
        text = """
            /* 文字列の大きさの例外: function-name - 外部の仕様で決まる名前である。 */
            size_t sample_length(void);
            void f(void)
            {
                /* 文字列の大きさの例外: local-name - 物理的な長さ [m] である。 */
                double length = 1.0;
            }
            """
        self.assertEqual(kinds(text), [])

    def test_mock_is_exempt_from_new_kinds(self) -> None:
        text = """
            size_t mock_sample_length(void)
            {
                size_t length = 0U;
                return length;
            }
            """
        self.assertEqual(kinds(text, is_mock=True), [])
        self.assertEqual(kinds(text), [(1, "function-name"), (3, "local-name")])

    def test_is_mock_path(self) -> None:
        self.assertTrue(CHECKER.is_mock_path(Path("/w/framework/testfw/libsrc/mock_libc/a.c")))
        self.assertTrue(CHECKER.is_mock_path(Path("/w/framework/testfw/include/mock_stdio.h")))
        self.assertFalse(CHECKER.is_mock_path(Path("/w/framework/testfw/libsrc/test_com/a.c")))
        self.assertFalse(CHECKER.is_mock_path(Path("/w/app/cplat/test/include/mock_cplat.h")))


class CountofIdiomTest(unittest.TestCase):
    def test_idioms(self) -> None:
        text = """
            n = sizeof(names) / sizeof(names[0]);
            m = sizeof(names) / sizeof(*names);
            k = sizeof(L"abc") / sizeof(wchar_t);
            j = sizeof(table)/sizeof( table [ 0 ] );
            """
        self.assertEqual([kind for _, kind in kinds(text)], ["countof-idiom"] * 4)

    def test_other_divisions_are_not_reported(self) -> None:
        text = """
            n = (len + sizeof(int) - 1U) / sizeof(int);
            m = sizeof(a) / sizeof(b[0]);
            k = CPLAT_COUNTOF(names);
            """
        self.assertEqual(kinds(text), [])

    def test_test_code_is_checked(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "app/sample/test/sampleTest.cc"
            path.parent.mkdir(parents=True)
            path.write_text("auto n = sizeof(a) / sizeof(a[0]);\n", encoding="utf-8")
            code, output = run_main([str(path)])
            self.assertEqual(code, 1)
            self.assertIn("sampleTest.cc:1: countof-idiom:", output)


class CapacityConstantTest(unittest.TestCase):
    def test_constant_capacity(self) -> None:
        text = """
            (void)cplat_strcpy(name, SAMPLE_NAME_SIZE, source);
            (void)cplat_strcat(name, (size_t)SAMPLE_NAME_SIZE, source);
            (void)cplat_snprintf(buf, SAMPLE_BUF, "%d", 1);
            (void)cplat_vsnprintf(buf, SAMPLE_BUF, "%d", args);
            """
        self.assertEqual([kind for _, kind in kinds(text)], ["capacity-constant"] * 4)

    def test_valid_capacity_is_not_reported(self) -> None:
        text = """
            (void)cplat_strcpy(name, sizeof(name), source);
            (void)cplat_strcpy(name, name_size, source);
            (void)cplat_strcpy(name, kNameSize, source);
            (void)cplat_snprintf(buf, sizeof(buf), "%d", SAMPLE_VALUE);
            (void)mock_cplat_strcpy(name, SAMPLE_NAME_SIZE, source);
            """
        self.assertEqual(kinds(text), [])

    def test_multiline_call(self) -> None:
        text = """
            (void)cplat_snprintf(buf,
                                 SAMPLE_BUF_CAPACITY,
                                 "%d", 1);
            """
        self.assertEqual(kinds(text), [(1, "capacity-constant")])


class CommentAndStringTest(unittest.TestCase):
    def test_comments_are_ignored(self) -> None:
        text = """
            /* char path[SAMPLE_PATH_MAX]; */
            // char path[SAMPLE_PATH_MAX];
            /**
             * @code
             * cplat_strcpy(name, SAMPLE_NAME_SIZE, source);
             * @endcode
             */
            int x; // sizeof(a) / sizeof(a[0])
            """
        self.assertEqual(kinds(text), [])

    def test_string_literals_are_ignored(self) -> None:
        text = r"""
            const char *a = "char path[SAMPLE_PATH_MAX];";
            const char *b = "quote \" char path[SAMPLE_PATH_MAX];";
            char c = '"'; char d[SAMPLE_D_MAX];
            """
        self.assertEqual(kinds(text), [(3, "array-size-name")])

    def test_line_numbers_are_kept_after_block_comment(self) -> None:
        text = """
            /* 日本語の
               コメント */
            char path[SAMPLE_PATH_MAX];
            """
        self.assertEqual(kinds(text), [(3, "array-size-name")])


class AllowedNameTest(unittest.TestCase):
    def test_allowed_names_are_not_reported(self) -> None:
        for name in sorted(CHECKER.ALLOWED_NAMES):
            with self.subTest(name=name):
                text = f"char a[{name}];\nwchar_t b[{name}];\nx = {name} - 1U;\n#define {name} 1U\n"
                self.assertEqual(kinds(text), [])

    def test_allowed_names_match_the_guideline_table(self) -> None:
        guideline = Path(__file__).resolve().parent.parent / "docs/coding-guideline.md"
        text = guideline.read_text(encoding="utf-8")
        start = text.index("Table: 末尾の語の例外")
        table = text[start : text.index("例外を追加する場合", start)]
        for name in CHECKER.ALLOWED_NAMES:
            self.assertIn(f"`{name}`", table)


class ExceptionNoteTest(unittest.TestCase):
    def test_note_on_previous_line_suppresses(self) -> None:
        text = """
            /* 文字列の大きさの例外: array-size-name - 経路の数であり、文字列の容量ではない。 */
            char state_flags[POTR_MAX_PATH];
            """
        self.assertEqual(kinds(text), [])

    def test_note_on_same_line_suppresses(self) -> None:
        text = "char flags[SAMPLE_MAX]; /* 文字列の大きさの例外: array-size-name - 個数である。 */\n"
        self.assertEqual(kinds(text), [])

    def test_line_comment_note_suppresses(self) -> None:
        text = """
            // 文字列の大きさの例外: capacity-constant - ポインターのため。
            (void)cplat_strcpy(p, SAMPLE_NAME_SIZE, s);
            """
        self.assertEqual(kinds(text), [])

    def test_note_covers_only_the_next_line(self) -> None:
        text = """
            /* 文字列の大きさの例外: array-size-name - 個数である。 */
            char a[SAMPLE_A_MAX];
            char b[SAMPLE_B_MAX];
            """
        self.assertEqual(kinds(text), [(3, "array-size-name")])

    def test_note_of_another_kind_does_not_suppress(self) -> None:
        text = """
            /* 文字列の大きさの例外: capacity-constant - ポインターのため。 */
            char a[SAMPLE_A_MAX];
            """
        self.assertEqual(kinds(text), [(2, "array-size-name")])

    def test_note_without_reason_is_reported(self) -> None:
        text = """
            /* 文字列の大きさの例外: array-size-name - */
            char a[SAMPLE_A_MAX];
            /* 文字列の大きさの例外: array-size-name */
            char b[SAMPLE_B_MAX];
            """
        self.assertEqual(
            kinds(text),
            [(1, "exception-without-reason"), (2, "array-size-name"), (3, "exception-without-reason"), (4, "array-size-name")],
        )

    def test_multiline_note(self) -> None:
        text = """
            /*
             * 文字列の大きさの例外: array-size-name -
             * 個数である。
             */
            char a[SAMPLE_A_MAX];
            """
        self.assertEqual(kinds(text), [])


class OutputTest(unittest.TestCase):
    def test_output_format_and_exit_codes(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            bad = Path(directory) / "bad.c"
            bad.write_text("/* 日本語 */\nchar path[SAMPLE_PATH_MAX];\n", encoding="utf-8")
            good = Path(directory) / "good.c"
            good.write_text("char path[SAMPLE_PATH_SIZE];\n", encoding="utf-8")

            code, output = run_main([str(bad)])
            self.assertEqual(code, 1)
            lines = output.splitlines()
            self.assertEqual(len(lines), 1)
            self.assertTrue(lines[0].startswith(f"{bad}:2: array-size-name: "))
            self.assertEqual(lines[0].split(": ")[1], "array-size-name")

            self.assertEqual(run_main([str(good)]), (0, ""))
            code, output = run_main([directory])
            self.assertEqual(code, 1)
            self.assertEqual(len(output.splitlines()), 1)

    def test_argument_errors_return_2(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            self.assertEqual(run_main([str(Path(directory) / "missing.c")])[0], 2)
        with self.assertRaises(SystemExit) as context:
            run_main(["--unknown"])
        self.assertEqual(context.exception.code, 2)

    def test_non_source_files_and_third_party_paths_are_skipped_in_a_directory(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "notes.txt").write_text("char path[SAMPLE_PATH_MAX];\n", encoding="utf-8")
            (root / "app/lua/prod").mkdir(parents=True)
            (root / "app/lua/prod/a.c").write_text("char path[SAMPLE_PATH_MAX];\n", encoding="utf-8")
            self.assertEqual(run_main([directory]), (0, ""))


def git_available() -> bool:
    try:
        subprocess.run(["git", "--version"], capture_output=True, check=True)
    except (OSError, subprocess.CalledProcessError):
        return False
    return True


@unittest.skipUnless(git_available(), "git が必要です")
class DefaultTargetTest(unittest.TestCase):
    def test_default_targets_exclude_third_party_ignored_and_symlinks(self) -> None:
        bad = "char path[SAMPLE_PATH_MAX];\n"
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            subprocess.run(["git", "init", "-q", str(root)], check=True, capture_output=True)
            files = {
                "app/sample/prod/a.c": True,
                "app/sample/test/b.cc": True,
                "app/sample/prod/c.h": True,
                "framework/testfw/d.c": True,
                "framework/docsfw/e.c": True,
                "app/sample/docs/f.c": False,
                "app/lua/prod/g.c": False,
                "app/cjson/prod/g.c": False,
                "app/openssl/prod/g.c": False,
                "app/sqlite/prod/g.c": False,
                "app/zlib/prod/g.c": False,
                "app/sample/prod/ignored.c": False,
                "app/sample/prod/note.txt": False,
                "framework/makefw/h.c": False,
            }
            for name in files:
                path = root / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(bad, encoding="utf-8")
            (root / ".gitignore").write_text("ignored.c\n", encoding="utf-8")
            try:
                (root / "app/sample/prod/link.c").symlink_to(root / "app/sample/prod/a.c")
            except OSError:
                pass

            original_root = CHECKER.WORKSPACE_ROOT
            original_cwd = os.getcwd()
            CHECKER.WORKSPACE_ROOT = root
            os.chdir(root)
            try:
                code, output = run_main([])
            finally:
                os.chdir(original_cwd)
                CHECKER.WORKSPACE_ROOT = original_root

            self.assertEqual(code, 1)
            reported = sorted(line.split(":")[0].replace("\\", "/") for line in output.splitlines())
            expected = sorted(name for name, target in files.items() if target)
            self.assertEqual(reported, expected)


if __name__ == "__main__":
    unittest.main()
