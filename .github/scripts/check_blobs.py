#!/usr/bin/env python3
# SPDX-FileCopyrightText: Copyright (c) 2026 Infineon Technologies AG,
# SPDX-FileCopyrightText: or an affiliate of Infineon Technologies AG. All rights reserved.
#
# SPDX-License-Identifier: Apache-2.0
"""Check the blob declarations in zephyr/module.yml.

Three rules are enforced:

  1. Every blob must be hosted under an Infineon GitHub organisation, and
     github.com urls must use the /raw/ form so they serve the file itself
     rather than an HTML page. A few entries predate the organisation rule
     and are listed in HOST_EXCEPTIONS; nothing new may be added to that list.

  2. Every blob a pull request adds or changes must reference its content by
     git commit hash. Tags and branches move, so the bytes behind the url can
     change under us. Most existing entries still point at release tags, so
     this rule only applies to what a pull request touches. Changes are found
     by comparing head against its merge base with base, so blobs changed on
     the base branch after the pull request branched off are not counted.

  3. Every blob a pull request adds or changes must carry SPDX license data
     for the SBOM. Blobs cannot hold in-file SPDX tags, so the data lives in
     REUSE.toml (REUSE Specification 3.3). The blob must be covered by an
     annotation that gives both a license identifier and copyright text, the
     full text of each license must be under LICENSES/, and the blob's
     license-path must point at that text.

Usage:
    check_blobs.py <base-ref> <head-ref>   # check a pull request
    check_blobs.py                         # check the working tree only
"""

import os
import posixpath
import re
import subprocess
import sys
import tomllib
from urllib.parse import urlsplit

import yaml

MODULE_YML = "zephyr/module.yml"
REUSE_TOML = "REUSE.toml"
LICENSES_DIR = "LICENSES"

# Blob paths in MODULE_YML are relative to this directory.
BLOBS_DIR = "zephyr/blobs"

# REUSE.toml annotation keys. They are built from parts so license scanners
# do not read these lines as license tags for this file.
TAG_PREFIX = "SPDX-"
LICENSE_KEY = TAG_PREFIX + "License-Identifier"
COPYRIGHT_KEY = TAG_PREFIX + "FileCopyrightText"

# Words in an SPDX license expression that are not license ids.
SPDX_OPERATORS = {"AND", "OR", "WITH"}

# GitHub organisations the blobs may be hosted under, lower case.
ALLOWED_ORGS = {"infineon"}

# Hosts that serve GitHub content. The accepted url forms are:
# https://github.com/<owner>/<repo>/raw/<ref>/<path>
# https://raw.githubusercontent.com/<owner>/<repo>/<ref>/<path>
GITHUB_HOSTS = {"github.com", "www.github.com"}
ALLOWED_HOSTS = GITHUB_HOSTS | {"raw.githubusercontent.com"}

# Blob paths allowed to sit outside ALLOWED_ORGS because they were added
# before rule 1 existed. Do not grow this list.
HOST_EXCEPTIONS = {
    "flashloader/TARGET_CYW920829M2EVK-02/CYW208xx_SMIF_64K.FLM",
}

COMMIT_RE = re.compile(r"\A[0-9a-f]{40}\Z")
SHA256_RE = re.compile(r"\A[0-9a-f]{64}\Z")


def git(*args):
    return subprocess.run(
        ["git", *args], check=True, capture_output=True, text=True
    ).stdout


def read_file(ref, path):
    """Return the text of path at ref, or on disk if ref is None.

    Returns None if the file does not exist.
    """
    if ref is None:
        try:
            with open(path) as f:
                return f.read()
        except FileNotFoundError:
            return None

    result = subprocess.run(
        ["git", "show", f"{ref}:{path}"], capture_output=True, text=True
    )
    if result.returncode != 0:
        return None
    return result.stdout


def file_exists(ref, path):
    if ref is None:
        return os.path.isfile(path)
    result = subprocess.run(
        ["git", "cat-file", "-e", f"{ref}:{path}"], capture_output=True
    )
    return result.returncode == 0


