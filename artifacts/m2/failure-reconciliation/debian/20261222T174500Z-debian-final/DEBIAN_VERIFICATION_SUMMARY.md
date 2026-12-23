# Debian Increment 2 Failure-Reconciliation Verification

**Environment:** Debian GNU/Linux 13 (trixie), x86-64; kernel `Linux 6.18.64`. This is the assistant's development workspace, not the user's Arch machine.

- GCC/G++: 14.2.0 (`/usr/bin/gcc`, `/usr/bin/g++`).
- Clang/Clang++: 17.0.0 (`/usr/local/swift/usr/bin/clang`, `/usr/local/swift/usr/bin/clang++`).
- CMake: 3.31.6; Ninja: 1.12.1; Python: 3.13.5.
- SDL3 pkg-config/CMake development metadata: unavailable.
- Vulkan pkg-config/development headers: unavailable (`/usr/include/vulkan/vulkan.h` absent).
- `/dev/dri`: absent.

## Core-only build/test matrix

All four configurations used fresh independent build directories, explicit compiler paths, `MENGINE_BUILD_GRAPHICS=OFF`, `MENGINE_BUILD_TESTS=ON` and `MENGINE_BUILD_SHARED=ON`.

| Compiler | Configuration | Static/shared targets | CTests | Installed SDK | Independent static/shared consumers |
|---|---|---|---:|---|---|
| GCC 14.2.0 | Debug | Build passed | 10/10 | Clean prefix installed | 2/2 configured, built and ran |
| GCC 14.2.0 | Release | Build passed | 10/10 | Clean prefix installed | 2/2 configured, built and ran |
| Clang 17.0.0 | Debug | Build passed | 10/10 | Clean prefix installed | 2/2 configured, built and ran |
| Clang 17.0.0 | Release | Build passed | 10/10 | Clean prefix installed | 2/2 configured, built and ran |

**Totals: 4/4 builds, 40/40 CTests, 4/4 clean SDK installs and 8/8 independent installed consumers passed.** All four JUnit XML files contain 10 cases, zero failures, zero errors and zero skips. The final build logs show successful completion (incremental confirmation after the initial fresh build); build trees and binaries were deleted after the install manifests and logs were captured.

The SDK install manifest `sdk-installed-manifests.tsv` records 104 installed files with relative paths, sizes and SHA-256 digests across the four staging prefixes. The actual prefixes were removed from the source handoff to avoid bundling compiled libraries.

## Additional checks

| Check | Result | Evidence |
|---|---|---|
| M1 triangle opt-in decision helper | 4/4 branches passed | `m1-triangle-gate-tests.log` |
| Arch verifier shell syntax | Passed | `shell-syntax.log` |
| M1 gate shell syntax | Passed | `shell-syntax.log` |
| CMake preset listing | Passed; four core and four Arch graphics presets listed | `presets.log` |
| Synthetic GPU capability JSON schema | Passed (synthetic fixture only) | `example-report-schema.log` |
| Debian Arch host guard | Correctly rejected Debian with exit 2; captured `MENGINE_RUN_M1_TRIANGLE=1` | `../../../../script-host-guard/debian/20261222T130747Z-3034/` |

## Graphics configure attempt

A fresh GCC Debug graphics-enabled configure was attempted with `MENGINE_BUILD_GRAPHICS=ON`, `MENGINE_BUILD_TESTS=ON` and `MENGINE_BUILD_GRAPHICS_RUNTIME_TESTS=ON`. It exited 1 at `find_package(SDL3 3.2 CONFIG REQUIRED)` because neither `SDL3Config.cmake` nor `sdl3-config.cmake` exists in this Debian environment. Vulkan development headers and pkg-config metadata are also absent. This is classified as an environment-blocked configure attempt, not as a source compile result. No Vulkan/SDL translation unit or GPU-report executable was compiled here.

## Commands and raw evidence

- `COMMANDS.md` contains the build/test/install/consumer command patterns and exact configuration details.
- `results.tsv` contains 44 successful CPU/build/install/consumer/script operations plus the single blocked graphics-configure attempt.
- `*-configure.log`, `*-build-final.log`, `*-ctest.log`, `*-ctest.xml`, `*-install.log`, and `*-consumer-*.log` preserve the detailed commands and results.
- `sdk-installed-manifests.tsv` preserves SDK install-file hashes after clean prefixes were removed.
- `graphics-configure-attempt.log` preserves the actual missing-SDL3 diagnostic and exit code 1.

No Debian result is presented as Arch compilation, Vulkan runtime, software Vulkan or physical GPU evidence.
