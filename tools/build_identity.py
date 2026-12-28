# SPDX-License-Identifier: MIT
"""Identify the source revision of a codebook or standalone distribution."""

import re
import subprocess

from bundle import ROOT

COMMIT_FILE = "BUILD_COMMIT.txt"
COMMIT_META = "cp-source-commit"


def source_commit():
    if (ROOT / ".git").exists():
        commit = subprocess.check_output(
            ["git", "-C", str(ROOT), "rev-parse", "HEAD"], text=True,
        ).strip()
    elif (ROOT / COMMIT_FILE).is_file():
        commit = (ROOT / COMMIT_FILE).read_text(encoding="ascii").strip()
    else:
        return None
    if not re.fullmatch(r"[0-9a-f]{40}", commit):
        raise ValueError(f"invalid source commit: {commit!r}")
    return commit
