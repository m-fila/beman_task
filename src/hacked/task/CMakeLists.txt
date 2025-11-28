# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

add_library(hacked.task STATIC)
add_library(hacked::task ALIAS hacked.task)

target_sources(hacked.task PRIVATE task.cpp)

file(
    GLOB DETAIL_HEADERS
    "${PROJECT_SOURCE_DIR}/include/hacked/task/detail/*.hpp"
)

target_sources(
    hacked.task
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS ${PROJECT_SOURCE_DIR}/include
            FILES
                ${PROJECT_SOURCE_DIR}/include/hacked/task/task.hpp
                ${DETAIL_HEADERS}
)

set_target_properties(hacked.task PROPERTIES VERIFY_INTERFACE_HEADER_SETS ON)
target_link_libraries(hacked.task PUBLIC beman::execution)

install(
    TARGETS hacked.task
    EXPORT hacked.task
    DESTINATION $<$<CONFIG:Debug>:debug/>${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION $<$<CONFIG:Debug>:debug/>${CMAKE_INSTALL_BINDIR}
    FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
