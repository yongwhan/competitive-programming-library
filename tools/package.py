#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Build the maintained library ZIP with stable paths and timestamps."""

import argparse
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

from build_identity import COMMIT_FILE, source_commit
from bundle import ROOT, all_headers, bundle
from catalog import exported_sources, load
from codebook import render as render_codebook
from editor_snippets import render as render_snippets


def maintained_members(paths):
    members = {}
    for path in paths:
        name = path.relative_to(ROOT)
        if name.parts[0] == "legacy":
            raise ValueError(f"{name}: archive files are outside the maintained release")
        data = path.read_bytes()
        source = name.suffix in {".hpp", ".cpp", ".py", ".sh", ".js"} or name.name.endswith(".cpp.in")
        source = source or name.name == "CMakeLists.txt"
        if source and not any(line in (b"// SPDX-License-Identifier: MIT", b"# SPDX-License-Identifier: MIT")
                              for line in data.splitlines()[:3]):
            raise ValueError(f"{name}: maintained source must declare its MIT identifier")
        members[name.as_posix()] = data
    return members


def license_map():
    heading = "## License\n"
    readme = (ROOT / "README.md").read_text(encoding="utf-8")
    _, _, details = readme.partition("\n" + heading)
    section = details.partition("\n## ")[0].strip()
    if not section:
        raise ValueError("README.md: missing license map")
    return heading + "\n" + section


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", help="output ZIP file")
    args = parser.parse_args()
    headers = sorted((ROOT / "include").rglob("*.hpp"))
    paths = [
        *headers,
        *sorted((ROOT / "print").rglob("*.hpp")),
        *sorted((ROOT / "print/adapters").glob("*.cpp")),
        *sorted((ROOT / "tests/print").glob("*.cpp")),
        *sorted((ROOT / "docs/reference").rglob("*.md")),
        *sorted((ROOT / "docs/practice-tracks").glob("*.md")),
        *sorted((ROOT / "benchmarks").glob("*.cpp")),
        *sorted((ROOT / "benchmarks").glob("*.py")),
        *sorted((ROOT / "examples").glob("*.cpp")),
        *sorted((ROOT / "examples/library-checker").glob("*.cpp")),
        *sorted((ROOT / "examples/judges").glob("*.cpp")),
        *sorted((ROOT / "tests/fixtures").glob("*.*")),
        *sorted((ROOT / "tests").glob("*.cpp")),
        *sorted((ROOT / "tests").glob("*.py")),
        *sorted((ROOT / "tests/adapter_oracles").glob("*.py")),
        *(ROOT / path for path in (
            "CMakeLists.txt", "LICENSES/MIT.txt", "docs/cmake.md", "docs/headers.md", "docs/practice.md", "docs/practice-tracks.md",
            "docs/verification.md", "docs/choose.md", "docs/editor.md", "docs/contest.md",
            "docs/learning-path.md", "docs/codebook.md", "docs/icpc-profile.json", "docs/icpc-geometry-profile.json", "docs/releases.md", "docs/compare.md",
            "tools/build_identity.py", "tools/bundle.py", "tools/catalog.py", "tools/package.py", "tools/reference_examples.py",
            "tools/verify_judge.sh", "tools/editor_snippets.py", "tools/contest.py", "tools/codebook.py",
            "tools/discovery.py", "tools/discovery.js", "tools/search_reference.json",
            "tools/practice_codebook.py", "tools/practice_codebook.js", "docs/algorithm-practice.json",
            "benchmarks/search_contest_regressions.json", "benchmarks/search_post_publication.json",
            "benchmarks/search_release_holdout.json", "benchmarks/search_fresh_evaluation.json", "benchmarks/search_fresh_holdout.json", "benchmarks/search_queries.json", "benchmarks/search_holdout.json", "benchmarks/search_final_evaluation.json",
            "docs/paper-practice.md", "tools/paper_drill.py", "tools/icpc_reference.py", "tools/release_bundle.py",
            "tests/run.sh", "tests/cmake_consumer.sh", "tests/portability.cpp.in", "tests/cmake/CMakeLists.txt",
            "tests/catalog.json", "benchmarks/run.sh", "benchmarks/README.md",
        )),
    ]
    try:
        members = maintained_members(paths)
        licenses = license_map()
    except (OSError, ValueError) as error:
        parser.exit(1, f"package: {error}\n")
    version = ROOT / "VERSION"
    if not version.is_file():
        version = ROOT / "VERSION.txt"
    # VERSION would shadow the C++ <version> header on case-insensitive filesystems.
    members["VERSION.txt"] = version.read_bytes()
    catalog = load()
    commit = source_commit()
    if commit:
        members[COMMIT_FILE] = (commit + "\n").encode("ascii")
    members["codebook.html"] = render_codebook(catalog, commit=commit).encode("utf-8")
    members["editor/cp.code-snippets"] = render_snippets().encode("utf-8")
    members["cp.hpp"] = bundle(all_headers(), None).encode("utf-8")
    members["cp-portable.hpp"] = bundle(all_headers(portable=True), None, portable=True).encode("utf-8")
    for name, content in exported_sources(catalog).items():
        members["submissions/" + name] = content.encode("utf-8")
    members["README.md"] = (
        "# Competitive Programming Library\n\n"
        "Compile with C++17. Use `cp.hpp` on a compiler with 128-bit integers, `cp-portable.hpp` "
        "for the portable subset, or add `-Iinclude` and select topic headers.\n\n"
        f"{licenses}\n\n"
        "## Documentation and verification\n\n"
        "- [Choose an algorithm](docs/choose.md)\n"
        "- [Compare overlapping algorithms](docs/compare.md)\n"
        "- [Release assets and verification](docs/releases.md)\n"
        "- [VS Code snippets](docs/editor.md) in `editor/cp.code-snippets`\n"
        "- [CMake integration](docs/cmake.md) with the `cp::library` target\n"
        "- [Header reference](docs/headers.md)\n"
        "- [Printable C++17 reference](docs/codebook.md)\n"
        "- [Paper transcription drills](docs/paper-practice.md)\n"
        "- [Offline searchable contest reference](codebook.html)\n"
        "- [Contest CLI](docs/contest.md)\n"
        "- [Learning paths and self-checks](docs/learning-path.md)\n"
        "- [Structured practice tracks](docs/practice-tracks.md)\n"
        "- [Practice and submission workflow](docs/practice.md)\n"
        "- [Verification and submission catalog](docs/verification.md) with standalone files in `submissions/`\n"
        "- [Benchmarks](benchmarks/README.md)\n"
        "\n"
        "Verify with `bash tests/run.sh` (requires Python 3).\n"
    ).encode("utf-8")
    with ZipFile(args.output, "w", compression=ZIP_DEFLATED) as archive:
        for name, content in sorted(members.items()):
            entry = ZipInfo(name)
            entry.create_system = 3
            entry.external_attr = (0o100755 if name.endswith(".sh") else 0o100644) << 16
            archive.writestr(entry, content, compress_type=ZIP_DEFLATED)


if __name__ == "__main__":
    main()
