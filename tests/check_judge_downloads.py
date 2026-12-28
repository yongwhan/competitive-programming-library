# SPDX-License-Identifier: MIT
"""Exercise judge cache and retry behavior without reaching external services."""

from hashlib import sha256
from io import BytesIO
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch
from urllib.error import HTTPError

from verify_contest_data import download


class JudgeDownloads(unittest.TestCase):
    def setUp(self):
        temporary = TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.path = Path(temporary.name) / "contest-data.zip"
        self.url = "https://example.com/archive.zip"

    def test_transient_failure_then_verified_cache_hit(self):
        bad_gateway = HTTPError(self.url, 503, "Service Unavailable", None, None)
        digest = sha256(b"official bytes").hexdigest()
        with patch("verify_contest_data.urlopen", side_effect=[bad_gateway, BytesIO(b"official bytes")]) as fetch:
            with patch("verify_contest_data.time.sleep") as sleep:
                self.assertEqual(download(self.path, self.url, sha256=digest), self.path)
                self.assertEqual(download(self.path, self.url, sha256=digest).read_bytes(), b"official bytes")
        self.assertEqual(fetch.call_count, 2)
        sleep.assert_called_once_with(1)

    def test_permanent_error_is_not_retried(self):
        missing = HTTPError(self.url, 404, "Not Found", None, None)
        with patch("verify_contest_data.urlopen", side_effect=missing) as fetch:
            with self.assertRaisesRegex(RuntimeError, "404"):
                download(self.path, self.url)
        fetch.assert_called_once()
        self.assertEqual(list(self.path.parent.iterdir()), [])

    def test_bad_digest_never_enters_cache(self):
        with patch("verify_contest_data.urlopen", return_value=BytesIO(b"incorrect bytes")):
            with self.assertRaisesRegex(ValueError, "unexpected archive SHA-256"):
                download(self.path, self.url, sha256=sha256(b"official bytes").hexdigest())
        self.assertEqual(list(self.path.parent.iterdir()), [])


if __name__ == "__main__":
    unittest.main()
