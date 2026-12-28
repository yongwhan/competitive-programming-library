# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.15)
project(cp_consumer LANGUAGES CXX)

if(DEFINED CP_SOURCE_DIR)
    add_subdirectory("${CP_SOURCE_DIR}" cp-library)
else()
    find_package(competitive_programming_library "${CP_EXPECTED_VERSION}" EXACT CONFIG REQUIRED)
endif()

enable_testing()
add_executable(cp_consumer ../../examples/dynamic_connectivity.cpp)
target_link_libraries(cp_consumer PRIVATE cp::library)
add_test(NAME cp_consumer COMMAND cp_consumer)
set_tests_properties(cp_consumer PROPERTIES PASS_REGULAR_EXPRESSION "true[\r\n]+false")
