#!/usr/bin/env python3
"""check_c_doxygen_marker.py の単体テスト。"""

from __future__ import annotations

import importlib.util
import io
from contextlib import redirect_stdout
from pathlib import Path
import sys
import tempfile
import textwrap
import unittest


SCRIPT_PATH = Path(__file__).resolve().parent.parent / "bin/check_c_doxygen_marker.py"
SPEC = importlib.util.spec_from_file_location("check_c_doxygen_marker", SCRIPT_PATH)
assert SPEC is not None
assert SPEC.loader is not None
CHECKER = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = CHECKER
SPEC.loader.exec_module(CHECKER)

MARKER = "/* Doxygen コメントは、宣言に記載 */"
LEGACY = "/* Doxygen コメントは、ヘッダーに記載 */"


def source(text: str) -> str:
    return textwrap.dedent(text).lstrip("\n")


def kinds(text: str, header_doc: dict[str, bool] | None = None, require_forward_decl: bool = True) -> list[tuple[str, str]]:
    results = CHECKER.check_text(source(text), header_doc or {}, require_forward_decl)
    return [(kind, name) for _, kind, name in results]


class PublicFunctionTest(unittest.TestCase):
    def test_marker_with_header_doc_is_valid(self) -> None:
        text = f"""
            {MARKER}

            int f(void)
            {{
                return 0;
            }}
            """
        self.assertEqual(kinds(text, {"f": True}), [])

    def test_marker_missing(self) -> None:
        text = """
            int f(void)
            {
                return 0;
            }
            """
        self.assertEqual(kinds(text, {"f": True}), [("marker-missing", "f")])

    def test_marker_unnecessary_without_header_doc(self) -> None:
        text = f"""
            {MARKER}

            int f(void)
            {{
                return 0;
            }}
            """
        self.assertEqual(kinds(text, {"f": False}), [("marker-unnecessary", "f")])

    def test_legacy_marker_text(self) -> None:
        text = f"""
            {LEGACY}

            int f(void)
            {{
                return 0;
            }}
            """
        self.assertEqual(kinds(text, {"f": True}), [("old-marker-text", "f")])

    def test_doc_duplicate(self) -> None:
        text = f"""
            {MARKER}

            /**
             * @brief 説明です。
             */
            int f(void)
            {{
                return 0;
            }}
            """
        self.assertEqual(kinds(text, {"f": True}), [("doc-duplicate", "f")])

    def test_tagless_one_line_is_duplicate(self) -> None:
        text = f"""
            {MARKER}

            /** 説明です。 */
            int f(void)
            {{
                return 0;
            }}
            """
        self.assertEqual(kinds(text, {"f": True}), [("doc-duplicate", "f")])

    def test_copydoc_is_duplicate(self) -> None:
        text = f"""
            {MARKER}

            /** @copydoc f */
            int f(void)
            {{
                return 0;
            }}
            """
        self.assertEqual(kinds(text, {"f": True}), [("doc-duplicate", "f")])

    def test_details_supplement_is_valid(self) -> None:
        text = f"""
            {MARKER}

            /**
             * @details 実装の補足です。
             */
            int f(void)
            {{
                return 0;
            }}
            """
        self.assertEqual(kinds(text, {"f": True}), [])

    def test_attribute_after_declaration_in_header(self) -> None:
        header = source(
            """
            /**
             * @brief 説明です。
             */
            int f(const char *fmt, ...)
            #if defined(__GNUC__)
                __attribute__((format(printf, 1, 2)))
            #endif
                ;
            """
        )
        items = CHECKER.parse_items(header)
        self.assertEqual([(i.kind, i.name) for i in items], [("decl", "f")])
        self.assertIsNotNone(items[0].doc)

    def test_attribute_macro_after_declaration_in_header(self) -> None:
        header = source(
            """
            /**
             * @brief 説明です。
             */
            int f(char *dest, CPLAT_PRINTF_FORMAT_STRING const char *fmt, ...) CPLAT_PRINTF_FORMAT(2, 3);
            """
        )
        items = CHECKER.parse_items(header)
        self.assertEqual([(i.kind, i.name) for i in items], [("decl", "f")])
        self.assertIsNotNone(items[0].doc)

    def test_macro_wrapped_return_type(self) -> None:
        text = f"""
            {MARKER}

            CJSON_PUBLIC(cJSON *) parse_value(const char *value)
            {{
                return 0;
            }}
            """
        self.assertEqual(kinds(text, {"parse_value": True}), [])


