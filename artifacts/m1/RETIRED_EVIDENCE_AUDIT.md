# Retired M1 verification evidence audit

Date: 2026-12-21

An earlier intermediate archive contained files labelled `clang-debug-*-configure.log` that actually identified **GNU 14.2.0** and `/usr/bin/c++`. Those misleading files and associated build evidence are not used for current claims.

The current active evidence is `artifacts/m1/workspace-core-final/`. It was generated in fresh, separate compiler build trees after the synthetic multi-GPU policy and Release assertion fixes:

- GCC: `/usr/bin/gcc`, `/usr/bin/g++`, GNU 14.2.0.
- Clang: `/usr/local/swift/usr/bin/clang`, `/usr/local/swift/usr/bin/clang++`, Clang 17.0.0.
- Fresh configure output and `CMakeCache.txt` identify both C and C++ compiler paths.
- Verbose build logs retain actual compiler invocations.
- Debug and Release CPU/ABI CTest each pass 4/4 under each compiler (16 passing test executions total).
- Four compiler-matched external static/shared SDK consumer applications configure, build, link and execute successfully.

Older intermediate core logs have been removed from the deliverable to avoid presenting superseded test counts as current. The one graphics configure failure has been retained in `workspace-core-final/graphics-enabled-configure.log`: CMake stopped because SDL3 development package configuration was not installed in the Debian workspace.

None of the core-only logs establishes graphics compilation or Vulkan hardware acceptance. The original false-Clang logs are not included in the evidence set.
