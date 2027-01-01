// SPDX-License-Identifier: GPL-3.0-or-later
#include "icl_template/greeting.hpp"
#include "icl_template/profiling/control.hpp"
#include "icl_template/profiling/switch.hpp"
#include "icl_template/profiling/zones.hpp"
#include "icl_template/version.hpp"

#include <cstdio>
#include <string>
#include <string_view>
#include <vector>

namespace profiling = icl_template::profiling;

namespace
{

int usage()
{
    std::fprintf(stderr,
                 "usage: icl-template [NAME | --version]\n"
                 "  --profile           let a Tracy profiler on this computer connect (ICL_TEMPLATE_PROFILE=1)\n"
                 "  --profile-wait=SEC  the same, and wait up to SEC seconds for it before the work starts\n"
                 "  --no-profile        do not start the profiler, in a Debug build also\n");
    return 2;
}

void start_profiler(const profiling::Request& request)
{
    if (!request.on)
    {
        return;
    }
    profiling::start();
    if (request.asked)
    {
        std::fprintf(stderr, "profiling: %s\n", std::string(profiling::description()).c_str());
        profiling::wait_for_connection(request.wait);
    }
}

int run(const std::vector<std::string_view>& arguments)
{
    ICL_TEMPLATE_PROFILE_ZONE("cli: run");
    if (!arguments.empty() && arguments.front() == "--version")
    {
        std::printf("icl-template %s\n", std::string(icl_template::VERSION_STRING).c_str());
        return 0;
    }
    const icl_template::Greeter greeter(std::string(arguments.empty() ? "world" : arguments.front()));
    std::printf("%s\n", greeter.greet().c_str());
    return 0;
}

} // namespace

int main(int argc, char** argv)
{
    profiling::Request request = profiling::request_from_environment();
    std::vector<std::string_view> arguments;
    for (int i = 1; i < argc; ++i)
    {
        const profiling::Argument taken = profiling::take_argument(argv[i], request);
        if (taken == profiling::Argument::WRONG)
        {
            return usage();
        }
        if (taken == profiling::Argument::NOT_MINE)
        {
            arguments.emplace_back(argv[i]);
        }
    }
    if (arguments.size() > 1)
    {
        return usage();
    }

    start_profiler(request);
    const int result = run(arguments);
    profiling::finish();
    return result;
}
