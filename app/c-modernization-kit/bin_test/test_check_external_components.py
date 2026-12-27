#!/usr/bin/env python3
"""check_external_components.py の照合、判定、Issue の更新を検証する。通信と gh は差し替える。"""

from __future__ import annotations

import contextlib
import hashlib
import http.client
import io
import json
import subprocess
import sys
import tarfile
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "bin"))

import check_external_components as checker  # noqa: E402

ARCHIVE = b"archive"
ARCHIVE_SHA256 = hashlib.sha256(ARCHIVE).hexdigest()

COMPONENT = f"""
[[component]]
name = "Demo"
version = "1.2.3"
source = "https://example.com/demo"
modified = ""
used_by = ["app/secret"]
advisories = ["osv"]

[component.latest]
kind = "git-tag"
repository = "https://example.com/demo.git"
pattern = '^v(\\d+\\.\\d+\\.\\d+)$'

[[component.files]]
path = "app/demo/packages/demo-1.2.3.zip"
sha256 = "{ARCHIVE_SHA256}"
"""

KNOWN = """
[[component.known]]
ids = ["CVE-2026-1"]
version = "1.2.3"
status = "not-affected"
reason = "内部の理由"
checked = "2026-12-27"

[[component.known]]
ids = ["CVE-2026-2"]
version = "1.2.3"
status = "waiting"
reason = "内部の理由"
checked = "2026-12-27"
"""

OTHER = """
[[component]]
name = "Other.Package"
version = "2.0.0"
source = "https://example.com/other"
modified = ""
used_by = []
advisories = ["osv"]
latest = { kind = "nuget", package = "Other.Package" }
files = [{ path = "app/other/other.csproj", contains = '<PackageReference Include="Other.Package" Version="2.0.0" />' }]
"""


def result_of(**rows: list[tuple[str, ...]]) -> checker.Result:
    return {**checker.empty_result(), **rows}


class FakeSources:
    """部品の名前ごとに、決めた最新版と脆弱性を返す。例外を渡すと、照会の失敗になる。"""

    def __init__(self, latest: dict, advisories: dict) -> None:
        self._latest = latest
        self._advisories = advisories

    @staticmethod
    def _value(value):
        if isinstance(value, Exception):
            raise value
        return value

    def latest_version(self, component):
        return self._value(self._latest.get(component.name, component.version))

    def advisories(self, component, source):
        return self._value(self._advisories.get((component.name, source), []))


class FakeIssues:
    """Issue を 1 つだけ持ち、呼び出しを記録する。"""

    def __init__(self, issue: checker.Issue | None = None) -> None:
        self.issue = issue
        self.calls: list[str] = []
        self.comments: list[str] = []

    def find(self):
        return self.issue

    def create(self, body):
        self.calls.append("create")
        self.issue = checker.Issue(1, True, body)

    def comment(self, issue, text):
        self.calls.append("comment")
        self.comments.append(text)

    def edit(self, issue, body, is_open):
        self.calls.append("edit")
        self.issue = checker.Issue(issue.number, is_open, body)


