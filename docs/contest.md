# Contest CLI

From a checkout or extracted release ZIP, run the tool with Python 3 and a C++17 compiler. Set `CXX` to another compiler executable if needed.

## Find a header or judge solution

```sh
python3 tools/contest.py find wavelet frequency
python3 tools/contest.py find palindrome
```

The results show matching headers, reference guides, submission IDs, and judge links. Search terms can match a reference title, header path, submission ID, or problem title. For operation and complexity comparisons, use the [selection guide](choose.md).

## Build and check a standalone submission

```sh
python3 tools/contest.py check static_range_frequency --output /tmp/submit.cpp
```

The tool bundles the chosen adapter, builds it with C++17 and release flags, runs its checked-in fixtures, and writes the standalone source once every fixture passes. Use `--source main.cpp` to check your own solution against the same fixtures. Use `--timeout 20` to change the time allowance per fixture from the default of ten seconds.

Fixture comparison is exact. For problems with multiple valid outputs, use the judge’s checker for semantic validation. CI runs pinned Library Checker cases for the submissions marked **Upstream**. [Verification and submission catalog](verification.md)
