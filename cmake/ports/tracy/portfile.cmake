# SPDX-License-Identifier: GPL-3.0-or-later
# Tracy's client for a program that turns the profiler on at run time (docs/profiling.md). vcpkg's own port has no
# feature for most of these options. Tracy's CMake exports them, so the code that uses the client agrees with it:
#   TRACY_MANUAL_LIFETIME   the client starts only when the program calls tracy::StartupProfiler();
#   TRACY_ON_DEMAND         nothing is recorded until a profiler connects;
#   TRACY_ONLY_LOCALHOST    only the same computer can connect;
#   TRACY_NO_BROADCAST      the client does not announce itself;
#   TRACY_NO_CODE_TRANSFER  a connected profiler cannot ask for files. Without it, Tracy sends any file it names that is
#                           older than the program;
#   TRACY_TIMER_FALLBACK    the system clock on a processor without an invariant TSC, such as that of many virtual
#                           machines. Without it the client ends the program there;
#   TRACY_NO_CRASH_HANDLER  a crash is the system's to report.
# The profiler program that reads the client must have the same version. No tool is built here.
# fix-debug-install-dirs.patch is from vcpkg's port (microsoft/vcpkg#52343).
# One client for the program: a library and not a DLL, so nothing else has to go into the package.
vcpkg_check_linkage(ONLY_STATIC_LIBRARY)

vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO wolfpld/tracy
    REF "v${VERSION}"
    SHA512 ec1991aa6689219e10f6390dddd648f62fcd5b55a28ee398fa0723af2af1169a01fd71fcd2e34f9d74e073c0b7cccc932509ac801062a10e287d0a248f7d71fd
    HEAD_REF master
    PATCHES
        fix-debug-install-dirs.patch
)

vcpkg_cmake_configure(
    SOURCE_PATH "${SOURCE_PATH}"
    OPTIONS
        -DTRACY_ENABLE=ON
        -DTRACY_MANUAL_LIFETIME=ON
        -DTRACY_ON_DEMAND=ON
        -DTRACY_ONLY_LOCALHOST=ON
        -DTRACY_NO_BROADCAST=ON
        -DTRACY_NO_CODE_TRANSFER=ON
        -DTRACY_TIMER_FALLBACK=ON
        -DTRACY_NO_CRASH_HANDLER=ON
        -DLEGACY=ON
        -DCMAKE_FIND_PACKAGE_TARGETS_GLOBAL=ON
        -DCMAKE_DISABLE_FIND_PACKAGE_Git=ON
        -DCMAKE_DISABLE_FIND_PACKAGE_rocprofiler-sdk=ON
    MAYBE_UNUSED_VARIABLES
        LEGACY
        CMAKE_DISABLE_FIND_PACKAGE_Git
        CMAKE_DISABLE_FIND_PACKAGE_rocprofiler-sdk
)
vcpkg_cmake_install()
vcpkg_copy_pdbs()
vcpkg_cmake_config_fixup(PACKAGE_NAME Tracy CONFIG_PATH "lib/cmake/Tracy")
# Tracy contains code of others with its own notices.
set(notices "${SOURCE_PATH}/LICENSE"
    "${SOURCE_PATH}/public/client/tracy_concurrentqueue.h"
    "${SOURCE_PATH}/public/client/tracy_SPSCQueue.h"
    "${SOURCE_PATH}/public/common/tracy_lz4.hpp")
if(NOT VCPKG_TARGET_IS_WINDOWS)
    list(APPEND notices "${SOURCE_PATH}/public/libbacktrace/LICENSE")
endif()
vcpkg_install_copyright(FILE_LIST ${notices})
file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include")