class ListTest(unittest.TestCase):
    def test_valid_list(self):
        components = checker.parse_components(COMPONENT + KNOWN + OTHER)
        self.assertEqual([component.name for component in components], ["Demo", "Other.Package"])
        self.assertEqual([known.status for known in components[0].known], ["not-affected", "waiting"])

    def test_invalid_lists(self):
        cases = {
            "TOML の誤り": ("[[component]\n", None),
            "項目がない": ('version = "1.2.3"\n', ""),
            "知らない項目": ('modified = ""', 'modified = ""\nlicence = "MIT"'),
            "版の形": ('version = "1.2.3"', 'version = "1.2.3-rc1"'),
            "名前の形": ('name = "Demo"', 'name = "Demo | @user"'),
            "配布元の形": ('source = "https://example.com/demo"', 'source = "http://example.com/demo"'),
            "調べ方の種類": ('kind = "git-tag"', 'kind = "web"'),
            "正規表現の誤り": ("pattern = '^v(", "pattern = '^v(("),
            "正規表現のグループがない": ("pattern = '^v(\\d+\\.\\d+\\.\\d+)$'", "pattern = '^v1$'"),
            "脆弱性の調べ方": ('advisories = ["osv"]', 'advisories = ["nvd"]'),
            "脆弱性の調べ方がない": ('advisories = ["osv"]', "advisories = []"),
            "ワークスペースの外": ('path = "app/demo/', 'path = "../demo/'),
            "SHA-256 の形": (ARCHIVE_SHA256, "ABC"),
            "ファイルの確かめ方がない": (f'sha256 = "{ARCHIVE_SHA256}"', ""),
            "contains に版がない": (f'sha256 = "{ARCHIVE_SHA256}"', 'contains = "9.9.9"'),
            "status の値": ('status = "waiting"', 'status = "ignored"'),
            "理由がない": ('reason = "内部の理由"', 'reason = ""'),
            "番号の形": ('ids = ["CVE-2026-1"]', 'ids = ["CVE-2026-1 -->"]'),
            "日付の形": ('checked = "2026-12-27"', 'checked = "today"'),
        }
        for label, (before, after) in cases.items():
            with self.subTest(label):
                text = COMPONENT + KNOWN
                if after is None:
                    text = before
                else:
                    self.assertIn(before, text)
                    text = text.replace(before, after)
                with self.assertRaises(checker.ListError):
                    checker.parse_components(text)

    def test_duplicate_name(self):
        with self.assertRaisesRegex(checker.ListError, "Demo is listed more than once"):
            checker.parse_components(COMPONENT + COMPONENT)


