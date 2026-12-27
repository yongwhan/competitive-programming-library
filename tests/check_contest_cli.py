# SPDX-License-Identifier: MIT
from pathlib import Path
import subprocess
import sys
import tempfile


def main():
    root = Path(__file__).resolve().parents[1]
    tool = [sys.executable, str(root / "tools/contest.py")]

    def run(*args):
        return subprocess.run([*tool, *args], capture_output=True, text=True)

    lookup = run("find", "WAVELET", "frequency")
    assert lookup.returncode == 0, lookup.stderr
    assert "data-structures/wavelet_matrix.hpp" in lookup.stdout
    assert "static_range_frequency" in lookup.stdout
    for query, expected in (("Manacher", "strings/palindrome_radii.hpp"),
                            ("0-1 BFS", "graphs/zero_one_bfs.hpp"),
                            ("first value at least", "data-structures/segment_tree.hpp"),
                            ("branching historical versions", "data-structures/persistent_lazy_segment_tree.hpp"),
                            ("weights within a distance band", "trees/tree_distance_sums.hpp"),
                            ("fixed text overlapping occurrences", "strings/suffix_automaton.hpp")):
        alias = run("find", query)
        assert alias.returncode == 0 and expected in alias.stdout, alias.stderr
    assert run("find", "no--such--algorithm").returncode != 0
    with tempfile.TemporaryDirectory(prefix="cp-cli-test-") as temporary:
        scratch = Path(temporary)
        standalone = scratch / "standalone.cpp"
        check = run("check", "unionfind", "--output", str(standalone))
        assert check.returncode == 0, check.stderr
        assert "PASS unionfind.in" in check.stdout
        assert '#include "data-structures/disjoint_set.hpp"' not in standalone.read_text()
        if (root / "submissions").is_dir():
            assert standalone.read_bytes() == (root / "submissions/unionfind.cpp").read_bytes()

        incorrect = scratch / "incorrect.cpp"
        incorrect.write_text("int main() {}\n", encoding="utf-8")
        previous = standalone.read_bytes()
        check = run("check", "unionfind", "--source", str(incorrect), "--output", str(standalone))
        assert check.returncode != 0 and "fixture mismatch" in check.stderr
        assert standalone.read_bytes() == previous
        assert run("check", "unionfind", "--timeout", "nan").returncode != 0
        check = run("judge", "missing", "--upstream", str(scratch))
        assert check.returncode != 0 and "unknown submission ID" in check.stderr
        check = run("judge", "atcoder_segment_tree", "--upstream", str(scratch))
        assert check.returncode != 0 and "no upstream Library Checker problem" in check.stderr
        check = run("judge", "bipartitematching", "--upstream", str(scratch))
        assert check.returncode != 0 and "missing Library Checker generators" in check.stderr
    print("Contest CLI search, export and mismatch reporting passed.")


if __name__ == "__main__":
    main()
