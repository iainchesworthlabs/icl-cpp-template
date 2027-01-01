// SPDX-License-Identifier: GPL-3.0-or-later
// A build without Tracy: nothing to start.
#include "icl_template/profiling/control.hpp"

namespace icl_template::profiling
{

bool available() noexcept
{
    return false;
}

std::string_view description() noexcept
{
    return "this build has no profiler in it";
}

void start() {}

bool started() noexcept
{
    return false;
}

bool wait_for_connection(std::chrono::seconds /*timeout*/)
{
    return false;
}

void finish() {}

} // namespace icl_template::profiling
