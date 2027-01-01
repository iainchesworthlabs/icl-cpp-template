# SPDX-License-Identifier: GPL-3.0-or-later
add_executable(icl_template_profiling_tests test_profiling.cpp)
target_link_libraries(icl_template_profiling_tests
    PRIVATE icl_template::profiling Catch2::Catch2WithMain icl::warnings icl::coverage)
catch_discover_tests(icl_template_profiling_tests PROPERTIES LABELS unit)
