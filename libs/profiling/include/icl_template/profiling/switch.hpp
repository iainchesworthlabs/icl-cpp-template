// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <chrono>
#include <string_view>

namespace icl_template::profiling
{

/// What the person asked for when the program started.
struct Request
{
    bool on = false;
    bool asked = false; ///< The person turned it on, and not the default of a Debug build.
    std::chrono::seconds wait{0};
};

/// The build's default (on in a Debug build, off in every other), then ICL_TEMPLATE_PROFILE=1 or 0.
[[nodiscard]] Request request_from_environment();

enum class Argument
{
    NOT_MINE,
    TAKEN,
    WRONG,
};

/// Reads one argument of the command line: --profile, --profile-wait=<seconds> or --no-profile. It wins over the
/// environment.
Argument take_argument(std::string_view argument, Request& request);

} // namespace icl_template::profiling
