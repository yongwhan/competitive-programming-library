# Contest CLI

From a checkout or extracted release ZIP, run the tool with Python 3 and a C++17 compiler. Set `CXX` to another compiler executable if needed.

## Five-minute walkthrough: CSES School Dance

In [CSES School Dance](https://cses.fi/problemset/task/1696/), find as many disjoint pairs as possible from a list of allowed pairs. You'll run the library's bipartite matching solution on the included fixture, then check it against generated cases. Run these commands from the root of a library checkout or extracted release ZIP using a POSIX shell.

### 1. Start from the judge URL

```sh
scratch=$(mktemp -d)
workspace="$scratch/school-dance"
python3 tools/contest.py init 'https://cses.fi/problemset/task/1696/' "$workspace" --with-solution
```

The CLI looks up the judge URL in the local catalog and writes a standalone `main.cpp` and the fixture files into the new workspace.

### 2. Compile and run the fixture

```sh
c++ -std=c++17 "$workspace/main.cpp" -o "$workspace/school-dance"
"$workspace/school-dance" < "$workspace/cses_school_dance.in"
```

The reference solution prints two pairs for this fixture.

```text
2
2 1
1 2
```

The first line gives the number of pairs. Each following line names one pair. Other maximum matchings and different pair orderings can also be valid.

### 3. Run the local checker

```sh
python3 tools/contest.py check cses_school_dance --source "$workspace/main.cpp" \
  --oracle --output "$workspace/submit.cpp"
```

Look for `cses_school_dance: 48 semantic oracle cases passed.` The oracle checks that the pairs are allowed, that no participant is used twice, and that the number of pairs is optimal. When the checks pass, the CLI writes `submit.cpp` as a single file ready for CSES.

[See the verification catalog entry](verification.md#cses-school-dance) or [read the matching algorithm guide](reference/graphs/bipartite_right_matching.md).

## Find a header or judge solution

```sh
python3 tools/contest.py find wavelet frequency
python3 tools/contest.py find palindrome
```

The results show matching headers, when to use them, reference guides, submission IDs, judge links, and verification levels. Exact algorithm names and problem titles rank ahead of broader matches. Partial words of at least three characters also match. If a longer description has no direct match, search can match multiple operation or constraint concepts, use a curated operation description, or correct one misspelling in an algorithm name, alias, or problem title. Use `find --upstream` to show only adapters that can run through the pinned Library Checker workflow. Search terms can match a reference title, header path, submission ID, problem title, or operation phrases from the catalog. Try `find first value at least` or `find weights within a distance band`. You can also paste a short problem description. When there is no stronger match, search uses distinctive words and phrases from the algorithm guides to find likely candidates. Read the candidate’s input assumptions before choosing it. For operation and complexity comparisons, use the [selection guide](choose.md).

Add `--portable` to limit results to headers in the portable bundle. Add `--json` for scripts and editor integrations. JSON searches return an empty array when a query has no matches.

### Describe the operation when you do not know its name

| What you would type | Guide | Constraint to confirm |
| --- | --- | --- |
| `circumcenter coordinates of three given points` | [Circumcircle](reference/geometry/circumcircle.md) | The three points must be noncollinear to determine a unique circle. |
| `sliding gcd of the most recent entries` | [Queue with ordered aggregation](reference/data-structures/aggregate_queue.md) | Entries leave only from the front, and the fold operation is associative. |
| `first shared parent above two rooted vertices` | [Lowest common ancestor](reference/trees/lowest_common_ancestor.md) | Choose the root before building the structure. A query endpoint can be the answer. |
| `fewest edges to remove to separate source and sink` | [Flow network](reference/graphs/flow_network.md) | Use unit capacities for the edge count and recover the cut from source-side residual reachability. |

Paste a full problem URL into CLI or browser search to match its catalog entry.
Codeforces contest and problemset links resolve to the same problem. AOJ legacy
statement links and current problem pages also share a lookup.
The CLI lists only the adapters for that problem. A related problem can link to a
header guide without providing an adapter.

```sh
python3 tools/contest.py find 'https://cses.fi/problemset/task/1696/'
```

You can also look up a known judge problem ID directly. For example, `find CGL_7_C` opens the circumcircle entry. Recognized judge-ID formats require an exact catalog match. If the problem specifies a compiler constraint, add `--portable` before choosing a result. The [algorithm comparison guide](compare.md) has more examples of constraints that change the choice.


## Start a practice workspace

Use a submission ID, a judge problem ID such as `CGL_7_C` or `1696`, or an judge statement URL in `init`, `check`, or `judge`. If a problem ID or URL has several adapters, choose one of the submission IDs shown in the error. A guide may list related problems for which there is no adapter.

```sh
python3 tools/contest.py init https://cses.fi/problemset/task/1696/ /tmp/school-dance
python3 tools/contest.py check cses_school_dance --source /tmp/school-dance/main.cpp \
  --oracle --output /tmp/school-dance/submit.cpp
```

Edit `main.cpp` before running the check. The new directory contains a C++17
starter, copies of the catalog fixtures, and judge links and commands in its
README. Use `--with-solution` to start with the bundled reference adapter.
The destination must be a new directory. For interactive problems, the copied
fixtures describe the judge's hidden data and expected outcome. Run them through
the protocol judge with the submission ID.

## Build and check a standalone submission

```sh
python3 tools/contest.py check static_range_frequency --output /tmp/submit.cpp
```

The tool bundles the chosen adapter, builds it with C++17 and release flags, runs its checked-in fixtures, and writes the standalone source once every fixture passes. Use `--source main.cpp` to check your own solution against the same fixtures. Use `--timeout 20` to change the time allowance per fixture from the default of ten seconds.

Add `--sanitize` to `check` or `stress` to enable assertions, AddressSanitizer,
and UndefinedBehaviorSanitizer on a compiler with the sanitizer runtimes installed.
The standalone C++ source is the same for both builds.

Fixture comparison is exact by default. Add `--tokens` to ignore differences in whitespace. For problems with multiple valid outputs, use the catalog oracle when available. CI runs pinned Library Checker cases for the submissions marked **Upstream**. [Verification and submission catalog](verification.md)

## Validate a submission with the catalog oracle

For a submission marked **Semantic oracle**, use its built-in check on your own candidate. Building Teams, for example, can accept a different assignment from the sample answer.

```sh
python3 tools/contest.py check cses_building_teams --source main.cpp --oracle --output /tmp/submit.cpp
```

The oracle defaults to 48 reproducible cases with seed 80881. Set `--oracle-seed` and `--oracle-cases` to repeat a reported seed or test a longer run. This mode replaces the catalog's fixed fixtures. Explicit `--case` pairs still run before the generated cases, with exact or token comparison. On rejection, the tool prints the failing seed, case index, and input and output previews. The standalone file is written after all checks pass.

After a failure at seed 80881, case 17, rerun that one generated case. The generator advances to the same input and the candidate runs once. This also works for interactive judge sessions.

```sh
python3 tools/contest.py check cses_building_teams --source main.cpp --oracle \
  --oracle-seed 80881 --oracle-case 17
```

### Save a counterexample

Add `--failure-dir /tmp/cp-counterexample` to an oracle run. The directory is created on the first generated failure. It must be a new path with an existing parent. A passing run leaves it absent. The `case.json` records the submission ID, seed, index, and failure reason.

- Batch runs save the full `input.in`, candidate `actual.out`, and `stderr.txt`. For a token oracle, they also save `expected.out`. Replay that pair with `--case /tmp/cp-counterexample/input.in /tmp/cp-counterexample/expected.out --tokens`. For a semantic witness, use the recorded seed and index because there can be several correct outputs.
- Interactive runs save `judge.in`, the expected outcome, the observed `dialogue.log`, and stderr. Replay with the same submission ID and `--case /tmp/cp-counterexample/judge.in /tmp/cp-counterexample/expected.out`. The judge reads the hidden data and starts a live session.

For a fixed batch regression, copy a confirmed input and reference output to a new fixture pair named `SUBMISSION.case-name.in` and `SUBMISSION.case-name.out`. Run the reference adapter against the pair and use its exact formatting for the expected file. For problems with multiple valid answers, keep the independent oracle for candidate checking.

## Check an interactive submission

```sh
python3 tools/contest.py check cses_colored_chairs
python3 tools/contest.py check cses_inversion_sorting --source main.cpp --oracle
```

The local judge starts a live dialogue with each submission and validates query bounds, budgets, replies, and termination. For these submissions, a fixture `.in` contains hidden judge data and a paired `.out` records the expected result or valid answer set. Only the judge's opening message and replies reach the program. Use `--case` with a submission ID to replay your own pair, or `--oracle` to run the generated dialogues. `--timeout` limits the whole dialogue.

## Check samples from a new problem

Use a source file and one or more input and expected output pairs. This works offline with problems outside the catalog.

```sh
python3 tools/contest.py check --source main.cpp \
  --case sample1.in sample1.out --case sample2.in sample2.out \
  --output /tmp/submit.cpp
```

The tool compiles the bundled program once and checks each pair in order. Use a literal include such as `#include "graphs/shortest_paths.hpp"` or `#include <graphs/shortest_paths.hpp>` for a maintained header. Conditional includes stay inside their branches. Comments and C++ line continuations are supported in source directives. With a submission ID, custom cases run after that problem's catalog fixtures. The standalone file is written only after every case passes.

## Stress-test against a slow solution

Write a small Python generator that prints one valid input to standard output. The CLI passes a decimal seed as its only argument. Seed the generator explicitly so the same seed reproduces the input.

```python
import random
import sys

rng = random.Random(int(sys.argv[1]))
values = [rng.randint(-10, 10) for _ in range(rng.randint(1, 12))]
print(len(values))
print(*values)
```

Write a slow C++ reference that reads this same format, then compare it with your candidate.

```sh
python3 tools/contest.py stress --source main.cpp --reference brute.cpp \
  --generator gen.py --seed 1000 --cases 200 --failure-dir /tmp/sum-failure
```

The tool bundles and compiles both C++ programs once. Each seed generates a fresh input and runs the reference before the candidate. By default the tool compares bytes. Add `--tokens` if whitespace differences are acceptable.

For problems with multiple valid outputs, pass `--checker checker.py` in place of `--tokens`. The checker receives three file paths in order: generated input, candidate output, and reference output. Exit with status zero to accept the candidate output. For example, a shortest-path checker can validate the candidate's edges and compare its total weight with the reference distance. The failure directory includes the checker's stdout and stderr if it rejects the output or times out.

The first mismatch, timeout, or nonzero exit saves the input and available outputs, stderr, the seed, and the failure reason in a new directory. Replay that seed with `--seed SEED --cases 1` and a new failure directory. The per-process timeout defaults to ten seconds.

## Verify with a judge checker

Use the Library Checker checkout and prerequisites from the [practice guide](practice.md) for submissions marked **Upstream**.

```sh
python3 tools/contest.py judge bipartitematching --upstream /path/to/library-checker-problems --source main.cpp
```

This bundles your source, generates the upstream cases, and passes your output and the reference answer to the judge checker. The checker can accept any valid output. Custom programs have a ten-second limit per case. Omit `--source` to run the included adapter.

Keep the [printable C++17 reference](codebook.md) handy for repeated lookups. Run `python3 benchmarks/contest_workflow.py` to measure ranked search and checked submission builds. Use `--search-only --baseline /path/to/earlier-checkout` to compare the rankings alone.
