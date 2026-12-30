#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Compare a live GitHub Pages codebook with a published GitHub release."""

import argparse
from hashlib import sha256
from html.parser import HTMLParser
from io import BytesIO
import json
import os
from pathlib import Path
import re
import sys
from time import monotonic, sleep
from urllib.error import HTTPError
from urllib.request import Request, urlopen
from zipfile import BadZipFile, ZipFile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from build_identity import COMMIT_FILE, COMMIT_META


REPO = "yongwhan/competitive-programming-library"
TAG = re.compile(r"v[0-9]+\.[0-9]+\.[0-9]+")
COMMIT = re.compile(r"[0-9a-f]{40}")
BOOKLETS = (
    "icpc-reference-a4.pdf", "icpc-reference-letter.pdf",
    "icpc-geometry-a4.pdf", "icpc-geometry-letter.pdf", "icpc-geometry-source.hpp",
)


class Codebook(HTMLParser):
    def __init__(self, html):
        super().__init__()
        self.commits = []
        self.links = set()
        self.feed(html)
        self.close()

    def handle_starttag(self, tag, attrs):
        fields = dict(attrs)
        if tag == "meta" and fields.get("name") == COMMIT_META:
            self.commits.append(fields.get("content"))
        if tag == "a":
            self.links.add(fields.get("href"))


def fetch(url, token=None):
    headers = {"Cache-Control": "no-cache", "User-Agent": "cp-library-release-verifier"}
    if token:
        headers["Authorization"] = f"Bearer {token}"
    with urlopen(Request(url, headers=headers), timeout=20) as response:
        return response.read()


def github(repo, path):
    try:
        return json.loads(fetch(f"https://api.github.com/repos/{repo}/{path}",
                                token=os.environ.get("GH_TOKEN")))
    except HTTPError as error:
        if error.code == 404:
            return None
        raise


def tag_commit(repo, tag, api):
    reference = api(repo, f"git/ref/tags/{tag}")
    if reference is None:
        return None
    target = reference["object"]
    for _ in range(8):
        if not COMMIT.fullmatch(target["sha"]):
            break
        if target["type"] == "commit":
            return target["sha"]
        if target["type"] != "tag":
            break
        annotated = api(repo, f"git/tags/{target['sha']}")
        if annotated is None:
            break
        target = annotated["object"]
    raise ValueError(f"{tag}: the Git tag does not resolve to a commit")


def asset_paths(tag):
    return {
        "cp-library.zip": f"cp-library-{tag}.zip",
        **{name: name for name in BOOKLETS},
        "icpc-source.hpp": "icpc-reference-source.hpp",
    }


def manifest(data, label):
    result = {}
    for line in data.decode("ascii").splitlines():
        entry = re.fullmatch(r"([0-9a-f]{64}) [ *](\S+)", line)
        if not entry or entry[2] in result:
            raise ValueError(f"{label}: invalid or duplicate SHA-256 entry {line!r}")
        result[entry[2]] = entry[1]
    return result


def read_live_identity(site, get):
    build = get(site + "downloads/build.txt").decode("ascii").splitlines()
    return build[0] if build else None


def wait_for_codebook(site, commit, seconds, get):
    deadline = monotonic() + seconds
    while True:
        try:
            build = read_live_identity(site, get)
            if build == commit:
                page = Codebook(get(site).decode("utf-8"))
                if page.commits == [commit]:
                    return page
                detail = f"codebook HTML identifies {page.commits}"
            else:
                detail = f"build.txt identifies {build or 'no commit'}"
        except (OSError, ValueError) as error:
            detail = str(error)
        remaining = deadline - monotonic()
        if remaining <= 0:
            raise ValueError(f"live codebook did not reach {commit}: {detail}")
        print(f"Waiting for {commit[:7]} ({detail})", flush=True)
        sleep(min(15, remaining))


def verify(repo, tag, deployment_commit=None, wait_seconds=0, *, api=github, get=fetch):
    commit = tag_commit(repo, tag, api)
    if deployment_commit is not None and commit != deployment_commit:
        print(f"Deployment {deployment_commit[:7]} has no matching {tag} tag. Skipping release comparison.")
        return
    if commit is None:
        raise ValueError(f"{tag}: Git tag not found")

    release = api(repo, f"releases/tags/{tag}")
    if release is None or release["draft"]:
        if deployment_commit is not None:
            print(f"{tag} is awaiting release publication. The publication event will run the comparison.")
            return
        raise ValueError(f"{tag}: published release not found")

    owner, name = repo.split("/")
    site = f"https://{owner.casefold()}.github.io/{name}/"
    released = f"https://github.com/{repo}/releases/download/{tag}/"
    paths = asset_paths(tag)
    missing = (set(paths.values()) | {"SHA256SUMS"}) - {asset["name"] for asset in release["assets"]}
    if missing:
        raise ValueError(f"{tag}: release is missing {', '.join(sorted(missing))}")
    page = wait_for_codebook(site, commit, wait_seconds, get)
    links = {"downloads/" + filename for filename in paths}
    if not links <= page.links:
        raise ValueError(f"live codebook is missing links: {', '.join(sorted(links - page.links))}")

    live_hashes = manifest(get(site + "downloads/SHA256SUMS"), "live manifest")
    release_hashes = manifest(get(released + "SHA256SUMS"), "release manifest")
    for live_name, release_name in paths.items():
        hosted = get(site + "downloads/" + live_name)
        tagged = get(released + release_name)
        digest = sha256(hosted).hexdigest()
        if hosted != tagged:
            raise ValueError(f"{live_name} differs from {tag}/{release_name}")
        if live_hashes.get(live_name) != digest or release_hashes.get(release_name) != digest:
            raise ValueError(f"{live_name}: SHA-256 differs from a published manifest")
        if live_name == "cp-library.zip":
            with ZipFile(BytesIO(hosted)) as library:
                version = library.read("VERSION.txt").decode("ascii").strip()
                packaged = library.read(COMMIT_FILE).decode("ascii").strip()
                if ("v" + version, packaged) != (tag, commit):
                    raise ValueError(f"{live_name}: expected {tag} at {commit}, got v{version} at {packaged}")
        print(f"{live_name} matches {release_name} ({digest})", flush=True)

    wait_for_codebook(site, commit, 0, get)
    print(f"Live codebook at {commit} matches all {len(paths)} assets from {tag}.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("tag", type=str)
    parser.add_argument("--repo", default=REPO, help="owner/repository")
    parser.add_argument("--deployment-commit", help="expected Pages build, enabling the deployment trigger")
    parser.add_argument("--wait-seconds", type=int, default=0, help="time allowed for the codebook to go live")
    args = parser.parse_args()
    if not TAG.fullmatch(args.tag):
        parser.error("tag must have the form vMAJOR.MINOR.PATCH")
    if not re.fullmatch(r"[A-Za-z0-9-]+/[A-Za-z0-9_.-]+", args.repo):
        parser.error("--repo must have the form owner/repository")
    if args.deployment_commit is not None and not COMMIT.fullmatch(args.deployment_commit):
        parser.error("--deployment-commit must be a full Git commit SHA")
    if args.wait_seconds < 0:
        parser.error("--wait-seconds must be nonnegative")
    try:
        verify(args.repo, args.tag, args.deployment_commit, args.wait_seconds)
    except (BadZipFile, KeyError, OSError, ValueError) as error:
        parser.exit(1, f"live release verification failed: {error}\n")


if __name__ == "__main__":
    main()
