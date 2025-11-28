# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

cmake_minimum_required(VERSION 3.25)

project(
    hacked.task # CMake Project Name, which is also the name of the top-level
    # targets (e.g., library, executable, etc.).
    DESCRIPTION "A (hacked) Beman library task (coroutine task)"
    LANGUAGES CXX
)

enable_testing()

# [CMAKE.SKIP_TESTS]
option(
    HACKED_TASK_BUILD_TESTS
    "Enable building tests and test infrastructure. Default: ON. Values: { ON, OFF }."
    ${PROJECT_IS_TOP_LEVEL}
)
#set(HACKED_TASK_BUILD_TESTS FALSE)

# [CMAKE.SKIP_EXAMPLES]
option(
    HACKED_TASK_BUILD_EXAMPLES
    "Enable building examples. Default: ON. Values: { ON, OFF }."
    ${PROJECT_IS_TOP_LEVEL}
)

include(FetchContent)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(TARGETS_EXPORT_NAME ${CMAKE_PROJECT_NAME}Targets)

FetchContent_Declare(
    execution
    # SOURCE_DIR ${CMAKE_SOURCE_DIR}/../execution
    GIT_REPOSITORY https://github.com/bemanproject/execution
    GIT_TAG a5843eb
)
FetchContent_MakeAvailable(execution)

add_subdirectory(src/hacked/task)

if(HACKED_TASK_BUILD_TESTS)
    add_subdirectory(tests/hacked/task)
endif()

if(HACKED_TASK_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# This will be used to replace @PACKAGE_cmakeModulesDir@
set(cmakeModulesDir cmake/hacked)
configure_package_config_file(
    cmake/Config.cmake.in
    HackedTaskConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/hacked/task/
    PATH_VARS cmakeModulesDir
    NO_SET_AND_CHECK_MACRO
    NO_CHECK_REQUIRED_COMPONENTS_MACRO
)

install(
    FILES ${CMAKE_CURRENT_BINARY_DIR}/HackedTaskConfig.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/hacked/task/
    COMPONENT HACKED_TASK_development
)
