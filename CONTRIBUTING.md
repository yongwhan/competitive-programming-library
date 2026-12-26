# Contributing

For a wrong result, open an [issue](https://github.com/yongwhan/competitive-programming-library/issues/new) with the header name, compiler and version, smallest failing input, expected result, and actual result. Point to the relevant input contract in the [header guide](docs/headers.md) if one exists.

For a patch, add a focused regression check and run `CXX=c++ tests/run.sh`. Changes to historical snippets should identify their source and applicable terms. The [MIT license](LICENSES/MIT.txt) applies to the maintained release code and its support files. See the [historical source notes](docs/provenance.md) for the legacy collection.

For a new maintained header, document the API, complexity, input constraints, edge behavior, and a problem that exercises it. Use self-contained standard C++17 headers. Add a deterministic regression or comparison against a simpler reference algorithm, and link the header in the [header guide](docs/headers.md). Put local library includes at file scope, outside conditional preprocessor blocks other than the header guard, so the single-file bundler can follow them.
