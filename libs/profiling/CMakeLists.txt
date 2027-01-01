# SPDX-License-Identifier: GPL-3.0-or-later

# icl_template::profiling: Tracy's zones and the switch that starts the profiler (docs/profiling.md). With
# ICL_ENABLE_TRACY off the zones are empty and Tracy need not be installed. The choice is a directory and a source file,
# not a macro: tracy/ or none/ for icl_template/profiling/zones.hpp, control_tracy.cpp or control_none.cpp.
if(ICL_ENABLE_TRACY AND NOT ICL_TRACY_IN_PROCESS)
    set(profiling_variant tracy)
else()
    set(profiling_variant none)
endif()

# Whether a program starts the profiler without being asked: in a Debug build, and in no other.
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/on_by_default.hpp"
    CONTENT "#pragma once\ninline constexpr bool ON_BY_DEFAULT = $<IF:$<CONFIG:Debug>,true,false>;\n")

add_library(icl_template_profiling STATIC
    src/switch.cpp
    "src/control_${profiling_variant}.cpp")
add_library(icl_template::profiling ALIAS icl_template_profiling)
target_include_directories(icl_template_profiling
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/${profiling_variant}>"
    PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>")
target_compile_features(icl_template_profiling PUBLIC cxx_std_23)
# MSVC calls std::getenv unsafe.
target_compile_definitions(icl_template_profiling PRIVATE _CRT_SECURE_NO_WARNINGS)
# icl::tracy is PUBLIC: the zones of a target that links this one are Tracy's macros and need its headers.
target_link_libraries(icl_template_profiling
    PUBLIC icl::tracy
    PRIVATE icl::warnings icl::hardening icl::coverage)

if(ICL_TEMPLATE_BUILD_TESTS)
    add_subdirectory(tests)
endif()
