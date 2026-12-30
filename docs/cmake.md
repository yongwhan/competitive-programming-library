# Use the library from CMake

The optional CMake target `cp::library` supplies the include directory and C++17 requirement. The headers also work with a direct `-Iinclude` build or the single-file bundler.

## Compiler support

| Target | Checked entry points |
| --- | --- |
| Linux GCC and Clang | Full header, example, and submission suite. The package also checks the portable header. |
| macOS Apple Clang | Focused verification, CMake installation, and the portable header. |
| Windows MSVC x64 | Strict C++17 portable bundle and unpacked ZIP clients. CI builds connectivity, lazy range updates, and modular convolution against a relocated install. |

The full `cp.hpp` requires the 128-bit integer extension used by six geometry headers. The [verification catalog](verification.md) marks every affected header and its dependent headers. Use `cp-portable.hpp` from the release ZIP or generate it with `python3 tools/bundle.py --portable -o cp-portable.hpp`. You can also include individual topic headers.

## Source checkout or extracted ZIP

Place the library under `external/cp` in your project and add the following to your `CMakeLists.txt` after declaring your project.

```cmake
add_subdirectory(external/cp)
add_executable(solution main.cpp)
target_link_libraries(solution PRIVATE cp::library)
```

## Installed headers

From the library directory, configure and install with CMake 3.15 or newer.

```sh
cmake -S . -B build
cmake --install build --prefix /path/to/cp-library
```

Use `find_package(competitive_programming_library 1.40 CONFIG REQUIRED)` in place of `add_subdirectory` in the consumer. Configure the consumer with `-DCMAKE_PREFIX_PATH=/path/to/cp-library` to locate the installation. An exact version request such as `1.40.0 EXACT` pins the installed release. Compatible version requests accept newer versions within the same major series.

In both cases, include headers using their existing topic paths, such as `#include "data-structures/disjoint_set.hpp"`. Run `bash tests/cmake_consumer.sh` to check source and relocated installation usage.
