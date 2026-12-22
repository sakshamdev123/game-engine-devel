# M2 Increment 2 — Latest Debian Core-Only Verification

**Run:** `20261222T115604Z`  
**Host:** Debian GNU/Linux 13 (trixie), x86-64, kernel 6.18.64.  
**Compilers:** GCC/G++ 14.2.0 (`/usr/bin/gcc`, `/usr/bin/g++`); Clang/Clang++ 17.0.0 (`/usr/local/swift/bin/clang`, `/usr/local/swift/bin/clang++`).  
**Build tools:** CMake 3.31.6, Ninja 1.12.1.  
**Graphics:** Disabled for this run. SDL3 development metadata and Vulkan headers were unavailable.

| Compiler | Configuration | Static/shared SDK build | CTest | Installed consumers |
|---|---|---|---:|---|
| GCC 14.2.0 | Debug | Pass | 10/10 | Static and shared pass |
| GCC 14.2.0 | Release | Pass | 10/10 | Static and shared pass |
| Clang 17.0.0 | Debug | Pass | 10/10 | Static and shared pass |
| Clang 17.0.0 | Release | Pass | 10/10 | Static and shared pass |

**Totals: 40/40 CTests and 8/8 independently installed consumer configure/build/run combinations.**

Evidence includes fresh configure/build logs, CMake compiler identity caches, verbose compiler commands, CTest logs/XML, install logs, static/shared consumer configure/build/run logs, CMake preset parsing, shell syntax checks, environment/toolchain record and the graphics-configure blocker. See `20261222T115604Z/`.

A separate graphics-enabled CMake configure was attempted and stopped at SDL3 package discovery (`SDL3Config.cmake` absent). `/usr/include/vulkan/vulkan.h` and `/dev/dri` are also absent. No Vulkan/SDL translation unit was compiled and no physical GPU/runtime claim is made.
