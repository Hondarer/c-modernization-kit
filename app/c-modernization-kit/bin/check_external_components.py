#!/usr/bin/env python3
"""取り込んだ外部の部品を、一覧 (external-components.toml) と照合し、新しい版と脆弱性を調べる。

使い方:
  check_external_components.py                          一覧とファイルを照合する (通信しない)
  check_external_components.py --online                 新しい版と脆弱性を調べて表示する
  check_external_components.py --online --update-issue  調べた結果を GitHub の Issue に反映する

終了コード:
  0  一覧とファイルが合っている。または、確認が終わった (見つかった更新の有無は問わない)
  1  一覧とファイルが合わない。すべての部品を調べられない。または、Issue を更新できない
  2  一覧の書き方、または引数が誤っている

--update-issue は、環境変数 GITHUB_REPOSITORY (所有者/リポジトリ) の Issue を gh で更新する。
詳細は app/c-modernization-kit/docs/external-components.md を参照。
"""

from __future__ import annotations

import argparse
import hashlib
import http.client
import io
import json
import os
import re
import subprocess
import sys
import tarfile
import time
import tomllib
import urllib.request
import zlib
from collections.abc import Callable
from dataclasses import dataclass, field
from pathlib import Path, PurePosixPath
from typing import Any

WORKSPACE = Path(__file__).resolve().parents[3]
COMPONENT_LIST = Path("app/c-modernization-kit/external-components.toml")

ISSUE_TITLE = "外部ライブラリの確認結果"
ISSUE_LABEL = "dependencies"
ISSUE_AUTHOR = "github-actions[bot]"
STATE_MARK = "<!-- external-components-state:"

ATTEMPTS = 3
RETRY_WAIT_SECONDS = 5
HTTP_TIMEOUT_SECONDS = 30
COMMAND_TIMEOUT_SECONDS = 60

VERSION_PATTERN = re.compile(r"[0-9]+(?:\.[0-9]+){1,3}")
# HTML のコメントを閉じる "-->" や Markdown の記号を含まない形だけを認める。
ADVISORY_PATTERN = re.compile(r"[A-Z]+(?:-[A-Za-z0-9]+)+")
NAME_PATTERN = re.compile(r"[A-Za-z0-9]+(?:[.-][A-Za-z0-9]+)*")
SHA256_PATTERN = re.compile(r"[0-9a-f]{64}")
DATE_PATTERN = re.compile(r"[0-9]{4}-[0-9]{2}-[0-9]{2}")

LATEST_KEYS = {
    "git-tag": {"kind", "repository", "pattern"},
    "npm": {"kind", "package"},
    "nuget": {"kind", "package"},
}
ADVISORY_SOURCES = {"osv", "openssl"}
KNOWN_STATUSES = {"not-affected", "waiting"}


class ListError(Exception):
    """一覧の書き方の誤り。"""


class LookupFailure(Exception):
    """照会の失敗。ほかの部品の確認は続ける。"""


# 応答の形が想定と違う場合と、書庫が壊れている場合も、照会の失敗として扱う。
LOOKUP_ERRORS = (LookupFailure, ValueError, KeyError, TypeError, AttributeError, EOFError, tarfile.TarError, zlib.error)


# ---------------------------------------------------------------------------
# 一覧の読み込み
# ---------------------------------------------------------------------------


@dataclass(frozen=True)
class ComponentFile:
    """取り込んだファイルと、その確かめ方。"""

    path: str
    sha256: str | None
    contains: str | None


@dataclass(frozen=True)
class KnownAdvisory:
    """判断済みの脆弱性。"""

    ids: tuple[str, ...]
    version: str
    status: str


@dataclass(frozen=True)
class Component:
    """取り込んだ部品。"""

    name: str
    version: str
    source: str
    latest: dict[str, str]
    advisories: tuple[str, ...]
    files: tuple[ComponentFile, ...]
    known: tuple[KnownAdvisory, ...]


def _check_keys(where: str, table: Any, required: set[str], optional: set[str] = frozenset()) -> None:
    if not isinstance(table, dict):
        raise ListError(f"{where} must be a table.")
    missing = required - table.keys()
    if missing:
        raise ListError(f"{where} does not have {', '.join(sorted(missing))}.")
    unknown = table.keys() - required - optional
    if unknown:
        raise ListError(f"{where} has unknown keys: {', '.join(sorted(unknown))}.")


