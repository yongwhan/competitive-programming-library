# C++17 library for the Spring 2027 textbook

See the [companion guide](../README.md) for the Chapter 3 material,
dependencies, and instructions for compiling a solution.

| Directory | Contents |
| --- | --- |
| `ds/` | Range queries and disjoint sets |
| `geometry/` | Exact predicates, hulls, and geometric algorithms |
| `graph/` | Flow, matching, tree queries, and graph decompositions |
| `math/` | Number theory, transforms, recurrences, and series |
| `strings/` | Pattern matching, suffix structures, and palindromes |

Run `bash run_tests.sh` to compile and run the adjacent test drivers, or
`bash run_tests.sh graph` for one topic. Set `CXX` to select the compiler.
The chapter-specific harnesses in the companion root test additional headers.
