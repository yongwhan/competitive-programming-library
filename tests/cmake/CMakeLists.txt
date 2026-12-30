# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.15)
project(cp_consumer LANGUAGES CXX)

if(DEFINED CP_SOURCE_DIR)
    add_subdirectory("${CP_SOURCE_DIR}" cp-library)
else()
    find_package(competitive_programming_library "${CP_EXPECTED_VERSION}" EXACT CONFIG REQUIRED)
endif()

enable_testing()
function(add_consumer example expected)
    add_executable("${example}" "../../examples/${example}.cpp")
    target_link_libraries("${example}" PRIVATE cp::library)
    add_test(NAME "${example}" COMMAND "${example}")
    set_tests_properties("${example}" PROPERTIES PASS_REGULAR_EXPRESSION "${expected}")
endfunction()

add_consumer(dynamic_connectivity "true[\r\n]+false")
add_consumer(lazy_segment_tree_affine "Middle sum 16[\r\n]+Total 29")
add_consumer(modular_convolution_dice "2 1[\r\n]+3 2[\r\n]+4 3[\r\n]+5 2[\r\n]+6 1")