def _string(where: str, value: Any, pattern: re.Pattern[str] | None = None, allow_empty: bool = False) -> str:
    if not isinstance(value, str) or (not value and not allow_empty):
        raise ListError(f"{where} must be a non-empty string.")
    if pattern is not None and not pattern.fullmatch(value):
        raise ListError(f'{where} has an invalid value "{value}".')
    return value


def _strings(where: str, value: Any, pattern: re.Pattern[str] | None = None, allow_empty: bool = False) -> tuple[str, ...]:
    if not isinstance(value, list) or (not value and not allow_empty):
        raise ListError(f"{where} must be a non-empty array.")
    return tuple(_string(where, item, pattern) for item in value)


def _workspace_path(where: str, value: Any) -> str:
    path = _string(where, value)
    parts = PurePosixPath(path)
    if "\\" in path or ":" in path or parts.is_absolute() or ".." in parts.parts:
        raise ListError(f'{where} must be a path relative to the workspace: "{path}".')
    return path


def _parse_latest(where: str, table: Any) -> dict[str, str]:
    kind = table.get("kind") if isinstance(table, dict) else None
    if kind not in LATEST_KEYS:
        raise ListError(f"{where} must have kind: {', '.join(sorted(LATEST_KEYS))}.")
    _check_keys(where, table, LATEST_KEYS[kind])
    for key, value in table.items():
        _string(f"{where}.{key}", value)
    if kind == "git-tag":
        if not table["repository"].startswith("https://"):
            raise ListError(f"{where}.repository must start with https://.")
        try:
            groups = re.compile(table["pattern"]).groups
        except re.error as error:
            raise ListError(f"{where}.pattern is not a regular expression: {error}.") from error
        if groups != 1:
            raise ListError(f"{where}.pattern must have one group for the version.")
    else:
        _string(f"{where}.package", table["package"], NAME_PATTERN)
    return dict(table)


def _parse_file(where: str, table: Any, version: str) -> ComponentFile:
    _check_keys(where, table, {"path"}, {"sha256", "contains"})
    if ("sha256" in table) == ("contains" in table):
        raise ListError(f"{where} must have either sha256 or contains.")
    path = _workspace_path(f"{where}.path", table["path"])
    if "sha256" in table:
        return ComponentFile(path, _string(f"{where}.sha256", table["sha256"], SHA256_PATTERN), None)
    contains = _string(f"{where}.contains", table["contains"])
    if version not in contains:
        raise ListError(f"{where}.contains does not have the version {version}.")
    return ComponentFile(path, None, contains)


def _parse_known(where: str, table: Any) -> KnownAdvisory:
    _check_keys(where, table, {"ids", "version", "status", "reason", "checked"})
    if table["status"] not in KNOWN_STATUSES:
        raise ListError(f"{where}.status must be one of: {', '.join(sorted(KNOWN_STATUSES))}.")
    _string(f"{where}.reason", table["reason"])
    _string(f"{where}.checked", table["checked"], DATE_PATTERN)
    return KnownAdvisory(
        _strings(f"{where}.ids", table["ids"], ADVISORY_PATTERN),
        _string(f"{where}.version", table["version"], VERSION_PATTERN),
        table["status"],
    )


def _tables(where: str, value: Any, allow_empty: bool) -> list[Any]:
    if not isinstance(value, list) or (not value and not allow_empty):
        raise ListError(f"{where} must be a non-empty array of tables.")
    return value