def load_blobs(ref):
    """Return {path: blob} from MODULE_YML at ref, or from disk if ref is None."""
    text = read_file(ref, MODULE_YML)
    if text is None:
        raise SystemExit(f"ERROR: {MODULE_YML} not found")

    doc = yaml.safe_load(text) or {}
    blobs = doc.get("blobs") or []
    return {b.get("path"): b for b in blobs if isinstance(b, dict)}


def split_url(url):
    """Return (host, owner, ref) for a GitHub content url, ref may be None."""
    parts = urlsplit(url)
    segments = [s for s in parts.path.split("/") if s]
    host = parts.netloc.lower()

    owner = segments[0] if segments else None

    ref = None
    if host == "raw.githubusercontent.com":
        # <owner>/<repo>/<ref>/<path...>
        if len(segments) >= 3:
            ref = segments[2]
    elif len(segments) >= 4 and segments[2] == "raw":
        # <owner>/<repo>/raw/<ref>/<path...>, where <ref> is either a bare
        # name or the long refs/heads/<branch> and refs/tags/<tag> form.
        if segments[3] == "refs" and len(segments) >= 6:
            ref = "/".join(segments[3:6])
        else:
            ref = segments[3]

    return host, owner, ref


def check_host(path, blob, errors):
    url = blob.get("url")
    if not url:
        errors.append(f"{path}: no url")
        return

    host, owner, _ = split_url(url)

    if host not in ALLOWED_HOSTS:
        errors.append(f"{path}: url host {host!r} is not a GitHub host ({url})")
        return

    if host in GITHUB_HOSTS:
        segments = [s for s in urlsplit(url).path.split("/") if s]
        if len(segments) < 4 or segments[2] != "raw":
            errors.append(
                f"{path}: github.com urls must use the /<owner>/<repo>/raw/<ref>/ "
                f"form. Other forms such as /blob/ return an HTML page, not "
                f"the file: {url}"
            )

    if owner is None or owner.lower() not in ALLOWED_ORGS:
        errors.append(
            f"{path}: url is not under an Infineon organisation "
            f"(owner {owner!r}): {url}"
        )


def check_pinned(path, blob, errors):
    url = blob.get("url")
    if not url:
        errors.append(f"{path}: no url")
        return

    _, _, ref = split_url(url)

    if ref is None:
        errors.append(
            f"{path}: cannot tell which git ref the url points at, so it "
            f"cannot be pinned to a commit: {url}"
        )
    elif not COMMIT_RE.match(ref):
        errors.append(
            f"{path}: url points at {ref!r}, which is a tag or branch and can "
            f"move. Use the full 40 character commit hash instead: {url}"
        )

    sha256 = str(blob.get("sha256", ""))
    if not SHA256_RE.match(sha256):
        errors.append(
            f"{path}: sha256 must be 64 lower case hex characters, got {sha256!r}"
        )


def reuse_glob_to_re(pattern):
    """Translate a REUSE.toml path glob to a regex.

    Per the REUSE spec, * matches anything but /, ** matches anything
    including /, and a backslash escapes the next character.
    """
    out = []
    i = 0
    while i < len(pattern):
        c = pattern[i]
        if c == "\\" and i + 1 < len(pattern):
            out.append(re.escape(pattern[i + 1]))
            i += 2
        elif pattern.startswith("**", i):
            out.append(".*")
            i += 2
        elif c == "*":
            out.append("[^/]*")
            i += 1
        else:
            out.append(re.escape(c))
            i += 1
    return re.compile("".join(out) + r"\Z")


def load_reuse(ref):
    """Return the REUSE.toml annotations at ref as a list of (regexes, table).

    Returns None if there is no REUSE.toml.
    """
    text = read_file(ref, REUSE_TOML)
    if text is None:
        return None

    annotations = []
    for table in tomllib.loads(text).get("annotations", []):
        paths = table.get("path", [])
        if isinstance(paths, str):
            paths = [paths]
        annotations.append(([reuse_glob_to_re(p) for p in paths], table))
    return annotations