class StaticFunctionTest(unittest.TestCase):
    def test_documented_forward_declaration_with_marker(self) -> None:
        text = f"""
            /** @brief 説明です。 */
            static int helper(int a);

            {MARKER}

            static int helper(int a)
            {{
                return a;
            }}
            """
        self.assertEqual(kinds(text), [])

    def test_undocumented_forward_declaration_without_marker(self) -> None:
        text = """
            static int helper(int a);

            static int helper(int a)
            {
                return a;
            }
            """
        self.assertEqual(kinds(text), [])

    def test_no_forward_declaration(self) -> None:
        text = """
            static int helper(int a)
            {
                return a;
            }
            """
        self.assertEqual(kinds(text), [("static-no-forward-decl", "helper")])
        self.assertEqual(kinds(text, require_forward_decl=False), [])

    def test_marker_missing_for_documented_forward_declaration(self) -> None:
        text = """
            /** @brief 説明です。 */
            static int helper(int a);

            static int helper(int a)
            {
                return a;
            }
            """
        self.assertEqual(kinds(text), [("marker-missing", "helper")])

    def test_marker_unnecessary_for_undocumented_forward_declaration(self) -> None:
        text = f"""
            static int helper(int a);

            {MARKER}

            static int helper(int a)
            {{
                return a;
            }}
            """
        self.assertEqual(kinds(text), [("marker-unnecessary", "helper")])

    def test_doc_on_definition(self) -> None:
        text = """
            static int helper(int a);

            /**
             * @brief 説明です。
             * @param[in] a 値。
             */
            static int helper(int a)
            {
                return a;
            }
            """
        self.assertEqual(kinds(text), [("static-doc-on-definition", "helper")])

    def test_tagless_one_line_on_definition(self) -> None:
        text = """
            static int helper(int a);

            /** 説明です。 */
            static int helper(int a)
            {
                return a;
            }
            """
        self.assertEqual(kinds(text), [("static-doc-on-definition", "helper")])

    def test_copydoc_on_definition(self) -> None:
        text = """
            static int helper(int a);

            /** @copydoc helper */
            static int helper(int a)
            {
                return a;
            }
            """
        self.assertEqual(kinds(text), [("static-doc-on-definition", "helper")])

    def test_details_on_static_definition_is_valid(self) -> None:
        text = """
            static int helper(int a);

            /**
             * @details 実装の補足です。
             */
            static int helper(int a)
            {
                return a;
            }
            """
        self.assertEqual(kinds(text), [])