def parse_components(text: str) -> list[Component]:
    """一覧の内容を読み、書き方を確かめる。"""
    try:
        document = tomllib.loads(text)
    except tomllib.TOMLDecodeError as error:
        raise ListError(str(error)) from error
    _check_keys("The list", document, {"component"})
    components: list[Component] = []
    for index, table in enumerate(_tables("component", document["component"], False), start=1):
        where = f"component {index}"
        _check_keys(
            where,
            table,
            {"name", "version", "source", "modified", "used_by", "latest", "advisories", "files"},
            {"known"},
        )
        name = _string(f"{where}.name", table["name"], NAME_PATTERN)
        if any(component.name == name for component in components):
            raise ListError(f"{name} is listed more than once.")
        version = _string(f"{name}.version", table["version"], VERSION_PATTERN)
        source = _string(f"{name}.source", table["source"], re.compile(r"https://[^\s()<>|]+"))
        _string(f"{name}.modified", table["modified"], allow_empty=True)
        _strings(f"{name}.used_by", table["used_by"], allow_empty=True)
        advisories = _strings(f"{name}.advisories", table["advisories"])
        if not ADVISORY_SOURCES.issuperset(advisories):
            raise ListError(f"{name}.advisories must be from: {', '.join(sorted(ADVISORY_SOURCES))}.")
        files = _tables(f"{name}.files", table["files"], False)
        known = _tables(f"{name}.known", table.get("known", []), True)
        components.append(
            Component(
                name,
                version,
                source,
                _parse_latest(f"{name}.latest", table["latest"]),
                advisories,
                tuple(_parse_file(f"{name}.files", item, version) for item in files),
                tuple(_parse_known(f"{name}.known", item) for item in known),
            )
        )
    return components


# ---------------------------------------------------------------------------
# 一覧とファイルの照合
# ---------------------------------------------------------------------------


def _check_file(root: Path, component: Component, item: ComponentFile) -> str | None:
    path = root / item.path
    if not path.is_file():
        return f"{component.name}: {item.path} does not exist."
    if item.sha256 is not None:
        actual = hashlib.sha256(path.read_bytes()).hexdigest()
        if actual != item.sha256:
            return f"{component.name}: {item.path} has SHA-256 {actual}, expected {item.sha256}."
        return None
    # コメントに書いた版の例と区別するため、行の全体を比べる。
    lines = path.read_text(encoding="utf-8").splitlines()
    if item.contains not in (line.strip() for line in lines):
        return f'{component.name}: {item.path} does not contain "{item.contains}".'
    return None


def _find_unlisted_packages(root: Path, components: list[Component]) -> list[str]:
    listed = {item.path: component.name for component in components for item in component.files}
    owners = {str(PurePosixPath(path).parent): name for path, name in listed.items()}
    errors: list[str] = []
    for path in sorted(root.glob("app/*/packages/*")):
        relative = path.relative_to(root).as_posix()
        if path.name == "README.md" or path.name.startswith(".") or relative in listed:
            continue
        owner = owners.get(str(PurePosixPath(relative).parent), path.parents[1].name)
        errors.append(f"{owner}: {relative} is not listed. Update {COMPONENT_LIST.name}.")
    return errors


def verify_components(root: Path, components: list[Component]) -> list[str]:
    """一覧とリポジトリのファイルを照合し、合わない点を返す。"""
    errors = _find_unlisted_packages(root, components)
    for component in components:
        for item in component.files:
            error = _check_file(root, component, item)
            if error is not None:
                errors.append(error)
        for known in component.known:
            if known.version != component.version:
                errors.append(
                    f"{component.name}: known advisories were checked for {known.version}, "
                    f"not {component.version}. Review them again."
                )
    return errors


# ---------------------------------------------------------------------------
# 版と脆弱性の判定 (通信しない)
# ---------------------------------------------------------------------------


def version_key(version: str) -> tuple[int, ...]:
    """版を、大小を比べられる値にする。1.4 と 1.4.0 は同じとみなす。"""
    numbers = [int(part) for part in version.split(".")]
    while numbers and numbers[-1] == 0:
        numbers.pop()
    return tuple(numbers)


def require_version(value: Any) -> str:
    """取得した版が、決めた形に合うことを確かめる。"""
    if not isinstance(value, str) or not VERSION_PATTERN.fullmatch(value):
        raise LookupFailure("an unexpected version was returned")
    return value


def parse_tags(output: str, pattern: str) -> dict[str, str]:
    """git ls-remote --tags の出力から、版とコミットの対応を作る。"""
    versions: dict[str, str] = {}
    for line in output.splitlines():
        commit, _, reference = line.partition("\t")
        tag = reference.removeprefix("refs/tags/")
        # 注釈付きのタグは、"^{}" の行が指すコミットを使う。
        # see: https://git-scm.com/docs/git-ls-remote
        peeled = tag.endswith("^{}")
        match = re.fullmatch(pattern, tag.removesuffix("^{}"))
        if match is None or not VERSION_PATTERN.fullmatch(match[1]):
            continue
        if peeled or match[1] not in versions:
            versions[match[1]] = commit
    if not versions:
        raise LookupFailure("no version tags were found")
    return versions


