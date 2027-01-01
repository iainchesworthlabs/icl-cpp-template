// SPDX-License-Identifier: GPL-3.0-or-later
#include "icl_template/profiling/switch.hpp"

#include "on_by_default.hpp"

#include <charconv>
#include <cstdlib>
#include <system_error>

namespace icl_template::profiling
{

Request request_from_environment()
{
    Request request{.on = ON_BY_DEFAULT};
    const char* const value = std::getenv("ICL_TEMPLATE_PROFILE");
    const std::string_view setting = value == nullptr ? "" : value;
    if (setting == "1")
    {
        request.on = true;
        request.asked = true;
    }
    else if (setting == "0")
    {
        request.on = false;
    }
    return request;
}

Argument take_argument(std::string_view argument, Request& request)
{
    constexpr std::string_view WAIT = "--profile-wait=";
    constexpr unsigned MOST_SECONDS = 3600;
    if (argument == "--no-profile")
    {
        request = {};
        return Argument::TAKEN;
    }
    if (argument.starts_with(WAIT))
    {
        const std::string_view number = argument.substr(WAIT.size());
        const char* const end = number.data() + number.size();
        unsigned seconds = 0;
        const auto [stop, error] = std::from_chars(number.data(), end, seconds);
        if (error != std::errc{} || stop != end || seconds > MOST_SECONDS)
        {
            return Argument::WRONG;
        }
        request.wait = std::chrono::seconds{seconds};
    }
    else if (argument != "--profile")
    {
        return Argument::NOT_MINE;
    }
    request.on = true;
    request.asked = true;
    return Argument::TAKEN;
}

} // namespace icl_template::profiling
