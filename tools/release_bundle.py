#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Stage the version-matched ZIP, four PDFs, source listings, and SHA256SUMS."""

import argparse
from hashlib import sha256
from pathlib import Path
import re
import subprocess
import sys
import tempfile

from icpc_reference import GEOMETRY_PROFILE, PROFILE, ROOT, read_profile, render, render_source


def build(output):
    version_path = ROOT / "VERSION"
    if not version_path.is_file():
        version_path = ROOT / "VERSION.txt"
    version = version_path.read_text(encoding="utf-8").strip()
    if not re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", version):
        raise ValueError("VERSION must be a three-part release version")

    output = output.resolve()
    if output.exists():
        raise ValueError(f"choose a new release directory: {output}")
    with tempfile.TemporaryDirectory(prefix="cp-release-", dir=output.parent) as temporary:
        stage = Path(temporary) / "stage"
        stage.mkdir()
        library = stage / f"cp-library-v{version}.zip"
        subprocess.run([sys.executable, str(ROOT / "tools/package.py"), str(library)], check=True)
        for name, profile in (("icpc-reference", PROFILE), ("icpc-geometry", GEOMETRY_PROFILE)):
            entries = read_profile(profile)
            (stage / f"{name}-source.hpp").write_text(render_source(entries), encoding="utf-8")
            for paper in ("a4", "letter"):
                count, pages = render(stage / f"{name}-{paper}.pdf", paper, entries)
                print(f"{name}-{paper}: {count} implementations, {pages} pages")
        manifest = "".join(f"{sha256(path.read_bytes()).hexdigest()}  {path.name}\n"
                           for path in sorted(stage.iterdir()))
        (stage / "SHA256SUMS").write_text(manifest, encoding="ascii")
        stage.rename(output)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path, help="new directory under an existing parent")
    args = parser.parse_args()
    try:
        build(args.directory)
    except (ImportError, OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"release: {error}\n")


if __name__ == "__main__":
    main()
