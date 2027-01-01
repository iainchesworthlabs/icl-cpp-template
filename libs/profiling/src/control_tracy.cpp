// SPDX-License-Identifier: GPL-3.0-or-later
// A build with Tracy's client, which cmake/ports/tracy builds to start only on request.
#include "icl_template/profiling/control.hpp"

#include <tracy/Tracy.hpp>

#include <thread>

namespace icl_template::profiling
{

bool available() noexcept
{
    return true;
}

std::string_view description() noexcept
{
    return "a Tracy profiler on this computer can connect";
}

void start()
{
    if (!started())
    {
        tracy::StartupProfiler();
    }
}

bool started() noexcept
{
    return TracyIsStarted;
}

bool wait_for_connection(std::chrono::seconds timeout)
{
    // Tracy does not say when a profiler connects, so look every few milliseconds.
    constexpr std::chrono::milliseconds LOOK_EVERY{10};
    const auto deadline = std::chrono::steady_clock::now() + timeout;
    while (started())
    {
        if (TracyIsConnected)
        {
            return true;
        }
        if (std::chrono::steady_clock::now() >= deadline)
        {
            break;
        }
        std::this_thread::sleep_for(LOOK_EVERY);
    }
    return false;
}

void finish()
{
    if (started())
    {
        tracy::ShutdownProfiler();
    }
}

} // namespace icl_template::profiling