def newest_stable_version(versions: list[Any]) -> str:
    """プレリリースを除いた、最も新しい版を返す。"""
    stable = [item for item in versions if isinstance(item, str) and VERSION_PATTERN.fullmatch(item)]
    if not stable:
        raise LookupFailure("no stable versions were found")
    return max(stable, key=version_key)


def advisory_identifiers(entry: dict[str, Any]) -> tuple[str, ...]:
    """OSV の 1 件の番号を返す。先頭が表示に使う番号で、CVE を優先する。"""
    identifiers = [entry.get("id"), *entry.get("aliases", [])]
    if not all(isinstance(item, str) and ADVISORY_PATTERN.fullmatch(item) for item in identifiers):
        raise LookupFailure("an unexpected advisory identifier was returned")
    return tuple(sorted(identifiers, key=lambda item: (not item.startswith("CVE-"), item)))


def _range_bound(affected_range: dict[str, Any], key: str) -> tuple[int, ...] | None:
    """範囲の端の版を返す。1.0.2zk のように文字が付く古い系列の版は、比べられないため None を返す。"""
    match = re.match(r"([0-9]+(?:\.[0-9]+)*)([A-Za-z])?", affected_range[key])
    if match is not None and match[2] is None:
        return version_key(match[1])
    if affected_range.get("versionType") == "semver":
        raise LookupFailure("an unexpected version range was returned")
    return None


def is_affected(version: str, affected_range: dict[str, Any]) -> bool:
    """CVE の JSON にある版の範囲に、指定した版が入るかを返す。

    see: https://github.com/CVEProject/cve-schema/blob/main/schema/docs/versions.md
    """
    if affected_range.get("status") != "affected":
        return False
    current = version_key(version)
    start = _range_bound(affected_range, "version")
    if start is None:
        return False
    for key in ("lessThan", "lessThanOrEqual"):
        if key not in affected_range:
            continue
        if affected_range[key] == "*":
            return start <= current
        end = _range_bound(affected_range, key)
        if end is None:
            return False
        return start <= current < end or (key == "lessThanOrEqual" and current == end)
    return start == current


def openssl_advisories(version: str, records: list[dict[str, Any]]) -> list[tuple[str, ...]]:
    """OpenSSL の配布元の一覧から、指定した版に当てはまる脆弱性の番号を返す。"""
    found: list[tuple[str, ...]] = []
    checked = 0
    for record in records:
        # secjson には、脆弱性ではないファイル (statements.json) もある。
        if "containers" not in record:
            continue
        checked += 1
        products = record["containers"]["cna"].get("affected", [])
        if any(is_affected(version, item) for product in products for item in product.get("versions", [])):
            found.append(advisory_identifiers({"id": record["cveMetadata"]["cveId"]}))
    if checked == 0:
        raise LookupFailure("no OpenSSL advisories were found")
    return found


# ---------------------------------------------------------------------------
# 通信
# ---------------------------------------------------------------------------


