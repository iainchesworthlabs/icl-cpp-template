// SPDX-License-Identifier: GPL-3.0-or-later
#include "icl_template/profiling/control.hpp"
#include "icl_template/profiling/switch.hpp"
#include "icl_template/profiling/zones.hpp"

#include <catch2/catch_test_macros.hpp>

#include <chrono>

namespace profiling = icl_template::profiling;

namespace
{

int counted_work()
{
    ICL_TEMPLATE_PROFILE_ZONE("test: counted work");
    return 45;
}

} // namespace

TEST_CASE("Nothing runs until the profiler is started", "[profiling]")
{
    CHECK_FALSE(profiling::started());
    CHECK(counted_work() == 45);
    CHECK_FALSE(profiling::wait_for_connection(std::chrono::seconds{30}));
    profiling::finish();
    CHECK_FALSE(profiling::started());
}

TEST_CASE("The profiler runs from start to finish, in a build that has it", "[profiling]")
{
    CHECK_FALSE(profiling::description().empty());
    profiling::start();
    profiling::start();
    CHECK(profiling::started() == profiling::available());
    CHECK(counted_work() == 45);
    CHECK_FALSE(profiling::wait_for_connection(std::chrono::seconds{0}));
    profiling::finish();
    CHECK_FALSE(profiling::started());
    CHECK(counted_work() == 45);
}

TEST_CASE("The command line turns the profiler on and off", "[profiling]")
{
    profiling::Request request;
    CHECK(profiling::take_argument("--profile", request) == profiling::Argument::TAKEN);
    CHECK(request.on);
    CHECK(request.asked);
    CHECK(profiling::take_argument("--profile-wait=5", request) == profiling::Argument::TAKEN);
    CHECK(request.wait == std::chrono::seconds{5});
    CHECK(profiling::take_argument("--no-profile", request) == profiling::Argument::TAKEN);
    CHECK_FALSE(request.on);
    CHECK_FALSE(request.asked);
}

TEST_CASE("Another argument changes nothing, and a wrong wait is refused", "[profiling]")
{
    profiling::Request request;
    for (const char* other : {"Ada", "--version", "--profiles", ""})
    {
        CAPTURE(other);
        CHECK(profiling::take_argument(other, request) == profiling::Argument::NOT_MINE);
    }
    for (const char* wrong : {"--profile-wait=", "--profile-wait=soon", "--profile-wait=5s", "--profile-wait=-1",
                              "--profile-wait=3601", "--profile-wait=99999999999"})
    {
        CAPTURE(wrong);
        CHECK(profiling::take_argument(wrong, request) == profiling::Argument::WRONG);
    }
    CHECK_FALSE(request.on);
}
