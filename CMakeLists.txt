# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.15)
set(CP_VERSION_FILE "${CMAKE_CURRENT_SOURCE_DIR}/VERSION")
if(NOT EXISTS "${CP_VERSION_FILE}")
    set(CP_VERSION_FILE "${CMAKE_CURRENT_SOURCE_DIR}/VERSION.txt")
endif()
file(STRINGS "${CP_VERSION_FILE}" CP_VERSION LIMIT_COUNT 1)
project(competitive_programming_library VERSION "${CP_VERSION}" LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
add_library(cp_library INTERFACE)
add_library(cp::library ALIAS cp_library)
set_target_properties(cp_library PROPERTIES EXPORT_NAME library)
target_compile_features(cp_library INTERFACE cxx_std_17)
target_include_directories(cp_library INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)

install(TARGETS cp_library EXPORT cp_library_targets)
install(DIRECTORY include/ DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}" FILES_MATCHING PATTERN "*.hpp")
install(FILES LICENSES/MIT.txt
    DESTINATION "${CMAKE_INSTALL_DATADIR}/competitive_programming_library"
    RENAME LICENSE
)
install(EXPORT cp_library_targets
    FILE competitive_programming_libraryConfig.cmake
    NAMESPACE cp::
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/competitive_programming_library"
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/competitive_programming_libraryConfigVersion.cmake"
    VERSION "${PROJECT_VERSION}"
    COMPATIBILITY SameMajorVersion
    ARCH_INDEPENDENT
)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/competitive_programming_libraryConfigVersion.cmake"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/competitive_programming_library"
)