class VerifyTest(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory(prefix="external components ")
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self._write(str(checker.COMPONENT_LIST), (COMPONENT + KNOWN + OTHER).encode("utf-8"))
        self._write("app/demo/packages/demo-1.2.3.zip", ARCHIVE)
        self._write("app/demo/packages/README.md", b"")
        self._write(
            "app/other/other.csproj",
            b'<Project>\r\n  <PackageReference Include="Other.Package" Version="2.0.0" />\r\n</Project>\r\n',
        )

    def _write(self, path: str, data: bytes) -> None:
        target = self.root / path
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(data)

    def _run(self) -> tuple[int, str, str]:
        stdout, stderr = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(stdout), contextlib.redirect_stderr(stderr):
            code = checker.main([], self.root)
        return code, stdout.getvalue(), stderr.getvalue()

    def test_matching_files(self):
        self.assertEqual(self._run(), (0, "OK: 2 components match external-components.toml.\n", ""))

    def test_missing_file_and_unlisted_package(self):
        (self.root / "app/demo/packages/demo-1.2.3.zip").rename(self.root / "app/demo/packages/demo-1.2.4.zip")
        code, _, stderr = self._run()
        self.assertEqual(code, 1)
        self.assertEqual(stderr.splitlines(), [
            "ERROR: Demo: app/demo/packages/demo-1.2.4.zip is not listed. Update external-components.toml.",
            "ERROR: Demo: app/demo/packages/demo-1.2.3.zip does not exist.",
        ])

    def test_unlisted_package_of_unlisted_app(self):
        self._write("app/new/packages/new-1.0.tar.gz", b"new")
        code, _, stderr = self._run()
        self.assertEqual(code, 1)
        self.assertEqual(
            stderr, "ERROR: new: app/new/packages/new-1.0.tar.gz is not listed. Update external-components.toml.\n")

    def test_different_sha256(self):
        self._write("app/demo/packages/demo-1.2.3.zip", b"changed")
        code, _, stderr = self._run()
        self.assertEqual(code, 1)
        actual = hashlib.sha256(b"changed").hexdigest()
        self.assertEqual(
            stderr,
            f"ERROR: Demo: app/demo/packages/demo-1.2.3.zip has SHA-256 {actual}, expected {ARCHIVE_SHA256}.\n")

    def test_missing_version_line(self):
        # コメントに同じ版があっても、行の全体が違えば合わない。
        self._write("app/other/other.csproj", b'<!-- <PackageReference Include="Other.Package" Version="2.0.0" /> -->\n')
        code, _, stderr = self._run()
        self.assertEqual(code, 1)
        self.assertEqual(
            stderr,
            'ERROR: Other.Package: app/other/other.csproj does not contain '
            '"<PackageReference Include="Other.Package" Version="2.0.0" />".\n')

    def test_known_advisories_for_old_version(self):
        text = (COMPONENT + KNOWN + OTHER).replace('ids = ["CVE-2026-2"]\nversion = "1.2.3"', 'ids = ["CVE-2026-2"]\nversion = "1.2.2"')
        self._write(str(checker.COMPONENT_LIST), text.encode("utf-8"))
        code, _, stderr = self._run()
        self.assertEqual(code, 1)
        self.assertEqual(stderr, "ERROR: Demo: known advisories were checked for 1.2.2, not 1.2.3. Review them again.\n")

    def test_invalid_list(self):
        self._write(str(checker.COMPONENT_LIST), b"[[component]\n")
        self.assertEqual(self._run()[0], 2)
        (self.root / checker.COMPONENT_LIST).unlink()
        self.assertEqual(self._run()[0], 2)

    def test_invalid_arguments(self):
        for argv, environment in ((["--update-issue"], {"GITHUB_REPOSITORY": "owner/repository"}),
                                  (["--online", "--update-issue"], {})):
            with self.subTest(argv=argv), mock.patch.dict("os.environ", environment, clear=True):
                with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as raised:
                    checker.main(argv, self.root)
                self.assertEqual(raised.exception.code, 2)


class VersionTest(unittest.TestCase):
    def test_order(self):
        self.assertGreater(checker.version_key("1.10.0"), checker.version_key("1.9.9"))
        self.assertGreater(checker.version_key("1.4.1"), checker.version_key("1.4"))
        self.assertEqual(checker.version_key("1.4.0"), checker.version_key("1.4"))

    def test_tags(self):
        output = "\n".join([
            "aaa\trefs/tags/v1.2.3", "bbb\trefs/tags/v1.2.3^{}", "ccc\trefs/tags/v1.3.0-rc1", "ddd\trefs/tags/other-9.9.9",
            "eee\trefs/tags/v1.10.0"])
        tags = checker.parse_tags(output, r"^v(\d+\.\d+\.\d+)$")
        self.assertEqual(tags, {"1.2.3": "bbb", "1.10.0": "eee"})
        self.assertEqual(checker.newest_stable_version(list(tags)), "1.10.0")
        with self.assertRaises(checker.LookupFailure):
            checker.parse_tags("aaa\trefs/tags/release", r"^v(\d+)$")

    def test_prerelease_is_excluded(self):
        self.assertEqual(checker.newest_stable_version(["1.0.0", "2.0.0-preview.1", "1.5.0"]), "1.5.0")
        with self.assertRaises(checker.LookupFailure):
            checker.newest_stable_version(["2.0.0-preview.1"])

    def test_unexpected_version(self):
        for value in ("1.2.3 | @user", "<b>1</b>", None, "7"):
            with self.subTest(value=value), self.assertRaises(checker.LookupFailure):
                checker.require_version(value)


class AdvisoryTest(unittest.TestCase):
    def test_cve_is_preferred(self):
        entry = {"id": "GHSA-aaaa-bbbb-cccc", "aliases": ["CVE-2026-9", "CVE-2026-8"]}
        self.assertEqual(checker.advisory_identifiers(entry), ("CVE-2026-8", "CVE-2026-9", "GHSA-aaaa-bbbb-cccc"))

    def test_unexpected_identifier(self):
        for value in ("CVE-2026-1 --> @user", "CVE-2026--1", "x", None):
            with self.subTest(value=value), self.assertRaises(checker.LookupFailure):
                checker.advisory_identifiers({"id": value})

    def test_ranges(self):
        def semver(**values):
            return {"status": "affected", "versionType": "semver", **values}

        cases = [
            ("範囲の始め", semver(version="1.2.3", lessThan="1.2.4"), True),
            ("範囲の終わりは含まない", semver(version="1.0.0", lessThan="1.2.3"), False),
            ("範囲の前", semver(version="1.2.4", lessThan="1.3.0"), False),
            ("終わりを含む範囲", semver(version="1.0.0", lessThanOrEqual="1.2.3"), True),
            ("終わりを含む範囲の後", semver(version="1.0.0", lessThanOrEqual="1.2.2"), False),
            ("上限がない", semver(version="1.0.0", lessThan="*"), True),
            ("1 つの版", semver(version="1.2.3"), True),
            ("ほかの 1 つの版", semver(version="1.2.2"), False),
            ("プレリリースの始め", semver(version="1.2.0-alpha1", lessThan="1.2.4"), True),
            ("影響しない版", {"status": "unaffected", "version": "1.2.3"}, False),
            ("文字が付く系列", {"status": "affected", "versionType": "custom", "version": "1.0.2zk", "lessThan": "1.0.2zl"}, False),
            ("文字で終わる範囲", {"status": "affected", "versionType": "custom", "version": "1.2.0", "lessThan": "1.2.9a"}, False),
        ]
        for label, affected_range, expected in cases:
            with self.subTest(label):
                self.assertIs(checker.is_affected("1.2.3", affected_range), expected)
        with self.assertRaises(checker.LookupFailure):
            checker.is_affected("1.2.3", semver(version="unknown"))

    def test_openssl_records(self):
        def record(identifier, version, less_than):
            versions = [{"status": "affected", "versionType": "semver", "version": version, "lessThan": less_than}]
            return {"cveMetadata": {"cveId": identifier}, "containers": {"cna": {"affected": [{"versions": versions}]}}}

        records = [{"statements": []}, record("CVE-2026-1", "3.5.0", "3.5.11"), record("CVE-2026-2", "3.6.0", "3.6.2")]
        self.assertEqual(checker.openssl_advisories("3.5.10", records), [("CVE-2026-1",)])
        with self.assertRaises(checker.LookupFailure):
            checker.openssl_advisories("3.5.10", [{"statements": []}])


class CheckOnlineTest(unittest.TestCase):
    def setUp(self):
        self.components = checker.parse_components(COMPONENT + KNOWN + OTHER)

    def _check(self, latest=None, advisories=None, previous=None):
        return checker.check_online(
            self.components, FakeSources(latest or {}, advisories or {}), previous or checker.empty_result())

    def test_new_version_and_advisories(self):
        report = self._check({"Demo": "1.3.0"}, {
            ("Demo", "osv"): [("CVE-2026-1", "GHSA-a-b-c"), ("CVE-2026-2",), ("CVE-2026-3",), ("CVE-2026-3",)]})
        self.assertEqual(report.result, result_of(
            updates=[("Demo", "1.2.3", "1.3.0")],
            unreviewed=[("Demo", "1.2.3", "CVE-2026-3")],
            waiting=[("Demo", "1.2.3", "CVE-2026-2")]))
        self.assertFalse(report.all_failed)

    def test_known_alias(self):
        report = self._check(advisories={("Demo", "osv"): [("CVE-2026-9", "CVE-2026-1")]})
        self.assertEqual(report.result, checker.empty_result())

    def test_known_for_other_version_is_ignored(self):
        text = COMPONENT + KNOWN.replace('version = "1.2.3"', 'version = "1.2.2"')
        self.components = checker.parse_components(text)
        report = self._check(advisories={("Demo", "osv"): [("CVE-2026-1",)]})
        self.assertEqual(report.result[checker.UNREVIEWED], [("Demo", "1.2.3", "CVE-2026-1")])

    def test_older_latest_version_is_not_reported(self):
        self.assertEqual(self._check({"Demo": "1.2.2"}).result, checker.empty_result())

    def test_failure_keeps_previous_result(self):
        previous = result_of(
            updates=[("Demo", "1.2.3", "1.3.0")],
            unreviewed=[("Demo", "1.2.3", "CVE-2026-3"), ("Demo", "1.2.3", "CVE-2026-1"), ("Demo", "1.0.0", "CVE-2026-4")],
            waiting=[("Demo", "1.2.3", "CVE-2026-2")])
        failure = checker.LookupFailure("timeout")
        report = self._check({"Demo": failure, "Other.Package": "2.1.0"}, {("Demo", "osv"): failure}, previous)
        # 判断が not-affected に変わった番号と、前の版の番号は残さない。
        self.assertEqual(report.result, result_of(
            updates=[("Demo", "1.2.3", "1.3.0"), ("Other.Package", "2.0.0", "2.1.0")],
            unreviewed=[("Demo", "1.2.3", "CVE-2026-3")],
            waiting=[("Demo", "1.2.3", "CVE-2026-2")],
            failed=[("Demo", "1.2.3", "updates"), ("Demo", "1.2.3", "advisories")]))
        self.assertFalse(report.all_failed)
        self.assertIn("WARNING: Demo: the latest version could not be checked (timeout).", report.messages)

    def test_all_failed(self):
        failure = checker.LookupFailure("timeout")
        report = self._check(
            {"Demo": failure, "Other.Package": failure}, {("Demo", "osv"): failure, ("Other.Package", "osv"): failure})
        self.assertTrue(report.all_failed)


class UpdateIssueTest(unittest.TestCase):
    """結果 (ない、前回と同じ、変わった) と、Issue の状態 (ない、開いている、閉じている) の組み合わせ。"""

    def setUp(self):
        self.components = checker.parse_components(COMPONENT + KNOWN + OTHER)
        self.empty = checker.empty_result()
        self.first = result_of(updates=[("Demo", "1.2.3", "1.3.0")])
        self.second = result_of(updates=[("Demo", "1.2.3", "1.4.0")])

    def _issue(self, result, is_open):
        return checker.Issue(7, is_open, checker.render_body(result, self.components))

    def _update(self, issue, result):
        issues = FakeIssues(issue)
        checker.update_issue(issues, issue, result, self.components)
        return issues

    def test_no_issue(self):
        self.assertEqual(self._update(None, self.empty).calls, [])
        created = self._update(None, self.first)
        self.assertEqual(created.calls, ["create"])
        self.assertEqual(checker.parse_state(created.issue.body), self.first)

    def test_same_result(self):
        for is_open in (True, False):
            with self.subTest(is_open=is_open):
                self.assertEqual(self._update(self._issue(self.first, is_open), self.first).calls, [])

    def test_changed_result(self):
        for is_open in (True, False):
            with self.subTest(is_open=is_open):
                issues = self._update(self._issue(self.first, is_open), self.second)
                self.assertEqual(issues.calls, ["comment", "edit"])
                self.assertTrue(issues.issue.is_open)
                self.assertEqual(checker.parse_state(issues.issue.body), self.second)
                self.assertEqual(issues.comments, [
                    "前回からの変化は次のとおりです。\n\n"
                    "- 追加: Demo 1.2.3 の新しい版 1.4.0\n"
                    "- 解消: Demo 1.2.3 の新しい版 1.3.0\n"])

    def test_nothing_to_report_closes_open_issue(self):
        issues = self._update(self._issue(self.first, True), self.empty)
        self.assertEqual(issues.calls, ["comment", "edit"])
        self.assertFalse(issues.issue.is_open)
        self.assertIn("- 解消: Demo 1.2.3 の新しい版 1.3.0\n", issues.comments[0])
        self.assertIn("この Issue を閉じます。", issues.comments[0])

    def test_nothing_to_report_with_closed_issue(self):
        issues = self._update(self._issue(self.first, False), self.empty)
        self.assertEqual(issues.calls, ["edit"])
        self.assertFalse(issues.issue.is_open)
        self.assertEqual(self._update(self._issue(self.empty, False), self.empty).calls, [])
        # 本文を直したため、同じ結果がもう一度出たら知らせる。
        self.assertEqual(self._update(issues.issue, self.first).calls, ["comment", "edit"])

    def test_unreadable_state_is_treated_as_no_previous_result(self):
        for state in ("{", "[]", '{"updates":[]}', json.dumps({**self.empty, "updates": [["Demo", "1.2.3", "x"]]})):
            with self.subTest(state=state):
                issue = checker.Issue(7, True, f"{checker.STATE_MARK} {state} -->")
                issues = self._update(issue, self.first)
                self.assertEqual(issues.calls, ["comment", "edit"])
                self.assertIn("- 追加: Demo 1.2.3 の新しい版 1.3.0\n", issues.comments[0])

    def test_failed_comment_keeps_previous_state(self):
        issue = self._issue(self.first, True)
        issues = FakeIssues(issue)
        with mock.patch.object(issues, "comment", side_effect=OSError("failed")), self.assertRaises(OSError):
            checker.update_issue(issues, issue, self.second, self.components)
        self.assertEqual(checker.parse_state(issues.issue.body), self.first)


class BodyTest(unittest.TestCase):
    def setUp(self):
        self.components = checker.parse_components(COMPONENT + KNOWN + OTHER)

    def test_body(self):
        result = result_of(
            updates=[("Demo", "1.2.3", "1.3.0")],
            unreviewed=[("Demo", "1.2.3", "GHSA-aaaa-bbbb-cccc")],
            waiting=[("Demo", "1.2.3", "CVE-2026-2")],
            failed=[("Other.Package", "2.0.0", "advisories")])
        body = checker.render_body(result, self.components)
        self.assertEqual(body, """## 新しい版

| 部品 | いまの版 | 新しい版 |
| --- | --- | --- |
| [Demo](https://example.com/demo) | 1.2.3 | 1.3.0 |

## 判断が必要な脆弱性

| 部品 | いまの版 | 脆弱性 |
| --- | --- | --- |
| [Demo](https://example.com/demo) | 1.2.3 | [GHSA-aaaa-bbbb-cccc](https://osv.dev/vulnerability/GHSA-aaaa-bbbb-cccc) |

## 修正版を待っている脆弱性

| 部品 | いまの版 | 脆弱性 |
| --- | --- | --- |
| [Demo](https://example.com/demo) | 1.2.3 | [CVE-2026-2](https://www.cve.org/CVERecord?id=CVE-2026-2) |

## 確かめられなかった部品

| 部品 | いまの版 | 確かめられなかった内容 |
| --- | --- | --- |
| [Other.Package](https://example.com/other) | 2.0.0 | 脆弱性 |

""" + body[body.index(checker.STATE_MARK):])
        self.assertEqual(checker.parse_state(body), result)
        # 使う app、内部のパス、判断の理由は書かない。
        for private in ("app/", "内部の理由"):
            self.assertNotIn(private, body)

    def test_empty_sections(self):
        body = checker.render_body(checker.empty_result(), self.components)
        self.assertEqual(body.count("\n\nなし\n"), 4)


class RunOnlineTest(unittest.TestCase):
    """結果の表示、Issue の更新、終了コードのつながり。"""

    def setUp(self):
        self.components = checker.parse_components(COMPONENT + KNOWN)

    def _run(self, sources, issues):
        stdout, stderr = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(stdout), contextlib.redirect_stderr(stderr):
            code = checker.run_online(self.components, sources, issues)
        return code, stdout.getvalue()

    def test_second_run_changes_nothing(self):
        sources, issues = FakeSources({"Demo": "1.3.0"}, {("Demo", "osv"): [("CVE-2026-1",)]}), FakeIssues()
        self.assertEqual(self._run(sources, issues)[0], 0)
        self.assertEqual(self._run(sources, issues)[0], 0)
        self.assertEqual(issues.calls, ["create"])
        self.assertNotIn("CVE-2026-1", issues.issue.body)

    def test_without_issue_update(self):
        code, output = self._run(FakeSources({"Demo": "1.3.0"}, {}), None)
        self.assertEqual(code, 0)
        self.assertIn("updates: Demo 1.2.3 1.3.0\n", output)

    def test_all_failures_are_reported_and_fail(self):
        failure = checker.LookupFailure("secret detail")
        issues = FakeIssues()
        code, output = self._run(FakeSources({"Demo": failure}, {("Demo", "osv"): failure}), issues)
        self.assertEqual(code, 1)
        self.assertEqual(issues.calls, ["create"])
        self.assertIn("secret detail", output)
        self.assertNotIn("secret detail", issues.issue.body)

    def test_issue_failure_fails(self):
        with tempfile.TemporaryDirectory() as temporary:
            target = Path(temporary) / checker.COMPONENT_LIST
            target.parent.mkdir(parents=True)
            target.write_text(COMPONENT, encoding="utf-8")
            stderr = io.StringIO()
            with mock.patch.dict("os.environ", {"GITHUB_REPOSITORY": "owner/repository"}), \
                    mock.patch.object(checker.GitHubIssues, "find", side_effect=OSError("HTTP 403")), \
                    contextlib.redirect_stderr(stderr):
                self.assertEqual(checker.main(["--online", "--update-issue"], Path(temporary)), 1)
        self.assertEqual(stderr.getvalue(), "ERROR: The issue could not be updated: HTTP 403\n")


class OnlineSourcesTest(unittest.TestCase):
    """照会先と、応答の読み取り。urlopen と git は差し替える。"""

    def setUp(self):
        self.demo, self.other = checker.parse_components(COMPONENT + OTHER)
        self.sources = checker.OnlineSources()

    def test_git_component(self):
        tags = "aaa\trefs/tags/v1.2.3\nbbb\trefs/tags/v1.3.0\n"
        answers = [b'{"vulns":[{"id":"CVE-2026-1"}],"next_page_token":"next"}', b'{"vulns":[{"id":"CVE-2026-2"}]}']
        with mock.patch.object(self.sources, "list_tags", return_value=tags) as list_tags, \
                mock.patch.object(self.sources, "fetch", side_effect=answers) as fetch:
            self.assertEqual(self.sources.latest_version(self.demo), "1.3.0")
            self.assertEqual(self.sources.advisories(self.demo, "osv"), [("CVE-2026-1",), ("CVE-2026-2",)])
        list_tags.assert_called_once_with("https://example.com/demo.git")
        self.assertEqual([call.args for call in fetch.call_args_list], [
            ("https://api.osv.dev/v1/query", {"commit": "aaa"}),
            ("https://api.osv.dev/v1/query", {"commit": "aaa", "page_token": "next"})])

    def test_missing_tag_of_current_version(self):
        with mock.patch.object(self.sources, "list_tags", return_value="bbb\trefs/tags/v1.3.0\n"), \
                self.assertRaises(checker.LookupFailure):
            self.sources.advisories(self.demo, "osv")

    def test_nuget_component(self):
        answers = [b'{"versions":["2.0.0","2.1.0","3.0.0-beta"]}', b"{}"]
        with mock.patch.object(self.sources, "fetch", side_effect=answers) as fetch:
            self.assertEqual(self.sources.latest_version(self.other), "2.1.0")
            self.assertEqual(self.sources.advisories(self.other, "osv"), [])
        self.assertEqual([call.args for call in fetch.call_args_list], [
            ("https://api.nuget.org/v3-flatcontainer/other.package/index.json",),
            ("https://api.osv.dev/v1/query",
             {"version": "2.0.0", "package": {"name": "Other.Package", "ecosystem": "NuGet"}})])

    def test_npm_component(self):
        text = OTHER.replace('kind = "nuget", package = "Other.Package"', 'kind = "npm", package = "other"')
        component = checker.parse_components(text)[0]
        with mock.patch.object(self.sources, "fetch", side_effect=[b'{"version":"2.0.1"}', b"{}"]) as fetch:
            self.assertEqual(self.sources.latest_version(component), "2.0.1")
            self.sources.advisories(component, "osv")
        self.assertEqual(fetch.call_args_list[0].args, ("https://registry.npmjs.org/other/latest",))
        self.assertEqual(fetch.call_args_list[1].args[1]["package"], {"name": "other", "ecosystem": "npm"})

    def test_openssl_archive(self):
        versions = [{"status": "affected", "versionType": "semver", "version": "1.2.0", "lessThan": "1.2.4"}]
        record = {"cveMetadata": {"cveId": "CVE-2026-5"}, "containers": {"cna": {"affected": [{"versions": versions}]}}}
        buffer = io.BytesIO()
        with tarfile.open(fileobj=buffer, mode="w:gz") as archive:
            for name, content in (("main/secjson/CVE-2026-5.json", record), ("main/secjson/statements.json", {}),
                                  ("main/README.json", {"containers": "ignored"})):
                data = json.dumps(content).encode("utf-8")
                member = tarfile.TarInfo(name)
                member.size = len(data)
                archive.addfile(member, io.BytesIO(data))
        with mock.patch.object(self.sources, "fetch", return_value=buffer.getvalue()) as fetch:
            for _ in range(2):
                self.assertEqual(self.sources.advisories(self.demo, "openssl"), [("CVE-2026-5",)])
        fetch.assert_called_once_with(checker.OnlineSources.OPENSSL_METADATA_URL)

    def test_broken_answers_are_lookup_failures(self):
        for answer in (b"<html>", b"{}", b'{"versions":null}'):
            with self.subTest(answer=answer), mock.patch.object(self.sources, "fetch", return_value=answer), \
                    self.assertRaises(checker.LOOKUP_ERRORS):
                self.sources.latest_version(self.other)
        for answer in (b"not a tar", b"\x1f\x8b\x08\x00"):
            with self.subTest(answer=answer), mock.patch.object(self.sources, "fetch", return_value=answer), \
                    self.assertRaises(checker.LOOKUP_ERRORS):
                self.sources.advisories(self.demo, "openssl")

    def test_retries(self):
        response = mock.MagicMock()
        response.__enter__.return_value.read.return_value = b"ok"
        with mock.patch.object(checker.time, "sleep") as sleep, mock.patch.object(
                checker.urllib.request, "urlopen",
                side_effect=[OSError("reset"), http.client.IncompleteRead(b""), response]) as urlopen:
            self.assertEqual(self.sources.fetch("https://example.com/"), b"ok")
        self.assertEqual((urlopen.call_count, sleep.call_count), (3, 2))
        self.assertEqual(urlopen.call_args.kwargs, {"timeout": checker.HTTP_TIMEOUT_SECONDS})

    def test_gives_up_after_retries(self):
        expired = subprocess.TimeoutExpired("git", checker.COMMAND_TIMEOUT_SECONDS)
        with mock.patch.object(checker.time, "sleep"), \
                mock.patch.object(checker.subprocess, "run", side_effect=expired) as run, \
                self.assertRaises(checker.LookupFailure):
            self.sources.list_tags("https://example.com/demo.git")
        self.assertEqual(run.call_count, 3)


class GitHubIssuesTest(unittest.TestCase):
    """gh の呼び出し。"""

    def _run(self, answer, action, returncode=0):
        completed = subprocess.CompletedProcess([], returncode, json.dumps(answer), "HTTP 403")
        with mock.patch.object(checker.subprocess, "run", return_value=completed) as run:
            value = action(checker.GitHubIssues("owner/repository"))
        return value, run.call_args

    def test_find_selects_only_own_issues(self):
        body = f"{checker.STATE_MARK} {{}} -->"

        def issue(number, state="open", login=checker.ISSUE_AUTHOR, text=body, **extra):
            return {"number": number, "state": state, "user": {"login": login}, "body": text, **extra}

        pages = [
            [issue(9, login="someone"), issue(8, text="本文"), issue(6, text=None), issue(5, pull_request={}), issue(4, "closed")],
            [issue(2), issue(1)]]
        found, call = self._run(pages, lambda issues: issues.find())
        self.assertEqual((found.number, found.is_open), (2, True))
        self.assertEqual(call.args[0], [
            "gh", "api", "--method", "GET", "repos/owner/repository/issues?state=all&per_page=100", "--paginate", "--slurp"])
        self.assertEqual(self._run([[issue(3, "closed"), issue(4, "closed")]], lambda issues: issues.find())[0].number, 4)
        self.assertIsNone(self._run([[]], lambda issues: issues.find())[0])

    def test_create_comment_and_edit(self):
        _, call = self._run({}, lambda issues: issues.create("本文"))
        self.assertEqual(call.args[0], ["gh", "api", "--method", "POST", "repos/owner/repository/issues", "--input", "-"])
        self.assertEqual(json.loads(call.kwargs["input"]), {
            "title": "外部ライブラリの確認結果", "body": "本文", "labels": ["dependencies"], "assignees": ["owner"]})
        opened = checker.Issue(7, True, "")
        _, call = self._run({}, lambda issues: issues.comment(opened, "変化"))
        self.assertEqual(call.args[0][4], "repos/owner/repository/issues/7/comments")
        for is_open, expected in ((True, {"body": "本文"}), (False, {"body": "本文", "state": "closed"})):
            with self.subTest(is_open=is_open):
                _, call = self._run({}, lambda issues, state=is_open: issues.edit(opened, "本文", state))
                self.assertEqual(call.args[0][3:5], ["PATCH", "repos/owner/repository/issues/7"])
                self.assertEqual(json.loads(call.kwargs["input"]), expected)

    def test_error(self):
        with self.assertRaisesRegex(OSError, "HTTP 403"):
            self._run({}, lambda issues: issues.find(), returncode=1)


class ComponentListTest(unittest.TestCase):
    def test_workspace_list(self):
        text = (checker.WORKSPACE / checker.COMPONENT_LIST).read_text(encoding="utf-8")
        components = {component.name: component for component in checker.parse_components(text)}
        self.assertIn("cJSON", components)
        for component in components.values():
            for known in component.known:
                self.assertEqual(known.version, component.version, component.name)


if __name__ == "__main__":
    unittest.main()
