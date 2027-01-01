// SPDX-License-Identifier: GPL-3.0-or-later
// The zones of a build with Tracy. The client does not exist until profiling::start(), and using it before that is an
// error, so each zone asks first: one atomic load while the profiler is off.
#pragma once

#include <tracy/Tracy.hpp>

/// A zone from here to the end of the scope, named by a string literal: "area: what", such as "greeting: build". The
/// name is visible to the profiler, so never put a person's data in it.
#define ICL_TEMPLATE_PROFILE_ZONE(name) ZoneNamedN(TracyConcat(icl_template_zone_, __LINE__), name, TracyIsStarted)
