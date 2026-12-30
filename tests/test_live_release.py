# SPDX-License-Identifier: MIT
"""Regression tests for the post-deployment release check."""

from hashlib import sha256
from io import BytesIO, StringIO
import unittest
from unittest.mock import patch
from zipfile import ZipFile

import check_live_release as live


REPO = "test/codebook"
TAG = "v1.41.0"
COMMIT = "a" * 40
OLDER = "b" * 40
ANNOTATED = "c" * 40
SITE = "https://test.github.io/codebook/"
RELEASE = f"https://github.com/{REPO}/releases/download/{TAG}/"
PATHS = live.asset_paths(TAG)
BUILD = SITE + "downloads/build.txt"


class TestLiveRelease(unittest.TestCase):
    def setUp(self):
        self.api = {
            f"git/ref/tags/{TAG}": {"object": {"type": "commit", "sha": COMMIT}},
            f"releases/tags/{TAG}": {
                "draft": False,
                "assets": [{"name": name} for name in (*PATHS.values(), "SHA256SUMS")],
            },
        }
        payload = BytesIO()
        with ZipFile(payload, "w") as library:
            library.writestr("VERSION.txt", TAG[1:] + "\n")
            library.writestr(live.COMMIT_FILE, COMMIT + "\n")
        self.files = {BUILD: COMMIT.encode() + b"\nhttps://example.test/verification\n"}
        links = "".join(f'<a href="downloads/{name}">Download</a>' for name in PATHS)
        self.files[SITE] = f'<meta name="{live.COMMIT_META}" content="{COMMIT}">{links}'.encode()
        site_manifest = []
        release_manifest = []
        for site_name, release_name in PATHS.items():
            data = payload.getvalue() if site_name == "cp-library.zip" else site_name.encode()
            self.files[SITE + "downloads/" + site_name] = data
            self.files[RELEASE + release_name] = data
            digest = sha256(data).hexdigest()
            site_manifest.append(f"{digest}  {site_name}\n")
            release_manifest.append(f"{digest}  {release_name}\n")
        self.files[SITE + "downloads/SHA256SUMS"] = "".join(site_manifest).encode()
        self.files[RELEASE + "SHA256SUMS"] = "".join(release_manifest).encode()

    def verify(self, deployment=None, seconds=0, fetch=None):
        with patch("sys.stdout", new_callable=StringIO) as output:
            live.verify(REPO, TAG, deployment, seconds, api=lambda repo, path: self.api.get(path),
                        get=fetch or self.files.__getitem__)
        return output.getvalue()

    def test_exact_matches_and_filename_aliases(self):
        output = self.verify()
        self.assertIn("matches all 7 assets", output)
        self.assertIn("cp-library.zip matches cp-library-v1.41.0.zip", output)
        self.assertIn("icpc-source.hpp matches icpc-reference-source.hpp", output)

    def test_released_deployment_checks_all_assets(self):
        self.assertIn("matches all 7", self.verify(COMMIT))

    def test_every_asset_mismatch_fails(self):
        for name in PATHS:
            with self.subTest(name=name):
                key = SITE + "downloads/" + name
                original = self.files[key]
                self.files[key] = original + b"changed"
                with self.assertRaisesRegex(ValueError, f"{name} differs"):
                    self.verify()
                self.files[key] = original

    def test_missing_download_fails(self):
        self.files.pop(RELEASE + "icpc-reference-letter.pdf")
        with self.assertRaisesRegex(KeyError, "icpc-reference-letter.pdf"):
            self.verify()

    def test_manifest_mismatch_fails_even_with_identical_payloads(self):
        key = RELEASE + "SHA256SUMS"
        self.files[key] = b"0" * 64 + self.files[key][64:]
        with self.assertRaisesRegex(ValueError, "SHA-256 differs"):
            self.verify()

    def test_stale_build_and_stale_html_fail(self):
        self.files[BUILD] = OLDER.encode()
        with self.assertRaisesRegex(ValueError, "build.txt identifies"):
            self.verify()
        self.files[BUILD] = COMMIT.encode()
        self.files[SITE] = self.files[SITE].replace(COMMIT.encode(), OLDER.encode())
        with self.assertRaisesRegex(ValueError, "codebook HTML identifies"):
            self.verify()

    def test_waits_for_pages_propagation(self):
        values = iter((OLDER.encode(), self.files[BUILD], self.files[BUILD]))

        def fetch(url):
            return next(values) if url == BUILD else self.files[url]

        with patch.object(live, "sleep"):
            self.assertIn("matches all 7", self.verify(seconds=1, fetch=fetch))

    def test_commit_switch_during_comparison_fails(self):
        values = iter((self.files[BUILD], OLDER.encode()))

        def fetch(url):
            return next(values) if url == BUILD else self.files[url]

        with self.assertRaisesRegex(ValueError, "build.txt identifies"):
            self.verify(fetch=fetch)

    def test_untagged_deployment_skips(self):
        self.assertIn("has no matching", self.verify(OLDER))
        self.api.pop(f"git/ref/tags/{TAG}")
        self.assertIn("has no matching", self.verify(COMMIT))
        with self.assertRaisesRegex(ValueError, "Git tag not found"):
            self.verify()

    def test_release_publication_order(self):
        self.api.pop(f"releases/tags/{TAG}")
        self.assertIn("awaiting release publication", self.verify(COMMIT))
        with self.assertRaisesRegex(ValueError, "published release not found"):
            self.verify()

    def test_annotated_tag_is_peeled(self):
        self.api[f"git/ref/tags/{TAG}"] = {"object": {"type": "tag", "sha": ANNOTATED}}
        self.api[f"git/tags/{ANNOTATED}"] = {"object": {"type": "commit", "sha": COMMIT}}
        self.assertIn("matches all 7", self.verify())


if __name__ == "__main__":
    unittest.main()
