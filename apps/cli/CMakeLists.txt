# SPDX-License-Identifier: GPL-3.0-or-later
add_executable(icl_template_cli src/main.cpp)
set_target_properties(icl_template_cli PROPERTIES OUTPUT_NAME icl-template)
target_link_libraries(icl_template_cli
    PRIVATE icl_template::core icl_template::profiling icl::warnings icl::hardening icl::coverage)

install(TARGETS icl_template_cli RUNTIME DESTINATION bin)

if(ICL_ENABLE_TRACY)
    # Tracy's licence goes with the program that contains it.
    include(IclNotices)
    icl_generate_notices(OUTPUT "${CMAKE_BINARY_DIR}/THIRD_PARTY_NOTICES.txt" NAME "${ICL_TEMPLATE_DISPLAY_NAME}" PACKAGES tracy)
    install(FILES "${CMAKE_BINARY_DIR}/THIRD_PARTY_NOTICES.txt" DESTINATION share/doc/icl-template)
endif()

if(ICL_TEMPLATE_BUILD_TESTS)
    # Integration tests run the real executable.
    add_test(NAME cli.version COMMAND icl_template_cli --version)
    set_tests_properties(cli.version PROPERTIES
        LABELS integration
        PASS_REGULAR_EXPRESSION "^icl-template ${PROJECT_VERSION}")
    add_test(NAME cli.greets COMMAND icl_template_cli Ada)
    set_tests_properties(cli.greets PROPERTIES
        LABELS integration
        PASS_REGULAR_EXPRESSION "Hello, Ada, from ")
    add_test(NAME cli.rejects_extra_arguments COMMAND icl_template_cli one two)
    set_tests_properties(cli.rejects_extra_arguments PROPERTIES LABELS integration WILL_FAIL TRUE)
    add_test(NAME cli.rejects_a_wrong_wait COMMAND icl_template_cli --profile-wait=soon Ada)
    set_tests_properties(cli.rejects_a_wrong_wait PROPERTIES LABELS integration WILL_FAIL TRUE)

    # The profiler: nothing about it unless it is asked for, by the option or the environment.
    add_test(NAME cli.no_profile_wins COMMAND icl_template_cli --no-profile Ada)
    add_test(NAME cli.profile_option COMMAND icl_template_cli --profile --profile-wait=0 Ada)
    add_test(NAME cli.profile_environment COMMAND icl_template_cli Ada)
    set_tests_properties(cli.no_profile_wins cli.profile_option cli.profile_environment PROPERTIES LABELS integration)
    set_tests_properties(cli.version cli.greets cli.no_profile_wins PROPERTIES FAIL_REGULAR_EXPRESSION "profiling:")
    if(ICL_ENABLE_TRACY)
        set(profile_answer "profiling: a Tracy profiler on this computer can connect")
    else()
        set(profile_answer "profiling: this build has no profiler in it")
    endif()
    set_tests_properties(cli.profile_option cli.profile_environment PROPERTIES PASS_REGULAR_EXPRESSION "${profile_answer}")

    # A Debug build starts the profiler by itself. The tests run many programs at once, which would compete for its port.
    set_tests_properties(cli.version cli.greets cli.rejects_extra_arguments cli.rejects_a_wrong_wait cli.profile_option
        PROPERTIES ENVIRONMENT "ICL_TEMPLATE_PROFILE=0")
    set_tests_properties(cli.no_profile_wins cli.profile_environment PROPERTIES ENVIRONMENT "ICL_TEMPLATE_PROFILE=1")
endif()
