# SPDX-License-Identifier: MIT
"""Verify the print-to-check workflow using only each drill's required listings."""

from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from bundle import ROOT
from catalog import load
from icpc_reference import render_source
from paper_drill import DRILLS, drill


def main():
    command = [sys.executable, str(ROOT / "tools/paper_drill.py")]
    catalog = load()
    with TemporaryDirectory(prefix="cp-test-paper-") as temporary:
        transcript = Path(temporary) / "typed.cpp"
        for name in DRILLS:
            _, _, entries = drill(name, catalog["submissions"][name])
            plan = subprocess.check_output([*command, "plan", name], text=True)
            assert all(entry.title in plan for entry in entries), plan
            transcript.write_text(render_source(entries).split("\n", 1)[1], encoding="utf-8")
            result = subprocess.run([*command, "check", name, str(transcript)], capture_output=True, text=True)
            assert result.returncode == 0, (name, result.stdout, result.stderr)
        _, _, entries = drill("lca", catalog["submissions"]["lca"])
        assert [entry.stem for entry in entries] == ["sparse_table", "lowest_common_ancestor"]
        _, _, entries = drill("point_add_range_sum", catalog["submissions"]["point_add_range_sum"])
        program = render_source(entries).split("\n", 1)[1]
        # A validly compiled but incorrect transcription should fail on the supplied fixture.
        bad = program.replace("return s;", "return 0;")
        assert bad != program
        transcript.write_text(bad, encoding="utf-8")
        result = subprocess.run([*command, "check", "point_add_range_sum", str(transcript)],
                                capture_output=True, text=True)
        assert result.returncode != 0 and "fixture mismatch" in result.stderr, result.stderr
        transcript.write_text("#include <data-structures/fenwick_tree.hpp>\n", encoding="utf-8")
        result = subprocess.run([*command, "check", "point_add_range_sum", str(transcript)],
                                capture_output=True, text=True)
        assert result.returncode != 0 and "type the listings" in result.stderr, result.stderr
    print(f"{len(DRILLS)} paper drills passed with their exact dependency closures.")


if __name__ == "__main__":
    main()
