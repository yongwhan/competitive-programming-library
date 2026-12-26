#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check that the per-file source audit covers the historical entry points."""

from collections import Counter
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
audit = (ROOT / "docs/legacy-audit.md").read_text(encoding="utf-8")
rows = Counter(re.findall(r"^\| \[([^\]]+)\]\(\.\./\1\) \|", audit, flags=re.MULTILINE))
legacy = sorted(path.name for path in ROOT.iterdir() if path.is_file() and path.suffix in {".cpp", ".sh"})
missing = set(legacy) - rows.keys()
stale = rows.keys() - set(legacy)
duplicates = {name for name, count in rows.items() if count > 1}

for label, items in (("Missing audit", missing), ("Stale audit", stale), ("Duplicate audit", duplicates)):
    if items:
        print(f"{label}: {', '.join(sorted(items))}")
if missing or stale or duplicates:
    raise SystemExit(1)
print(f"Legacy inventory covers {len(legacy)} files.")
