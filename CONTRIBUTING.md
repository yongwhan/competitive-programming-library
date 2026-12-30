# Contributing

For a wrong result, open an [issue](https://github.com/yongwhan/competitive-programming-library/issues/new) with the header name, compiler and version, smallest failing input, expected result, and actual result. Point to the relevant input contract in the [header guide](docs/headers.md) if one exists.

For a patch, add a focused regression check and run `CXX=c++ tests/run.sh`. Use `tests/run.sh --header TOPIC/NAME.hpp` during iteration. Add `--jobs 4` to run independent C++ checks concurrently. Changes to historical snippets should identify their source and applicable terms. The [MIT license](LICENSES/MIT.txt) applies to the maintained release code and its support files. See the [historical source notes](docs/provenance.md) for the legacy collection.

For a new maintained header, document the API, complexity, input constraints, edge behavior, and a problem that exercises it. Use self-contained standard C++17 headers. Add a deterministic regression or comparison against a simpler reference algorithm, and link the header in the [header guide](docs/headers.md). Put local library includes at file scope, outside conditional preprocessor blocks other than the header guard, so the single-file bundler can follow them.

For a new public header, add a row in `tests/catalog.json` with regression functions and at least one complete submission. A submission needs a problem link, a primary input/output fixture under `tests/fixtures/`, and a source file under `examples/library-checker/` or `examples/judges/`. Add an upstream problem path for Library Checker so CI runs its pinned checker. Regenerate the matrix with `python3 tools/catalog.py render > docs/verification.md`, then run `tests/run.sh`.

Add a guide under `docs/reference/` with the same topic and stem as the header, and link it in `docs/headers.md`. Include the API, a correctness sketch, a standalone C++ example with its expected output, and contest edge cases. CI compiles the example from the Markdown and checks that every public header has a guide.

Add an `intents` entry in the catalog when contestants are likely to describe an operation without naming the algorithm. Include the constraint or action that distinguishes it, such as “matrix determinant for a composite modulus.” Keep conventional names and acronyms in `keywords`. For broadly reusable concept aliases, use a matching `concepts` tag from `tools/discovery.py`. Include only concepts that describe the header’s operations or supported constraints.

When you add a guide or edit its title, introduction, API, or correctness sketch, regenerate the CLI lookup index with `python3 tools/discovery.py > tools/search_reference.json`. CI checks that the index matches the guides and catalog and that the CLI and offline codebook scores agree. The index ships in the release ZIP.
