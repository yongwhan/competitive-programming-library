#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check C++ transcribed from the printed ICPC reference."""

import argparse
from pathlib import Path
from subprocess import CalledProcessError
from tempfile import TemporaryDirectory

from bundle import ANGLE_INCLUDE, INCLUDE, LOCAL_INCLUDE
from catalog import booklet_source, judge_link, load, local_includes, source
from contest import check, judge
from icpc_reference import GEOMETRY_PROFILE, PROFILE, read_profile

DRILLS = {
    "unionfind": PROFILE,
    "point_add_range_sum": PROFILE,
    "staticrmq": PROFILE,
    "lca": PROFILE,
    "scc": PROFILE,
    "bipartitematching": PROFILE,
    "suffixarray": PROFILE,
    "shortest_path": PROFILE,
    "cses_school_dance": PROFILE,
    "minimum_enclosing_circle": GEOMETRY_PROFILE,
}


def drill(name, spec):
    profile = DRILLS[name]
    entries = {entry.path: entry for entry in read_profile(profile)}
    adapter = booklet_source(name)
    if not adapter.is_file():
        adapter = source(name, spec)
    selected = {}

    def collect(path):
        if path in selected:
            return
        entry = entries[path]
        for dependency in entry.dependencies:
            collect(dependency)
        selected[path] = entry

    for header in sorted(local_includes(adapter)):
        collect(header)
    return profile, adapter, list(selected.values())


def uses_local_header(line):
    angle = ANGLE_INCLUDE.fullmatch(line)
    return LOCAL_INCLUDE.fullmatch(line) or (angle and (INCLUDE / angle[1]).is_file())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("list", help="list available transcription drills")
    plan = commands.add_parser("plan", help="show the listing titles in transcription order")
    plan.add_argument("name", choices=DRILLS)
    replay = commands.add_parser("check", help="run the transcribed code against the drill adapter")
    replay.add_argument("name", choices=DRILLS)
    replay.add_argument("transcript", type=Path, help="file containing the preamble and listings typed from the booklet")
    replay.add_argument("--upstream", type=Path, help="run Library Checker generators and checker from this checkout")
    replay.add_argument("--sanitize", action="store_true", help="enable ASan and UBSan for the local check")
    args = parser.parse_args()
    if args.command == "check" and args.upstream is not None and args.sanitize:
        parser.error("--sanitize is available for the local check")

    try:
        catalog = load()
        if args.command == "list":
            for name, profile in DRILLS.items():
                book = "Geometry" if profile == GEOMETRY_PROFILE else "General"
                print(f"{name}  [{book}]  {catalog['submissions'][name]['title']}")
            return
        spec = catalog["submissions"][args.name]
        profile, adapter, entries = drill(args.name, spec)
        if args.command == "plan":
            print(f"{spec['title']} · {judge_link(args.name, spec)}")
            print(f"Profile: {profile.name}")
            print("Type the shared preamble, then these listings in order:")
            for number, entry in enumerate(entries, 1):
                print(f"  {number}. {entry.title}")
            print("Close namespace cp in the transcript. The checker supplies main().")
            return
        transcript = args.transcript.read_text(encoding="utf-8")
        if any(map(uses_local_header, transcript.splitlines())):
            raise ValueError("type the listings into the transcript and use only standard includes")
        driver = "\n".join(line for line in adapter.read_text(encoding="utf-8").splitlines()
                           if not LOCAL_INCLUDE.fullmatch(line))
        with TemporaryDirectory(prefix="cp-paper-") as temporary:
            candidate = Path(temporary) / "transcribed.cpp"
            candidate.write_text(f"{transcript}\n{driver}\n", encoding="utf-8")
            if args.upstream is None:
                check(catalog, args.name, candidate, None, 10.0, [], False,
                      oracle=spec.get("oracle", False), sanitize=args.sanitize)
            else:
                judge(catalog, args.name, args.upstream, candidate)
    except (CalledProcessError, OSError, ValueError) as error:
        parser.exit(1, f"paper drill: {error}\n")


if __name__ == "__main__":
    main()
