# Profiling with Tracy

Every build for a computer has the [Tracy](https://github.com/wolfpld/tracy) profiler in it, releases included, so that a
fault seen in a release can be profiled in that same release. The rule is section 8 of the
[project standard](https://github.com/iainchesworthlabs/icl-common-infra/blob/develop/docs/standard.md).

| Build | Tracy in the build | Profiler runs |
|---|---|---|
| Debug (`linux-debug`) | yes | from the start, unless `--no-profile` or `ICL_TEMPLATE_PROFILE=0` |
| Release | yes | only after `--profile` or `ICL_TEMPLATE_PROFILE=1` |
| Sanitizers, coverage, iOS | no: the zones are empty | never |

## Record a program

Use the Tracy profiler of the version in `cmake/ports/tracy/vcpkg.json`. A different version cannot connect. Start the
program, then connect to `127.0.0.1`.

| Option | Effect |
|---|---|
| `--profile` | A profiler on this computer can connect. Environment: `ICL_TEMPLATE_PROFILE=1`. |
| `--profile-wait=SEC` | The same, and the program waits up to SEC seconds for the profiler before its work starts. Nothing before the connection is recorded, so a short program needs this. |
| `--no-profile` | The profiler does not start. Environment: `ICL_TEMPLATE_PROFILE=0`. An option wins over the environment. |

A program with windows also has a switch in its settings. Call `profiling::start()` from it.

## What listens, and when

While the profiler is off there is no profiler thread, no open port and no network traffic. When it is on, it listens on
`127.0.0.1`, on the first free port from 8086, until the program ends. Other computers cannot connect, and nothing is
recorded until a profiler does. Tracy has no password: another user of the same computer can connect, and a connected
profiler can read the program's memory.

The options that make this true are in `cmake/ports/tracy/portfile.cmake`, each with its reason. Change them there and not
in the project, because the client and the code that uses it must agree.

## Mark a step

```cpp
#include "icl_template/profiling/zones.hpp"

ICL_TEMPLATE_PROFILE_ZONE("greeting: build");  // to the end of the scope
```

A zone costs one atomic load while the profiler is off. Its name is visible to the profiler, so never put a person's data
in it. `libs/profiling` has the zones and the switch, each in a version with Tracy and a version without; CMake picks one.

## Leave Tracy out of the releases

A project whose programs must not open a port where they run, even on request, sets `ICL_TRACY_RELEASE_OPT_OUT` to the
reason before `include(IclTracy)`, turns `ICL_ENABLE_TRACY` off in its release presets, and gives the reason on this page.