class OnlineSources:
    """配布元と OSV への照会。どれも認証なしで読める公開の情報である。"""

    OPENSSL_METADATA_URL = "https://codeload.github.com/openssl/release-metadata/tar.gz/refs/heads/main"

    def __init__(self) -> None:
        self._tags: dict[tuple[str, str], dict[str, str]] = {}
        self._openssl_records: list[dict[str, Any]] | None = None

    @staticmethod
    def _retry(action: Callable[[], Any]) -> Any:
        for attempt in range(1, ATTEMPTS + 1):
            try:
                return action()
            except (OSError, http.client.HTTPException, subprocess.SubprocessError) as error:
                if attempt == ATTEMPTS:
                    raise LookupFailure(f"{type(error).__name__}: {error}") from error
                time.sleep(RETRY_WAIT_SECONDS)
        raise AssertionError("unreachable")

    def fetch(self, url: str, payload: dict[str, Any] | None = None) -> bytes:
        """URL の内容を返す。payload があれば JSON として送る。"""

        def action() -> bytes:
            headers = {"User-Agent": "external-component-check", "Content-Type": "application/json"}
            body = None if payload is None else json.dumps(payload).encode("utf-8")
            request = urllib.request.Request(url, data=body, headers=headers)
            with urllib.request.urlopen(request, timeout=HTTP_TIMEOUT_SECONDS) as response:
                return response.read()

        return self._retry(action)

    def list_tags(self, repository: str) -> str:
        """git ls-remote --tags の出力を返す。"""

        def action() -> str:
            return subprocess.run(
                ["git", "ls-remote", "--tags", repository],
                stdin=subprocess.DEVNULL,
                capture_output=True,
                encoding="utf-8",
                check=True,
                timeout=COMMAND_TIMEOUT_SECONDS,
                env={**os.environ, "GIT_TERMINAL_PROMPT": "0"},
            ).stdout

        return self._retry(action)

    def _versions(self, component: Component) -> dict[str, str]:
        key = (component.latest["repository"], component.latest["pattern"])
        if key not in self._tags:
            self._tags[key] = parse_tags(self.list_tags(key[0]), key[1])
        return self._tags[key]

    def latest_version(self, component: Component) -> str:
        """配布元の最新の正式版を返す。"""
        kind = component.latest["kind"]
        if kind == "git-tag":
            return newest_stable_version(list(self._versions(component)))
        package = component.latest["package"]
        if kind == "npm":
            return require_version(json.loads(self.fetch(f"https://registry.npmjs.org/{package}/latest"))["version"])
        # see: https://learn.microsoft.com/en-us/nuget/api/package-base-address-resource
        index = json.loads(self.fetch(f"https://api.nuget.org/v3-flatcontainer/{package.lower()}/index.json"))
        return newest_stable_version(index["versions"])

    def _osv_query(self, component: Component) -> dict[str, Any]:
        kind = component.latest["kind"]
        if kind == "git-tag":
            commit = self._versions(component).get(component.version)
            if commit is None:
                raise LookupFailure(f"the tag for {component.version} was not found")
            return {"commit": commit}
        ecosystem = {"npm": "npm", "nuget": "NuGet"}[kind]
        return {"version": component.version, "package": {"name": component.latest["package"], "ecosystem": ecosystem}}

    def _osv_advisories(self, component: Component) -> list[tuple[str, ...]]:
        # see: https://google.github.io/osv.dev/post-v1-query/
        query = self._osv_query(component)
        found: list[tuple[str, ...]] = []
        while True:
            answer = json.loads(self.fetch("https://api.osv.dev/v1/query", query))
            found.extend(advisory_identifiers(entry) for entry in answer.get("vulns", []))
            token = answer.get("next_page_token")
            if not token:
                return found
            query = {**query, "page_token": token}

    def _openssl_advisories(self, component: Component) -> list[tuple[str, ...]]:
        if self._openssl_records is None:
            records: list[dict[str, Any]] = []
            with tarfile.open(fileobj=io.BytesIO(self.fetch(self.OPENSSL_METADATA_URL))) as archive:
                for member in archive:
                    if member.isfile() and re.fullmatch(r"[^/]+/secjson/[^/]+\.json", member.name):
                        records.append(json.loads(archive.extractfile(member).read()))
            self._openssl_records = records
        return openssl_advisories(component.version, self._openssl_records)

    def advisories(self, component: Component, source: str) -> list[tuple[str, ...]]:
        """部品の版に当てはまる脆弱性の番号を返す。1 件ごとに、同じ脆弱性の番号をまとめる。"""
        return self._osv_advisories(component) if source == "osv" else self._openssl_advisories(component)


# ---------------------------------------------------------------------------
# 結果のまとめ (通信しない)
# ---------------------------------------------------------------------------

# 結果の種類。値は、Issue の本文に残す JSON のキーになる。
UPDATES = "updates"  # 部品、いまの版、新しい版
UNREVIEWED = "unreviewed"  # 部品、いまの版、脆弱性の番号
WAITING = "waiting"  # 部品、いまの版、脆弱性の番号
FAILED = "failed"  # 部品、いまの版、確かめられなかった内容 (UPDATES または "advisories")
ADVISORIES = "advisories"
RESULT_KINDS = {UPDATES: 3, UNREVIEWED: 3, WAITING: 3, FAILED: 3}

