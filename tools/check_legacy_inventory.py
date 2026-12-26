#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check the catalog and provenance inventory against the archived files."""

from collections import Counter
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
legacy = {
    path.relative_to(ROOT).as_posix()
    for path in (ROOT / "legacy").rglob("*")
    if path.is_file() and path.suffix in {".cpp", ".sh"}
}


def check_table(filename):
    text = (ROOT / "docs" / filename).read_text(encoding="utf-8")
    rows = Counter(re.findall(r"^\| \[[^\]]+\]\(\.\./(legacy/[^)]+)\) \|", text, flags=re.MULTILINE))
    missing = legacy - rows.keys()
    stale = rows.keys() - legacy
    duplicates = {name for name, count in rows.items() if count > 1}
    for label, items in (("Missing entry", missing), ("Stale entry", stale), ("Duplicate entry", duplicates)):
        if items:
            print(f"{filename}: {label}: {', '.join(sorted(items))}")
    return not (missing or stale or duplicates)


if not legacy:
    raise SystemExit("No archived sources found")
root_sources = sorted(path.name for path in ROOT.iterdir() if path.is_file() and path.suffix in {".cpp", ".sh"})
if root_sources:
    raise SystemExit(f"Uncategorized root sources: {', '.join(root_sources)}")
if not all([check_table("index.md"), check_table("legacy-audit.md")]):
    raise SystemExit(1)
print(f"Both legacy indexes cover {len(legacy)} files.")
