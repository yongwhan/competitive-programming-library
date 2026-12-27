# Use the library from CMake

The optional CMake target `cp::library` supplies the include directory and C++17 requirement. The headers also work with a direct `-Iinclude` build or the single-file bundler.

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

Use `find_package(competitive_programming_library CONFIG REQUIRED)` in place of `add_subdirectory` in the consumer. Configure the consumer with `-DCMAKE_PREFIX_PATH=/path/to/cp-library` to locate the installation.

In both cases, include headers using their existing topic paths, such as `#include "data-structures/disjoint_set.hpp"`. Run `bash tests/cmake_consumer.sh` to check source and relocated installation usage.
