# Contest CLI

From a checkout or extracted release ZIP, run the tool with Python 3 and a C++17 compiler. Set `CXX` to another compiler executable if needed.

## Find a header or judge solution

```sh
python3 tools/contest.py find wavelet frequency
python3 tools/contest.py find palindrome
```

The results show matching headers, reference guides, submission IDs, judge links, and verification levels. Exact algorithm names and problem titles rank ahead of broader matches. Partial words of at least three characters also match. If a longer description has no direct match, search can match multiple operation or constraint concepts, use a curated operation description, or correct one misspelling in an algorithm name, alias, or problem title. Use `find --upstream` to show only adapters that can run through the pinned Library Checker workflow. Search terms can match a reference title, header path, submission ID, problem title, or operation phrases from the catalog. Try `find first value at least` or `find weights within a distance band`. For operation and complexity comparisons, use the [selection guide](choose.md).

Add `--portable` to limit results to headers in the portable bundle. Add `--json` for scripts and editor integrations. JSON searches return an empty array when a query has no matches.

## Build and check a standalone submission

```sh
python3 tools/contest.py check static_range_frequency --output /tmp/submit.cpp
```

The tool bundles the chosen adapter, builds it with C++17 and release flags, runs its checked-in fixtures, and writes the standalone source once every fixture passes. Use `--source main.cpp` to check your own solution against the same fixtures. Use `--timeout 20` to change the time allowance per fixture from the default of ten seconds.

Fixture comparison is exact by default. Add `--tokens` to ignore differences in whitespace. For problems with multiple valid outputs, use the catalog oracle when available. CI runs pinned Library Checker cases for the submissions marked **Upstream**. [Verification and submission catalog](verification.md)

## Validate a submission with the catalog oracle

For a submission marked **Semantic oracle**, use its built-in check on your own candidate. Building Teams, for example, can accept a different assignment from the sample answer.

```sh
python3 tools/contest.py check cses_building_teams --source main.cpp --oracle --output /tmp/submit.cpp
```

The oracle runs 48 reproducible, locally generated cases and validates the result. This mode replaces the catalog's fixed fixtures. Explicit `--case` pairs still run before the generated cases, with exact or token comparison. On rejection, the tool prints the failing seed, case index, and input and output previews. The standalone file is written after all checks pass.

## Check samples from a new problem

Use a source file and one or more input and expected output pairs. This works offline with problems outside the catalog.

```sh
python3 tools/contest.py check --source main.cpp \
  --case sample1.in sample1.out --case sample2.in sample2.out \
  --output /tmp/submit.cpp
```

The tool compiles the bundled program once and checks each pair in order. Write maintained includes as single-line quoted directives such as `#include "graphs/shortest_paths.hpp"`. Conditional includes stay inside their branches. With a submission ID, custom cases run after that problem's catalog fixtures. The standalone file is written only after every case passes.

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