def find_annotation(annotations, path):
    """Return the annotation that applies to path, or None.

    When several annotations match, the last one wins (REUSE spec 3.3).
    """
    found = None
    for regexes, table in annotations:
        if any(r.match(path) for r in regexes):
            found = table
    return found


def license_ids(expression):
    """Return the license ids in an SPDX license expression."""
    words = re.findall(r"[A-Za-z0-9.+:-]+", expression)
    return [w for w in words if w not in SPDX_OPERATORS]


def check_license(path, blob, annotations, ref, errors):
    if annotations is None:
        errors.append(
            f"{path}: {REUSE_TOML} is missing, so the blob has no SPDX "
            f"license data for the SBOM"
        )
        return

    repo_path = f"{BLOBS_DIR}/{path}"
    table = find_annotation(annotations, repo_path)
    if table is None:
        errors.append(
            f"{path}: no {REUSE_TOML} annotation covers {repo_path}. Add one "
            f"with {LICENSE_KEY} and {COPYRIGHT_KEY}."
        )
        return

    expression = str(table.get(LICENSE_KEY, "")).strip()
    if not expression:
        errors.append(
            f"{path}: the {REUSE_TOML} annotation covering {repo_path} has "
            f"no {LICENSE_KEY}"
        )
    if not table.get(COPYRIGHT_KEY):
        errors.append(
            f"{path}: the {REUSE_TOML} annotation covering {repo_path} has "
            f"no {COPYRIGHT_KEY}"
        )
    if not expression:
        return

    ids = license_ids(expression)
    texts = [f"{LICENSES_DIR}/{i}.txt" for i in ids]
    for text in texts:
        if not file_exists(ref, text):
            errors.append(
                f"{path}: license {expression!r} needs its full text at "
                f"{text}, which does not exist"
            )

    license_path = blob.get("license-path")
    if not license_path:
        errors.append(f"{path}: no license-path")
        return

    license_path = posixpath.normpath(license_path)
    if license_path not in texts:
        errors.append(
            f"{path}: license-path {license_path!r} does not match the "
            f"{REUSE_TOML} license {expression!r}. Point it at one of: "
            f"{', '.join(texts)}"
        )


def main(argv):
    if len(argv) == 3:
        base, head = argv[1], argv[2]
    elif len(argv) == 1:
        base, head = None, None
    else:
        print(__doc__, file=sys.stderr)
        return 2

    if base is not None:
        # The base ref given by a pull request event is the tip of the target
        # branch, which may have moved on since the pull request branched off.
        # Compare against the merge base so only the pull request's own
        # changes count as touched.
        base = git("merge-base", base, head).strip()

    head_blobs = load_blobs(head)
    base_blobs = load_blobs(base) if base is not None else {}

    errors = []

    # Rule 1 applies to every blob, so a bad host cannot slip in by editing an
    # entry the pull request does not otherwise touch.
    for path, blob in sorted(head_blobs.items()):
        if path in HOST_EXCEPTIONS:
            continue
        check_host(path, blob, errors)

    # Rules 2 and 3 apply to what changed, so there is nothing to do without
    # a base to compare against.
    touched = []
    if base is not None:
        touched = sorted(
            path for path, blob in head_blobs.items() if base_blobs.get(path) != blob
        )
        annotations = load_reuse(head) if touched else None
        for path in touched:
            check_pinned(path, head_blobs[path], errors)
            check_license(path, head_blobs[path], annotations, head, errors)

    print(f"{len(head_blobs)} blobs declared, {len(touched)} added or changed.")
    for path in touched:
        print(f"  {path}")

    if errors:
        print(f"\nERROR: {len(errors)} problem(s) found:", file=sys.stderr)
        for error in errors:
            print(f"  {error}", file=sys.stderr)
        return 1

    if base is None:
        print("OK: all blobs are hosted under Infineon.")
    else:
        print("OK: all blobs are hosted under Infineon, and every blob this "
              "change touches is pinned to a commit and has SPDX license data.")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
