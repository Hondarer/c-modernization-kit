#!/usr/bin/env python3
"""check-utf8-bom.py の単体テスト。"""

from __future__ import annotations

import contextlib
import importlib.util
import io
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

SCRIPT_PATH = Path(__file__).resolve().parent.parent / "bin/check-utf8-bom.py"
SPEC = importlib.util.spec_from_file_location("check_utf8_bom", SCRIPT_PATH)
assert SPEC is not None
assert SPEC.loader is not None
CHECKER = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = CHECKER
SPEC.loader.exec_module(CHECKER)

BOM = b"\xef\xbb\xbf"
EDITORCONFIG = """\
root = true

[*]
charset = utf-8

[*.ps1]
charset = utf-8-bom

[*.mc]
charset = utf-8-bom

[*.{bat,cmd}]
end_of_line = crlf
"""


class PatternTest(unittest.TestCase):
    def test_parse_picks_only_bom_sections(self) -> None:
        self.assertEqual(CHECKER.parse_bom_patterns(EDITORCONFIG), ["*.ps1", "*.mc"])

    def test_brace_expansion(self) -> None:
        text = "[*.{ps1,mc}]\ncharset = utf-8-bom\n"
        self.assertEqual(CHECKER.parse_bom_patterns(text), ["*.ps1", "*.mc"])

    def test_match_by_name_and_directory(self) -> None:
        patterns = ["*.ps1"]
        self.assertTrue(CHECKER.matches_any("a/b/c.ps1", patterns))
        self.assertFalse(CHECKER.matches_any("a/b/c.ps1.txt", patterns))
        self.assertTrue(CHECKER.matches_any("a/c.ps1", ["a/*.ps1"]))
        self.assertFalse(CHECKER.matches_any("b/c.ps1", ["a/*.ps1"]))


class WorkspaceTest(unittest.TestCase):
    def setUp(self) -> None:
        self._temp = tempfile.TemporaryDirectory()
        self.addCleanup(self._temp.cleanup)
        self.root = Path(self._temp.name)
        self._git("init", "-q")
        (self.root / ".editorconfig").write_text(EDITORCONFIG, encoding="utf-8")

    def _git(self, *args: str) -> None:
        subprocess.run(["git", *args], cwd=self.root, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    def _add(self, rel_path: str, data: bytes) -> None:
        path = self.root / rel_path
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        self._git("add", rel_path)

    def _run(self) -> tuple[int, str, str]:
        out = io.StringIO()
        err = io.StringIO()
        argv = ["check-utf8-bom.py", "--root", str(self.root)]
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            old_argv = sys.argv
            sys.argv = argv
            try:
                code = CHECKER.main()
            finally:
                sys.argv = old_argv
        return code, out.getvalue(), err.getvalue()

    def test_passes_when_all_have_bom(self) -> None:
        self._add("a.ps1", BOM + b"Write-Host 1\n")
        self._add("sub/b.mc", BOM + b"MessageId=1\n")
        self._add("c.txt", b"no bom needed\n")
        code, _, _ = self._run()
        self.assertEqual(code, 0)

    def test_fails_for_ps1_without_bom(self) -> None:
        self._add("a.ps1", BOM + b"Write-Host 1\n")
        self._add("sub/missing.ps1", b"Write-Host 2\n")
        code, out, _ = self._run()
        self.assertEqual(code, 1)
        self.assertIn("sub/missing.ps1", out)
        self.assertNotIn("a.ps1:", out)

    def test_fails_for_mc_without_bom(self) -> None:
        self._add("x.mc", b"MessageId=1\n")
        code, out, _ = self._run()
        self.assertEqual(code, 1)
        self.assertIn("x.mc", out)

    def test_untracked_file_is_ignored(self) -> None:
        self._add("a.ps1", BOM + b"x\n")
        (self.root / "untracked.ps1").write_bytes(b"x\n")
        code, _, _ = self._run()
        self.assertEqual(code, 0)

    def test_missing_editorconfig_is_error(self) -> None:
        (self.root / ".editorconfig").unlink()
        code, _, _ = self._run()
        self.assertEqual(code, 2)


if __name__ == "__main__":
    unittest.main()