Row = tuple[str, ...]
Result = dict[str, list[Row]]


def empty_result() -> Result:
    """知らせることがない結果を返す。"""
    return {kind: [] for kind in RESULT_KINDS}


@dataclass
class Report:
    """確認の結果と、ジョブのログに出す内容。"""

    result: Result = field(default_factory=empty_result)
    messages: list[str] = field(default_factory=list)
    all_failed: bool = False


def _known_status(component: Component, identifiers: tuple[str, ...]) -> str | None:
    for known in component.known:
        # 判断は、書いた版だけに有効とする。
        if known.version == component.version and not set(known.ids).isdisjoint(identifiers):
            return known.status
    return None


def _previous_values(previous: Result, kinds: tuple[str, ...], component: Component) -> list[str]:
    return [row[2] for kind in kinds for row in previous[kind] if row[:2] == (component.name, component.version)]


def _check_component(component: Component, sources: Any, previous: Result, report: Report) -> bool:
    """1 つの部品を確かめる。1 つでも照会できれば True を返す。"""
    name, version = component.name, component.version
    succeeded = False
    try:
        latest = sources.latest_version(component)
        succeeded = True
    except LOOKUP_ERRORS as error:
        report.messages.append(f"WARNING: {name}: the latest version could not be checked ({error}).")
        report.result[FAILED].append((name, version, UPDATES))
        latest = max([version, *_previous_values(previous, (UPDATES,), component)], key=version_key)
    if version_key(latest) > version_key(version):
        report.result[UPDATES].append((name, version, latest))

    found: set[tuple[str, ...]] = set()
    advisory_failed = False
    for source in component.advisories:
        try:
            found.update(sources.advisories(component, source))
            succeeded = True
        except LOOKUP_ERRORS as error:
            report.messages.append(f"WARNING: {name}: advisories could not be checked in {source} ({error}).")
            advisory_failed = True
    if advisory_failed:
        report.result[FAILED].append((name, version, ADVISORIES))
        found.update((item,) for item in _previous_values(previous, (UNREVIEWED, WAITING), component))

    shown = {UNREVIEWED: set(), WAITING: set(), "not-affected": set()}
    for identifiers in found:
        status = _known_status(component, identifiers)
        shown[UNREVIEWED if status is None else status].add(identifiers[0])
    for kind in (UNREVIEWED, WAITING):
        report.result[kind].extend((name, version, item) for item in sorted(shown[kind]))
    counts = ", ".join(f"{kind} {len(items)}" for kind, items in shown.items())
    report.messages.append(f"{name} {version}: latest {latest}, advisories: {counts}")
    return succeeded


def check_online(components: list[Component], sources: Any, previous: Result) -> Report:
    """すべての部品の新しい版と脆弱性を調べる。照会できない部品は、前回の結果を残す。"""
    report = Report()
    succeeded = [_check_component(component, sources, previous, report) for component in components]
    report.all_failed = not any(succeeded)
    return report


# ---------------------------------------------------------------------------
# Issue の本文 (通信しない)
# ---------------------------------------------------------------------------


def parse_state(body: str) -> Result | None:
    """Issue の本文に残した前回の結果を返す。読めなければ None を返す。"""
    match = re.search(re.escape(STATE_MARK) + r"(.*?)-->", body, re.DOTALL)
    if match is None:
        return None
    try:
        state = json.loads(match[1])
    except ValueError:
        return None
    if not isinstance(state, dict) or state.keys() != RESULT_KINDS.keys():
        return None
    result = empty_result()
    for kind, length in RESULT_KINDS.items():
        if not isinstance(state[kind], list):
            return None
        for row in state[kind]:
            if not isinstance(row, list) or len(row) != length or not all(isinstance(item, str) for item in row):
                return None
            result[kind].append(tuple(row))
        if kind == UPDATES and not all(VERSION_PATTERN.fullmatch(row[2]) for row in result[kind]):
            return None
        if kind in (UNREVIEWED, WAITING) and not all(ADVISORY_PATTERN.fullmatch(row[2]) for row in result[kind]):
            return None
    return result


