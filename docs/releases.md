# Releases and verification

Take the ZIP, booklet, or exact printed source from the [latest GitHub release](https://github.com/yongwhan/competitive-programming-library/releases/latest). For a specific commit, download the corresponding artifacts from [Verify library](https://github.com/yongwhan/competitive-programming-library/actions/workflows/verify.yml).

| Asset | Use |
| --- | --- |
| `cp-library-vVERSION.zip` | C++17 headers, complete standalone submissions, offline codebook, CLI, VS Code snippets, and CMake install files |
| `icpc-reference-a4.pdf`, `icpc-reference-letter.pdf` | General team booklet with page index and shared preamble |
| `icpc-geometry-a4.pdf`, `icpc-geometry-letter.pdf` | Optional geometry and numerical booklet |
| `icpc-reference-source.hpp`, `icpc-geometry-source.hpp` | Exact C++ printed in each booklet. Older releases call the general source `icpc-source.hpp`. |
| `SHA256SUMS` | Digests for the files distributed together |

Start by compiling the connectivity example from the extracted ZIP or a fresh checkout.

```sh
c++ -std=c++17 -Iinclude examples/dynamic_connectivity.cpp -o /tmp/cp-connectivity
/tmp/cp-connectivity
CXX=c++ tests/run.sh --header data-structures/static_range_minimum.hpp
```

The example prints `true` and then `false`. The focused check compiles one public header on its own, runs its regression translation units and guide example, and verifies its bundled adapters. Run `tests/run.sh` without arguments for the full local suite. See [CMake installation](cmake.md) for version selection and [compiler support](cmake.md#compiler-support) for the portable bundle.

## Build version-matched assets

Use a checkout whose `VERSION` agrees with the intended tag. The generated ZIP stores that metadata as `VERSION.txt` to avoid a collision with the C++ standard header `<version>` on case-insensitive filesystems. From that checkout, install ReportLab in a Python environment and stage the artifacts.

```sh
python3 -m pip install reportlab
python3 tools/release_bundle.py /tmp/cp-release
(cd /tmp/cp-release && shasum -a 256 -c SHA256SUMS)
```

Use a new output directory for each build. The compiler and checker jobs validate the [catalog’s evidence](verification.md), and the print jobs compile the exact exported listings. The stage command creates local assets for review. Publishing uses the repository's normal release workflow.
