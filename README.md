# Competitive Programming Library

C++ reference implementations and contest snippets for data structures, graphs, strings, geometry, and dynamic programming. Start with the C++17 release for runnable examples, or use the historical index to find the older standalone programs.

**[Build and check CSES School Dance](docs/contest.md#five-minute-walkthrough-cses-school-dance)** with C++17 in five minutes.

| What you need | Start here |
| --- | --- |
| Check what you can reuse | [License map](#license) |
| Find code for a contest problem | [Search by operation or judge URL](https://yongwhan.github.io/competitive-programming-library/) |
| Choose between similar algorithms | [Compare their constraints and costs](docs/compare.md) |
| Learn an unfamiliar topic | [Start with a practice checkpoint](docs/learning-path.md) |
| Prepare for a paper-only contest | [Get the booklet and rehearse typing it](docs/paper-practice.md) |
| Follow the Spring 2027 textbook | [Companion code and reproducible checks](textbook/spring-2027/) |

## Use it in a contest

Paste a judge URL into the [searchable C++17 codebook](https://yongwhan.github.io/competitive-programming-library/) to download the matching standalone C++, fixture input, and expected output. Search by operation to compare implementations and constraints.

1. Find a header from the [selection guide](docs/choose.md), [API reference](docs/headers.md), or CLI. To try the bundled School Dance solution, run these commands in a POSIX shell from the root of a checkout or extracted release ZIP.

   ```sh
   scratch=$(mktemp -d "${TMPDIR:-/tmp}/cp-library.XXXXXXXX")
   workspace="$scratch/school-dance"
   python3 tools/contest.py init https://cses.fi/problemset/task/1696/ "$workspace" --with-solution
   ```

2. Check the bundled solution against the local oracle. To practice from a starter file, omit `--with-solution` and write your solution before checking. For more checks, [stress-test against a slow reference](docs/contest.md#stress-test-against-a-slow-solution) or [run the upstream judge checker](docs/contest.md#verify-with-a-judge-checker).

   ```sh
   python3 tools/contest.py check cses_school_dance --source "$workspace/main.cpp" \
     --oracle --output "$workspace/submit.cpp"
   ```

3. Get the [verified ZIP and PDFs from the codebook](https://yongwhan.github.io/competitive-programming-library/) for offline use. The ZIP includes searchable `codebook.html`, full and portable single-header builds, and prebundled judge solutions. The [print guide](docs/codebook.md#compact-icpc-booklet) covers the A4 and US Letter references. The [paper drills](docs/paper-practice.md) check code typed from the booklet. [Tagged versions](https://github.com/yongwhan/competitive-programming-library/releases) · [Published ZIP checks](https://github.com/yongwhan/competitive-programming-library/actions/workflows/verify-published-zip.yml)

## Use it in a C++17 project

Compile with `-Iinclude` and include only the headers you need. This [connectivity example](examples/dynamic_connectivity.cpp) prints `true` and `false` on separate lines.

```sh
c++ -std=c++17 -Iinclude examples/dynamic_connectivity.cpp -o /tmp/cp-connectivity
/tmp/cp-connectivity
```

For other workflows, see the [CMake target](docs/cmake.md), [VS Code snippets](docs/editor.md), and [release guide](docs/releases.md). Bundle a solution directly with `python3 tools/bundle.py --source main.cpp -o /tmp/submit.cpp`.

## Learn and verify

- Try **Algorithm practice** in the [codebook](https://yongwhan.github.io/competitive-programming-library/), then follow the [learning paths and self-checks](docs/learning-path.md), work through the [practice tracks](docs/practice-tracks.md), or look up problems by algorithm in the [practice guide](docs/practice.md).
- See which regression tests and judges cover each header in the [verification catalog](docs/verification.md). Run `CXX=c++ bash tests/run.sh` for all maintained checks, add `--jobs 4` to run independent C++ checks concurrently, or add `--header data-structures/static_range_minimum.hpp` for one header.
- Use the [benchmarks](benchmarks/README.md) to reproduce time and memory measurements. Use the [verification workflow](https://github.com/yongwhan/competitive-programming-library/actions/workflows/verify.yml) to find CI results and branch ZIPs.
- Build a local ZIP with `python3 tools/package.py /tmp/cp-library.zip` or export the standalone sample submissions with `python3 tools/catalog.py export /tmp/cp-submissions`.

### Why an empty rectangle needs an early return

Take a one-row grid `[-INT64_MAX, INT64_MAX, 1]`. For `sum(1, 1, 1, 3)`, the top and bottom bounds coincide, so the answer is zero. The prefix-sum formula would evaluate `1 - (-INT64_MAX)` before subtracting the matching terms. That intermediate exceeds the range of `int64_t` even though every prefix fits. The grid routines validate the bounds and return zero before doing any prefix arithmetic. See the [regression case](https://github.com/yongwhan/competitive-programming-library/blob/a335016cc1648202991dc3d960e0002eb2b2369c/tests/range_query_structures.cpp#L33-L46) and [fix in PR #129](https://github.com/yongwhan/competitive-programming-library/pull/129).

## Directory layout

| Path | Contents |
| --- | --- |
| `include/` | Public C++17 headers grouped by topic |
| `examples/` | Worked examples and judge adapters for Library Checker, CSES, AOJ, AtCoder, and UVa |
| `tests/`, `benchmarks/` | Verification, fixtures, and reproducible workloads |
| `tools/`, `docs/` | Submission and packaging tools, API guidance, and source notes |
| [`legacy/`](legacy/) | Historical snippets and contest templates, grouped by topic |

The packaging tool adds the generated `cp.hpp` at the root of the ZIP and prebundled judge solutions under `submissions/`.

## License

| Material | Reuse terms |
| --- | --- |
| Maintained C++17 headers and examples (`include/`, `examples/`), including the generated `cp.hpp`, `cp-portable.hpp`, and `submissions/` in the release ZIP | [MIT license](LICENSES/MIT.txt). The license also covers the maintained benchmarks, tests, and release documentation. |
| Historical snippets (`legacy/`), available in the repository | Each file retains its own terms. Start with the [per-file audit](https://github.com/yongwhan/competitive-programming-library/blob/master/docs/legacy-audit.md), then check the file's notices and the cited upstream terms. The [source notes](https://github.com/yongwhan/competitive-programming-library/blob/master/docs/provenance.md) record attribution evidence and unresolved reuse terms. |

The maintained release ZIP excludes `legacy/`.

## Historical snippets

Browse the [algorithm index](docs/index.md) for descriptive names, topic folders, and a lookup from the former root filenames. The [v1.1.0 source tree](https://github.com/yongwhan/competitive-programming-library/tree/v1.1.0) provides the earlier paths.

## Run a historical example

This disjoint-set example uses the standalone program in [the disjoint-set program](legacy/data-structures/disjoint_set.cpp). A line beginning with `0` joins two elements. A line beginning with `1` asks whether they are connected.

```sh
g++ -std=gnu++17 legacy/data-structures/disjoint_set.cpp -o /tmp/cp-union-find
printf '4 5\n1 1 2\n0 1 2\n0 2 3\n1 1 3\n1 1 4\n' | /tmp/cp-union-find
```

The answers are `NO`, `YES`, and `NO`. Run `bash tests/smoke.sh` to check this example, the historical KMP demonstration, and the original data-structure tests. The C++17 release suite uses `tests/run.sh`. Set `CXX` if GNU GCC is installed under a versioned binary name.

Entries have different input conventions and dependencies. Some have a `main` function and some require caller-provided data or helpers. Check the source before combining snippets. See [source notes](docs/provenance.md) for known attributions and review status.

[Teaching material](https://github.com/yongwhan/competitive-learning) · [Practice solutions](https://github.com/yongwhan/competitive-programming-solutions)