def _advisory_link(identifier: str) -> str:
    if identifier.startswith("CVE-"):
        return f"[{identifier}](https://www.cve.org/CVERecord?id={identifier})"
    return f"[{identifier}](https://osv.dev/vulnerability/{identifier})"


FAILED_LABELS = {UPDATES: "新しい版", ADVISORIES: "脆弱性"}


def render_body(result: Result, components: list[Component]) -> str:
    """Issue の本文を作る。公開の情報だけを書く。"""
    sources = {component.name: component.source for component in components}
    sections = (
        (UPDATES, "新しい版", "新しい版", lambda value: value),
        (UNREVIEWED, "判断が必要な脆弱性", "脆弱性", _advisory_link),
        (WAITING, "修正版を待っている脆弱性", "脆弱性", _advisory_link),
        (FAILED, "確かめられなかった部品", "確かめられなかった内容", lambda value: FAILED_LABELS[value]),
    )
    lines: list[str] = []
    for kind, heading, column, show in sections:
        lines += [f"## {heading}", ""]
        if result[kind]:
            lines += [f"| 部品 | いまの版 | {column} |", "| --- | --- | --- |"]
            lines += [f"| [{name}]({sources[name]}) | {version} | {show(value)} |" for name, version, value in result[kind]]
        else:
            lines.append("なし")
        lines.append("")
    state = json.dumps(result, ensure_ascii=True, separators=(",", ":"))
    lines += [f"{STATE_MARK} {state} -->", ""]
    return "\n".join(lines)


def _describe(kind: str, row: Row) -> str:
    name, version, value = row
    if kind == UPDATES:
        return f"{name} {version} の新しい版 {value}"
    if kind == UNREVIEWED:
        return f"{name} {version} の判断が必要な脆弱性 {value}"
    if kind == WAITING:
        return f"{name} {version} の修正版を待っている脆弱性 {value}"
    return f"{name} {version} の{FAILED_LABELS.get(value, '内容')}を確かめられない"


def render_changes(previous: Result, result: Result) -> str:
    """前回から変わった点を、コメントの文章にする。"""
    lines = ["前回からの変化は次のとおりです。", ""]
    for label, before, after in (("追加", previous, result), ("解消", result, previous)):
        for kind in RESULT_KINDS:
            lines += [f"- {label}: {_describe(kind, row)}" for row in after[kind] if row not in before[kind]]
    if result == empty_result():
        lines += ["", "知らせる項目がなくなったため、この Issue を閉じます。"]
    return "\n".join(lines) + "\n"


# ---------------------------------------------------------------------------
# Issue の更新
# ---------------------------------------------------------------------------


@dataclass(frozen=True)
class Issue:
    """この仕組みが作った Issue。"""

    number: int
    is_open: bool
    body: str


class GitHubIssues:
    """gh による Issue の読み書き。"""

    def __init__(self, repository: str) -> None:
        self._repository = repository

    def _call(self, method: str, path: str, payload: dict[str, Any] | None = None, *options: str) -> Any:
        command = ["gh", "api", "--method", method, f"repos/{self._repository}/{path}", *options]
        if payload is not None:
            command += ["--input", "-"]
        completed = subprocess.run(
            command,
            input="" if payload is None else json.dumps(payload),
            capture_output=True,
            encoding="utf-8",
            check=False,
            timeout=COMMAND_TIMEOUT_SECONDS,
        )
        if completed.returncode != 0:
            raise OSError(f"gh api {method} {path} failed: {completed.stderr.strip()}")
        return json.loads(completed.stdout)

    def find(self) -> Issue | None:
        """この仕組みが作った Issue を返す。複数あれば、開いているもの、新しいものの順に選ぶ。"""
        # --slurp は、ページごとの配列を 1 つの配列にまとめる。
        # see: https://cli.github.com/manual/gh_api
        pages = self._call("GET", "issues?state=all&per_page=100", None, "--paginate", "--slurp")
        issues = [
            Issue(item["number"], item["state"] == "open", item["body"])
            for page in pages
            for item in page
            if "pull_request" not in item
            and item["user"]["login"] == ISSUE_AUTHOR
            and STATE_MARK in (item["body"] or "")
        ]
        return max(issues, key=lambda issue: (issue.is_open, issue.number), default=None)

    def create(self, body: str) -> None:
        """Issue を作る。"""
        self._call(
            "POST",
            "issues",
            {
                "title": ISSUE_TITLE,
                "body": body,
                "labels": [ISSUE_LABEL],
                "assignees": [self._repository.partition("/")[0]],
            },
        )

    def comment(self, issue: Issue, text: str) -> None:
        """Issue にコメントを加える。"""
        self._call("POST", f"issues/{issue.number}/comments", {"body": text})

    def edit(self, issue: Issue, body: str, is_open: bool) -> None:
        """Issue の本文と、開閉の状態を変える。"""
        payload = {"body": body}
        if is_open != issue.is_open:
            payload["state"] = "open" if is_open else "closed"
        self._call("PATCH", f"issues/{issue.number}", payload)


