# Competitive Programming: Beyond the Basics

Companion C++17 code for the Spring 2027 textbook by Josh Alman and
Christian Yongwhan Lim. Paths under `library/` and
`overleaf-upload-95-plus/course/reference/` match the paths cited in the
manuscript. Compile a solution with `-std=c++17 -I.` from this directory.
Read the applicable header for indexing, arithmetic bounds, and input
preconditions. Some exact geometry and numerical routines use Boost
Multiprecision. Several headers use the GCC/Clang `__int128` extension.

## Quick start

From the repository root, change into `textbook/spring-2027`.
From the companion ZIP, change into `spring-2027` directly.
Both layouts support the commands below.

## Start with Chapter 3

The [Chapter 3 headers](overleaf-upload-95-plus/course/reference) include:

- [Affine lines](overleaf-upload-95-plus/course/reference/cht_reference.h) for the hull and Li Chao exercises.
- [Fixed-layer search and reconstruction](overleaf-upload-95-plus/course/reference/dnc_dp_reference.h) for Monge partitioning.
- [Bounded-knapsack witnesses](overleaf-upload-95-plus/course/reference/bounded_knapsack_witness.h) for exact weights and tie-breaking. Use `bounded_knapsack_choices` for full parent storage or `bounded_knapsack_checkpoint_choices` to replay blocks with reduced storage. Both prefer fewer copies of the latest item on a value tie. For `m` items, a block size near `sqrt(m)` uses `O((W+1) sqrt(m))` workspace and `O(m(W+1))` time.
- [Path-matching penalty recovery](overleaf-upload-95-plus/course/reference/path_matching_penalty.h) for exact cardinality.
- [Signed blocks](overleaf-upload-95-plus/course/reference/signed_block_dp_reference.h) for affine candidates that expire.
- [Signed partition layers](overleaf-upload-95-plus/course/reference/signed_exact_layers.h) for the exercise on invalid monotone pruning.

[Cascaded range counts](overleaf-upload-95-plus/course/reference/cascaded_range_counts.h)
implements Chapter 4’s static queries on up to 200,000 positions.
Position and value intervals are half-open. An empty position interval or
a value interval with `low >= high` returns zero. The upper value bound
is excluded even when it is `INT_MAX`. Build in O(n log(n+1)) time and
space and answer each query in O(log(n+1)) time. Run
`python3 test_cascaded_range_counts.py` for the independent regression.

The [library](library) also covers range queries, graph algorithms,
geometry, number theory, formal series, and strings.

Run the existing library stress suite with GCC or Clang:

```sh
bash library/run_tests.sh
```

Run the Chapter 3 companion checks with Python 3 and Clang:

```sh
python3 test_monge_reconstruction.py
python3 test_bounded_knapsack_witness.py
python3 test_path_matching_penalty.py
python3 test_signed_block_dp.py
python3 test_dp_method_diagnostic.py
```

For the Chapter 2 exact orientation predicate, run
`python3 test_dyadic_orientation.py`. The oracle checks both the
certified floating-point signs and the exact fallback against Python
rational arithmetic. If Boost is outside the compiler's include search
path, pass `--boost-include /path/to/boost/include`.

These are local oracle checks and regressions. Some handwritten
listings in the book are independent examples with their own contracts.

The [wavelet matrix reference](overleaf-upload-95-plus/course/reference/wavelet_reference.h)
includes the Chapter 4 endpoint arithmetic checks. Verify it with
`python3 test_wavelet.py`.

For Chapter 15, run `python3 test_rotation_and_squares.py` to check
minimum rotation, square groups, and occurrence counts against direct
oracles. For either test, use `--compiler g++ --release` for an
optimized GCC build.

The Spring companion workflow checks the Chapter 3 references, the
wavelet matrix, and the string examples with Clang sanitizers and
optimized GCC. The manuscript release separately records evidence
for printed listings.
