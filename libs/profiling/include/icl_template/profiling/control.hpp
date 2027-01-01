// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <chrono>
#include <string_view>

// The Tracy profiler in this process. Until start() there is no profiler thread and no open port. After it, a profiler
// on this computer can connect, and nothing is recorded until one does.
namespace icl_template::profiling
{

/// Whether this build has Tracy's client. When it has not, the zones are empty and start() does nothing.
[[nodiscard]] bool available() noexcept;

/// One sentence on what start() gives the person, for a console.
[[nodiscard]] std::string_view description() noexcept;

/// Starts the client. Call it on the main thread, once in a process.
void start();

/// Whether the client runs.
[[nodiscard]] bool started() noexcept;

/// Waits until a profiler connects or `timeout` has passed, and says whether one connected. What happened before the
/// connection is not recorded, so a short program waits here before its work. Returns at once when the client does not
/// run.
bool wait_for_connection(std::chrono::seconds timeout);

/// Sends the rest of the trace to a connected profiler and ends the client. For the end of main(), when the program's
/// other threads have stopped.
void finish();

} // namespace icl_template::profiling