def update_issue(issues: Any, issue: Issue | None, result: Result, components: list[Component]) -> str:
    """結果を Issue に反映し、行ったことを返す。"""
    has_items = result != empty_result()
    body = render_body(result, components)
    if issue is None:
        if not has_items:
            return "There is nothing to report."
        issues.create(body)
        return "Created the issue."

    state = parse_state(issue.body)
    previous = empty_result() if state is None else state
    if state == result and (has_items or not issue.is_open):
        return f"Issue #{issue.number} is up to date."
    if not has_items and not issue.is_open:
        issues.edit(issue, body, False)
        return f"Updated the body of closed issue #{issue.number}."
    # 本文に今回の結果を残す前にコメントする。逆の順では、コメントに失敗したときに、
    # 次の実行が「前回と同じ」と判断し、変化を知らせられない。
    issues.comment(issue, render_changes(previous, result))
    issues.edit(issue, body, has_items)
    return f"Updated issue #{issue.number}."


# ---------------------------------------------------------------------------
# コマンドの入口
# ---------------------------------------------------------------------------


def run_online(components: list[Component], sources: Any, issues: Any | None) -> int:
    """新しい版と脆弱性を調べ、issues があれば結果を反映する。"""
    issue = None if issues is None else issues.find()
    previous = None if issue is None else parse_state(issue.body)
    report = check_online(components, sources, previous or empty_result())
    for message in report.messages:
        print(message)
    for kind, rows in report.result.items():
        for row in rows:
            print(f"{kind}: {' '.join(row)}")
    if issues is not None:
        print(update_issue(issues, issue, report.result, components))
    if report.all_failed:
        print("ERROR: No components could be checked.", file=sys.stderr)
        return 1
    return 0


def main(argv: list[str] | None = None, root: Path = WORKSPACE) -> int:
    """コマンドの入口。"""
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, "reconfigure"):
            stream.reconfigure(encoding="utf-8")
    parser = argparse.ArgumentParser(description="取り込んだ外部の部品を、一覧と照合します。")
    parser.add_argument("--online", action="store_true", help="新しい版と脆弱性を、配布元と OSV で調べる")
    parser.add_argument("--update-issue", action="store_true", help="調べた結果を GitHub の Issue に反映する")
    arguments = parser.parse_args(argv)
    if arguments.update_issue and not arguments.online:
        parser.error("--update-issue requires --online")
    repository = os.environ.get("GITHUB_REPOSITORY", "")
    if arguments.update_issue and not re.fullmatch(r"[\w.-]+/[\w.-]+", repository):
        parser.error("--update-issue requires GITHUB_REPOSITORY (owner/repository)")

    try:
        components = parse_components((root / COMPONENT_LIST).read_text(encoding="utf-8"))
    except (ListError, OSError, UnicodeDecodeError) as error:
        print(f"ERROR: {COMPONENT_LIST}: {error}", file=sys.stderr)
        return 2

    if arguments.online:
        try:
            return run_online(components, OnlineSources(), GitHubIssues(repository) if arguments.update_issue else None)
        except (OSError, subprocess.SubprocessError, ValueError, KeyError, TypeError) as error:
            print(f"ERROR: The issue could not be updated: {error}", file=sys.stderr)
            return 1

    errors = verify_components(root, components)
    for error in errors:
        print(f"ERROR: {error}", file=sys.stderr)
    if errors:
        return 1
    print(f"OK: {len(components)} components match {COMPONENT_LIST.name}.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
