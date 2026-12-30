# SPDX-License-Identifier: MIT
import argparse
import json
from pathlib import Path
import subprocess
import sys
import tempfile


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--sanitize", action="store_true", help="exercise sanitizer-enabled builds")
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    tool = [sys.executable, str(root / "tools/contest.py")]

    def run(*args):
        return subprocess.run([*tool, *args], capture_output=True, text=True)

    lookup = run("find", "WAVELET", "frequency")
    assert lookup.returncode == 0, lookup.stderr
    assert "data-structures/wavelet_matrix.hpp" in lookup.stdout
    assert "static_range_frequency" in lookup.stdout
    result = run("find", "--json", "Dijkstra shortest paths")
    assert json.loads(result.stdout)[0]["summary"] == (
        "Use for single-source shortest paths with nonnegative edge weights."
    )
    assert "Upstream Library Checker and local fixtures" in lookup.stdout
    virtual = run("find", "steiner")
    assert virtual.returncode == 0 and "Semantic oracle and local fixtures" in virtual.stdout
    range_sum = run("find", "range_add_range_sum")
    assert range_sum.returncode == 0, range_sum.stderr
    assert "Semantic oracle, published judge data, and local fixtures" in range_sum.stdout
    assert run("find", "--upstream", "steiner").returncode != 0
    subset = run("find", "--upstream", "partition bitmask")
    assert subset.returncode == 0 and "subset_convolution" in subset.stdout
    for query, expected in (("Manacher", "strings/palindrome_radii.hpp"),
                            ("0-1 BFS", "graphs/zero_one_bfs.hpp"),
                            ("first value at least", "data-structures/segment_tree.hpp"),
                            ("branching historical versions", "data-structures/persistent_lazy_segment_tree.hpp"),
                            ("weights within a distance band", "trees/tree_distance_sums.hpp"),
                            ("fixed text overlapping occurrences", "strings/suffix_automaton.hpp")):
        alias = run("find", query)
        assert alias.returncode == 0 and expected in alias.stdout, alias.stderr
    assert run("find", "no--such--algorithm").returncode != 0
    for query, header in (("dijsktra", "graphs/shortest_paths.hpp"),
                          ("fenwik", "data-structures/fenwick_tree.hpp"),
                          ("circle through three points", "geometry/circumcircle.hpp"),
                          ("how many teleports until the first repeat", "graphs/functional_graph.hpp")):
        lookup = run("find", "--json", query)
        assert lookup.returncode == 0 and json.loads(lookup.stdout)[0]["header"] == header, query
    for query, header in (
        ("circumcenter coordinates of three given points", "geometry/circumcircle.hpp"),
        ("sliding gcd of the most recent entries", "data-structures/aggregate_queue.hpp"),
        ("first shared parent above two rooted vertices", "trees/lowest_common_ancestor.hpp"),
        ("count the minimum edges whose removal separates the endpoints", "graphs/flow_network.hpp"),
        ("CGL_7_C", "geometry/circumcircle.hpp"),
        ("minimum enclosing disk", "geometry/minimum_enclosing_circle.hpp"),
    ):
        lookup = run("find", "--json", query)
        assert lookup.returncode == 0 and json.loads(lookup.stdout)[0]["header"] == header, query
    lookup = run("find", "--json", "CGL_4_Z")
    assert lookup.returncode == 0 and json.loads(lookup.stdout) == []
    for modifier, query in (("--upstream", "CGL_7_C"), ("--portable", "minimum enclosing disk")):
        lookup = run("find", "--json", modifier, query)
        assert lookup.returncode == 0 and json.loads(lookup.stdout) == [], query
    lookup = run("find", "--json", "--upstream", "how many teleports until the first repeat")
    assert lookup.returncode == 0 and json.loads(lookup.stdout) == []
    lookup = run("find", "--json", "--upstream", "minimum enclosing circle")
    assert lookup.returncode == 0, lookup.stderr
    circle, = json.loads(lookup.stdout)
    assert circle["header"] == "geometry/minimum_enclosing_circle.hpp" and circle["requires_int128"]
    assert circle["submissions"][0]["id"] == "minimum_enclosing_circle"
    lookup = run("find", "--json", "--portable", "minimum enclosing circle")
    assert lookup.returncode == 0 and json.loads(lookup.stdout) == []
    lookup = run("find", "--json", "--portable", "wavelet")
    assert lookup.returncode == 0 and not json.loads(lookup.stdout)[0]["requires_int128"]
    school_dance = "https://cses.fi/problemset/task/1696/?source=practice#statement"
    lookup = run("find", "--json", school_dance)
    card, = json.loads(lookup.stdout)
    assert card["header"] == "graphs/bipartite_right_matching.hpp"
    assert [entry["id"] for entry in card["submissions"]] == ["cses_school_dance"]
    lookup = run("find", "--json", "--upstream", school_dance)
    assert json.loads(lookup.stdout) == []
    with tempfile.TemporaryDirectory(prefix="cp-cli-test-") as temporary:
        scratch = Path(temporary)
        standalone = scratch / "standalone.cpp"
        practice = scratch / "my practice"
        created = run("init", "unionfind", str(practice))
        assert created.returncode == 0, created.stderr
        starter = practice / "main.cpp"
        assert "int main()" in starter.read_text() and "DisjointSet" not in starter.read_text()
        assert (practice / "unionfind.in").read_bytes() == (root / "tests/fixtures/unionfind.in").read_bytes()
        assert "judge.yosupo.jp/problem/unionfind" in (practice / "README.md").read_text()
        previous = starter.read_bytes()
        assert run("init", "unionfind", str(practice), "--with-solution").returncode != 0
        assert starter.read_bytes() == previous
        assert run("init", "missing", str(scratch / "missing")).returncode != 0
        assert not (scratch / "missing").exists()

        replay = scratch / "replay"
        created = run("init", "http://judge.yosupo.jp/problem/unionfind/?ref=test#problem", str(replay), "--with-solution")
        assert created.returncode == 0, created.stderr
        check = run("check", "https://judge.yosupo.jp/problem/unionfind", "--source", str(replay / "main.cpp"))
        assert check.returncode == 0 and "PASS unionfind.in" in check.stdout, check.stderr
        ambiguous = run("init", "https://onlinejudge.u-aizu.ac.jp/problems/CGL_4_C", str(scratch / "ambiguous"))
        assert ambiguous.returncode != 0 and "multiple submissions" in ambiguous.stderr
        assert "aoj_convex_polygon_clipping, aoj_line_hull_intersection" in ambiguous.stderr
        assert not (scratch / "ambiguous").exists()
        legacy_aoj = "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?lang=en&id=CGL_4_C"
        alias = run("init", legacy_aoj, str(scratch / "ambiguous"))
        assert alias.returncode != 0 and "multiple submissions" in alias.stderr
        assert "aoj_convex_polygon_clipping, aoj_line_hull_intersection" in alias.stderr
        cf_contest = "https://www.codeforces.com/contest/432/problem/D?locale=en"
        created = run("init", cf_contest, str(scratch / "codeforces"), "--with-solution")
        assert created.returncode == 0, created.stderr
        checked = run("check", cf_contest, "--source", str(scratch / "codeforces/main.cpp"))
        assert checked.returncode == 0 and "PASS" in checked.stdout, checked.stderr
        alias = run("init", "cgl_4_c", str(scratch / "ambiguous"))
        assert alias.returncode != 0 and "aoj_convex_polygon_clipping, aoj_line_hull_intersection" in alias.stderr
        alias = run("init", "1696", str(scratch / "school-dance"))
        assert alias.returncode == 0, alias.stderr
        assert (scratch / "school-dance" / "cses_school_dance.in").is_file()
        unknown = run("check", "https://other.example/problem/unionfind")
        assert unknown.returncode != 0 and "no submission for" in unknown.stderr
        interactive = scratch / "interactive"
        created = run("init", "cses_colored_chairs", str(interactive))
        assert created.returncode == 0, created.stderr
        assert "hidden judge data" in (interactive / "README.md").read_text()

        if args.sanitize:
            overflow = scratch / "overflow.cpp"
            overflow.write_text(
                '#include <climits>\nint main() { volatile int max = INT_MAX; return (max + 1) > 0; }\n'
            )
            check = run("check", "unionfind", "--source", str(overflow), "--sanitize", "--output", str(standalone))
            assert check.returncode != 0 and "signed integer overflow" in check.stderr, check.stderr
            assert not standalone.exists()
        angled = scratch / "angled.cpp"
        angled.write_text('#include <data-structures/disjoint_set.hpp> // maintained path\n'
                          '#include <iostream>\n'
                          'int main() { cp::DisjointSet ds(1); std::cout << ds.find(0) << "\\n"; }\n')
        data = scratch / "empty.in"
        data.write_text("")
        expected = scratch / "zero.out"
        expected.write_text("0\n")
        angled_output = scratch / "angled-submit.cpp"
        check = run("check", "--source", str(angled), "--case", str(data), str(expected),
                    "--output", str(angled_output))
        assert check.returncode == 0, check.stderr
        assert "#include <data-structures/disjoint_set.hpp>" not in angled_output.read_text()
        assert "#include <iostream>" in angled_output.read_text()

        annotated = scratch / "annotated.cpp"
        annotated.write_text(r'''// Ignore this continued comment \
#include "missing-comment.hpp"
const char* text = R"example(
#include "missing-raw-string.hpp"
)example";
#if /* preserve the inactive include */ 0
# include "data-structures/disjoint_set.hpp"
#endif
/* A block comment before the directive
   continues on this line */ #inc\
lude /* keep token boundaries
   across lines */ <data-structures/disjoint_set.hpp> /* after the directive
   continues here */
#include <iostream>
int main() { cp::DisjointSet ds(1); std::cout << ds.find(0) << "\n"; }
''', encoding="utf-8")
        annotated_output = scratch / "annotated-submit.cpp"
        check = run("check", "--source", str(annotated), "--case", str(data), str(expected),
                    "--output", str(annotated_output))
        assert check.returncode == 0, check.stderr
        expanded = annotated_output.read_text(encoding="utf-8")
        assert '#include "missing-raw-string.hpp"' in expanded
        assert '#include "missing-comment.hpp"' in expanded
        assert "keep token boundaries" not in expanded

        check = run("check", "unionfind", "--output", str(standalone))
        assert check.returncode == 0, check.stderr
        assert "PASS unionfind.in" in check.stdout
        assert '#include "data-structures/disjoint_set.hpp"' not in standalone.read_text()
        if (root / "submissions").is_dir():
            assert standalone.read_bytes() == (root / "submissions/unionfind.cpp").read_bytes()

        for name in ("composition_of_formal_power_series", "compositional_inverse_of_formal_power_series"):
            shared = scratch / "shared.cpp"
            check = run("check", name, "--output", str(standalone))
            assert check.returncode == 0 and f"PASS {name}.in" in check.stdout, check.stderr
            check = run("check", name + "_large", "--output", str(shared))
            assert check.returncode == 0, check.stderr
            assert shared.read_bytes() == standalone.read_bytes()

        incorrect = scratch / "incorrect.cpp"
        incorrect.write_text("int main() {}\n", encoding="utf-8")
        previous = standalone.read_bytes()
        check = run("check", "unionfind", "--source", str(incorrect), "--output", str(standalone))
        assert check.returncode != 0 and "fixture mismatch" in check.stderr
        assert standalone.read_bytes() == previous
        assert run("check", "unionfind", "--timeout", "nan").returncode != 0
        check = run("check", "unionfind", "--oracle")
        assert check.returncode != 0 and "no semantic oracle" in check.stderr
        check = run("check", "--oracle", "--source", str(incorrect))
        assert check.returncode != 0 and "requires a submission ID" in check.stderr

        alternate = scratch / "alternate_teams.cpp"
        custom_oracle = run("check", school_dance, "--oracle", "--oracle-seed", "2017", "--oracle-cases", "3")
        assert custom_oracle.returncode == 0 and "3 semantic oracle cases passed" in custom_oracle.stdout
        no_oracle = run("check", school_dance, "--oracle-seed", "2017")
        assert no_oracle.returncode != 0 and "require --oracle" in no_oracle.stderr
        no_cases = run("check", school_dance, "--oracle", "--oracle-cases", "0")
        assert no_cases.returncode != 0 and "must be positive" in no_cases.stderr

        adapter = root / "examples/judges/cses_building_teams.cpp"
        alternate.write_text(adapter.read_text().replace("(*colors)[i] + 1", "2 - (*colors)[i]"))
        check = run("check", "cses_building_teams", "--source", str(alternate))
        assert check.returncode != 0 and "fixture mismatch" in check.stderr
        check = run("check", "cses_building_teams", "--source", str(alternate),
                    "--oracle", "--output", str(standalone))
        assert check.returncode == 0 and "48 semantic oracle cases passed" in check.stdout, check.stderr
        previous = standalone.read_bytes()
        check = run("check", "cses_building_teams", "--source", str(incorrect),
                    "--oracle", "--output", str(standalone))
        assert check.returncode != 0 and "oracle seed 80881, case 0" in check.stderr
        assert standalone.read_bytes() == previous
        replay_case = ("--oracle", "--oracle-seed", "2017", "--oracle-case", "17")
        check = run("check", "cses_building_teams", "--source", str(alternate), *replay_case)
        assert check.returncode == 0 and "seed 2017, case 17 passed" in check.stdout, check.stderr
        check = run("check", "cses_building_teams", "--source", str(incorrect), *replay_case)
        assert check.returncode != 0 and "seed 2017, case 17:" in check.stderr, check.stderr
        live = run("check", "cses_inversion_sorting", *replay_case)
        assert live.returncode == 0 and "interactive oracle seed 2017, case 17 passed" in live.stdout, live.stderr
        assert run("check", "cses_building_teams", *replay_case, "--oracle-cases", "48").returncode != 0
        saved = scratch / "generated failure"
        bad_reply = scratch / "bad-reply.cpp"
        bad_reply.write_text(
            '#include <iostream>\nint main() { std::cout << "BAD\\n"; std::cerr << "diagnosis\\n"; }\n',
            encoding="utf-8",
        )
        captured = run("check", "cses_subarray_divisibility", "--source", str(bad_reply),
                       *replay_case, "--failure-dir", str(saved))
        assert captured.returncode != 0 and "Saved counterexample" in captured.stderr, captured.stderr
        details = json.loads((saved / "case.json").read_text())
        assert (details["submission"], details["seed"], details["case"], details["interactive"]) == (
            "cses_subarray_divisibility", 2017, 17, False
        )
        assert (saved / "input.in").stat().st_size > 0
        assert (saved / "actual.out").read_bytes() == b"BAD\n"
        assert (saved / "stderr.txt").read_bytes() == b"diagnosis\n"
        replay_files = ("--case", str(saved / "input.in"), str(saved / "expected.out"), "--tokens")
        assert run("check", "cses_subarray_divisibility", *replay_files).returncode == 0
        assert run("check", "--source", str(bad_reply), *replay_files).returncode != 0
        prior = (saved / "case.json").read_bytes()
        repeated = run("check", "cses_subarray_divisibility", *replay_case, "--failure-dir", str(saved))
        assert repeated.returncode != 0 and "already exists" in repeated.stderr
        assert (saved / "case.json").read_bytes() == prior

        oracle_witness = scratch / "oracle witness failure"
        check = run("check", "cses_building_teams", "--source", str(bad_reply),
                    *replay_case, "--failure-dir", str(oracle_witness))
        assert check.returncode != 0 and (oracle_witness / "input.in").is_file()
        assert not (oracle_witness / "expected.out").exists()
        passing = scratch / "passing"
        assert run("check", "cses_building_teams", *replay_case, "--failure-dir", str(passing)).returncode == 0
        assert not passing.exists()

        dialogue = scratch / "dialogue failure"
        live = run("check", "cses_inversion_sorting", "--source", str(bad_reply),
                   *replay_case, "--failure-dir", str(dialogue))
        assert live.returncode != 0 and "Saved counterexample" in live.stderr, live.stderr
        assert "judge> " in (dialogue / "dialogue.log").read_text()
        assert "solver> BAD" in (dialogue / "dialogue.log").read_text()
        assert (dialogue / "stderr.txt").read_bytes() == b"diagnosis\n"
        retry = run("check", "cses_inversion_sorting", "--case",
                    str(dialogue / "judge.in"), str(dialogue / "expected.out"))
        assert retry.returncode == 0 and "PASS judge.in" in retry.stdout, retry.stderr

        fixture_output = root / "tests/fixtures/cses_building_teams.out"
        check = run("check", "cses_building_teams", "--oracle", "--output", str(fixture_output))
        assert check.returncode != 0 and "source and fixture paths" in check.stderr
        first_input = scratch / "sample 1.in"
        second_input = scratch / "sample 2.in"
        first_expected = scratch / "answer 1.txt"
        second_expected = scratch / "answer 2.txt"
        original = scratch / "main.cpp"
        original.write_text(
            '#include <iostream>\n'
            '/* A directive in a comment is ordinary text.\n'
            '#include "missing-comment.hpp"\n'
            '#if 0\n'
            '*/\n'
            'constexpr char example[] = R"example(\n'
            '#include "missing-raw.hpp"\n'
            ')example";\n'
            '// A continued comment also hides the following line. \\\n'
            '#include "missing-continued-comment.hpp"\n'
            '#if 0\n'
            '#include "data-structures/fenwick_tree.hpp"\n'
            '#elif 1\n'
            '#ifdef ENABLE_OPTIONAL_HEADER\n'
            '#include "data-structures/fenwick_tree.hpp"\n'
            '#endif\n'
            '#endif\n'
            '#include "data-structures/fenwick_tree.hpp"\n'
            'int main() { int n; std::cin >> n; cp::FenwickTree values(1);\n'
            'values.add(0, n); std::cout << 2 * values.prefix_sum(1) << "\\n"; }\n'
        )
        first_input.write_text("5\n")
        second_input.write_text("-3\n")
        first_expected.write_text("10\n")
        second_expected.write_text("-6\n")
        cases = ("--source", str(original), "--case", str(first_input), str(first_expected),
                 "--case", str(second_input), str(second_expected))
        check = run("check", *cases, "--output", str(standalone))
        assert check.returncode == 0, check.stderr
        assert "PASS sample 1.in" in check.stdout and "PASS sample 2.in" in check.stdout
        previous = standalone.read_bytes()
        assert b'#include "missing-raw.hpp"' in previous
        assert previous.count(b"// data-structures/fenwick_tree.hpp") == 3
        second_expected.write_text("  -6\t\n")
        check = run("check", *cases, "--tokens")
        assert check.returncode == 0, check.stderr
        second_expected.write_text("incorrect\n")
        check = run("check", *cases, "--output", str(standalone))
        assert check.returncode != 0 and "sample 2.in: fixture mismatch" in check.stderr
        assert standalone.read_bytes() == previous
        check = run("check", *cases, "--output", str(first_expected))
        assert check.returncode != 0 and "source and fixture paths" in check.stderr
        assert first_expected.read_text() == "10\n"
        assert run("check", "--source", str(original)).returncode != 0

        check = run("judge", "missing", "--upstream", str(scratch))
        assert check.returncode != 0 and "unknown submission ID" in check.stderr
        check = run("judge", "atcoder_segment_tree", "--upstream", str(scratch))
        assert check.returncode != 0 and "no upstream Library Checker problem" in check.stderr
        check = run("judge", "bipartitematching", "--upstream", str(scratch))
        assert check.returncode != 0 and "missing Library Checker generators" in check.stderr
        reference = scratch / "brute.cpp"
        reference.write_text(
            '#include <iostream>\nint main() { int n; std::cin >> n; std::cout << 2 * n << " \\n"; }\n'
        )
        generator = scratch / "case generator.py"
        generator.write_text('import sys\nprint(int(sys.argv[1]))\n')
        evidence = scratch / "stress evidence"
        stress = ("stress", "--source", str(original), "--reference", str(reference),
                  "--generator", str(generator), "--seed", "-5", "--cases", "3",
                  "--failure-dir", str(evidence))
        check = run(*stress, "--tokens")
        assert check.returncode == 0 and "PASS 3 seeds (-5 to -3)" in check.stdout, check.stderr
        assert not evidence.exists()

        check = run(*stress)
        assert check.returncode != 0 and "seed -5: output mismatch" in check.stderr
        assert (evidence / "input.in").read_bytes() == b"-5\n"
        assert (evidence / "expected.out").read_bytes() == b"-10 \n"
        assert (evidence / "actual.out").read_bytes() == b"-10\n"
        assert (evidence / "failure.txt").read_text() == "seed -5\noutput mismatch\n"
        check = run(*stress)
        assert check.returncode != 0 and "already exists" in check.stderr

        checker = scratch / "check answer.py"
        checker.write_text(
            "from pathlib import Path\n"
            "import sys\n"
            "case, actual, expected = map(Path, sys.argv[1:])\n"
            "assert int(actual.read_text()) == int(expected.read_text()) == 2 * int(case.read_text())\n"
        )
        witness = scratch / "witness failure"
        check = run(*stress, "--checker", str(checker), "--failure-dir", str(witness))
        assert check.returncode == 0, check.stderr
        assert not witness.exists()
        checker.write_text("import sys\nprint('invalid witness', file=sys.stderr)\nsys.exit(1)\n")
        check = run(*stress, "--checker", str(checker), "--failure-dir", str(witness))
        assert check.returncode != 0 and "seed -5: checker exited with status 1" in check.stderr
        assert (witness / "checker.err").read_text() == "invalid witness\n"
        assert (witness / "actual.out").read_bytes() == b"-10\n"

        crash = scratch / "crash"
        original.write_text("int main() { return 7; }\n")
        check = run(*stress, "--failure-dir", str(crash))
        assert check.returncode != 0 and "candidate exited with status 7" in check.stderr
        assert (crash / "expected.out").is_file()

        if args.sanitize:
            sanitizer_failure = scratch / "sanitizer-failure"
            check = run("stress", "--sanitize", "--source", str(overflow), "--reference", str(reference),
                        "--generator", str(generator), "--cases", "1", "--failure-dir", str(sanitizer_failure))
            assert check.returncode != 0 and "candidate exited with status" in check.stderr, check.stderr
            assert "signed integer overflow" in (sanitizer_failure / "candidate.err").read_text()

        timeout = scratch / "timeout"
        generator.write_text("import time\ntime.sleep(10)\n")
        check = run(*stress, "--timeout", "0.2", "--failure-dir", str(timeout))
        assert check.returncode != 0 and "generator timed out" in check.stderr
        assert (timeout / "generator.err").is_file() and not (timeout / "expected.out").exists()
        check = run(*stress, "--cases", "0")
        assert check.returncode != 0 and "--cases must be positive" in check.stderr
    print("Contest CLI search, export, stress and failure reporting passed.")


if __name__ == "__main__":
    main()