class ParserTest(unittest.TestCase):
    def test_extern_c_block_and_struct(self) -> None:
        text = """
            #ifdef __cplusplus
            extern "C" {
            #endif

            typedef struct { int a; } point;

            struct point_ops { int (*fn)(int); };

            int f(void);

            #ifdef __cplusplus
            }
            #endif
            """
        items = CHECKER.parse_items(source(text))
        self.assertEqual([(i.kind, i.name) for i in items], [("decl", "f")])

    def test_function_pointer_and_variable_are_ignored(self) -> None:
        text = """
            static int (*fp)(int) = 0;
            static const char *table[] = { "a", "b" };

            int g(void)
            {
                const char *s = "{";
                return s != 0;
            }
            """
        items = CHECKER.parse_items(source(text))
        self.assertEqual([(i.kind, i.name) for i in items], [("def", "g")])

    def test_macro_invocation_without_semicolon_ends_item(self) -> None:
        text = f"""
            DEFINE_GETTER(get_a, a, int)
            DEFINE_GETTER(get_b,
                          b, int)
            {MARKER}

            int h(void)
            {{
                return 0;
            }}
            """
        items = CHECKER.parse_items(source(text))
        self.assertEqual([(i.kind, i.name) for i in items], [("def", "h")])
        self.assertIsNotNone(items[0].marker)
        self.assertEqual(kinds(text, {"h": True}), [])

    def test_macro_function_head_followed_by_body_is_kept(self) -> None:
        text = """
            DEFINE_HANDLER(on_event)
            {
                return;
            }

            int k(void);
            """
        items = CHECKER.parse_items(source(text))
        self.assertEqual([(i.kind, i.name) for i in items], [("def", "DEFINE_HANDLER"), ("decl", "k")])

    def test_header_is_found_from_app_prod(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp) / "app" / "sample"
            include = root / "prod" / "include"
            libsrc = root / "prod" / "libsrc"
            include.mkdir(parents=True)
            libsrc.mkdir(parents=True)
            (include / "sample.h").write_text("/** @brief 説明です。 */\nint f(void);\n", encoding="utf-8", newline="\n")
            target = libsrc / "sample.c"
            target.write_text("int f(void)\n{\n    return 0;\n}\n", encoding="utf-8", newline="\n")
            CHECKER._HEADER_CACHE.clear()
            results = CHECKER.check_file(target)
            self.assertEqual([(kind, name) for _, kind, name in results], [("marker-missing", "f")])
            CHECKER._HEADER_CACHE.clear()

    def test_marker_after_closing_namespace(self) -> None:
        text = f"""
            namespace
            {{
            int helper(void)
            {{
                return 0;
            }}
            }} /* namespace */

            {MARKER}

            int f(void)
            {{
                return 0;
            }}
            """
        self.assertEqual(kinds(text, {"f": True}), [])

    def test_same_directory_header_is_found(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp) / "app" / "sample" / "test"
            root.mkdir(parents=True)
            (root / "fake.h").write_text("/** @brief 説明です。 */\nint f(void);\n", encoding="utf-8", newline="\n")
            target = root / "fake.c"
            target.write_text("int f(void)\n{\n    return 0;\n}\n", encoding="utf-8", newline="\n")
            CHECKER._HEADER_CACHE.clear()
            results = CHECKER.check_file(target)
            self.assertEqual([(kind, name) for _, kind, name in results], [("marker-missing", "f")])
            CHECKER._HEADER_CACHE.clear()

    def test_main_exit_code(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            clean = Path(tmp) / "clean.c"
            clean.write_text("int f(void)\n{\n    return 0;\n}\n", encoding="utf-8", newline="\n")
            self.assertEqual(CHECKER.main([str(clean)]), 0)
            dirty = Path(tmp) / "dirty.c"
            dirty.write_text(f"{LEGACY}\n\nint f(void)\n{{\n    return 0;\n}}\n", encoding="utf-8", newline="\n")
            self.assertEqual(CHECKER.main([str(dirty)]), 1)


class AppTestTreeExclusionTest(unittest.TestCase):
    def _write(self, path: Path, text: str) -> None:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8", newline="\n")

    def test_direct_file_and_directory_skip_app_test_tree(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp) / "app" / "sample"
            header = root / "prod" / "include" / "sample.h"
            prod = root / "prod" / "libsrc" / "lib.c"
            nested = root / "prod" / "libsrc" / "mod" / "test" / "syslog_test.c"
            fake = root / "test" / "src" / "fake.c"
            body = "int {name}(void)\n{{\n    return 0;\n}}\n"
            self._write(
                header,
                "/** @brief 説明です。 */\nint f(void);\n"
                "/** @brief 説明です。 */\nint g(void);\n"
                "/** @brief 説明です。 */\nint h(void);\n",
            )
            self._write(prod, body.format(name="f"))
            self._write(nested, body.format(name="g"))
            self._write(fake, body.format(name="h"))
            CHECKER._HEADER_CACHE.clear()
            original = CHECKER.tracked_files
            CHECKER.tracked_files = lambda directory: None
            try:
                self.assertEqual(CHECKER.iter_sources([fake]), [])
                self.assertEqual(CHECKER.main([str(fake)]), 0)
                self.assertEqual(CHECKER.main([str(root / "test")]), 0)
                found = {path.resolve() for path in CHECKER.iter_sources([root])}
                self.assertIn(prod.resolve(), found)
                self.assertIn(nested.resolve(), found)
                self.assertNotIn(fake.resolve(), found)
                output = io.StringIO()
                with redirect_stdout(output):
                    code = CHECKER.main([str(root)])
                text = output.getvalue()
                self.assertEqual(code, 1)
                self.assertIn(str(prod), text)
                self.assertIn(str(nested), text)
                self.assertNotIn(str(fake), text)
            finally:
                CHECKER.tracked_files = original
                CHECKER._HEADER_CACHE.clear()


if __name__ == "__main__":
    unittest.main()
