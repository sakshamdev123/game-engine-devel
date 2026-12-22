> **HISTORICAL SNAPSHOT — SUPERSEDED.** This Debian-only report was written before the user's successful Arch graphics run `20261221T152430Z-74179` and subsequent manual Intel triangle/resize verification. Its `M1 NOT ACCEPTED` line below records the status at that earlier time only. The current decision is `M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`; see `artifacts/m1/M1_VERIFICATION_REPORT.md` and `docs/adr/ADR-026-m1-acceptance-reconciliation.md`.

---

# Debian workspace verification summary — runtime robustness update

**Environment:** Debian GNU/Linux 13 x86-64; kernel 6.18.64. GCC/G++ 14.2.0 (`/usr/bin/gcc`, `/usr/bin/g++`), Clang/Clang++ 17.0.0 (`/usr/local/swift/usr/bin/clang`, `/usr/local/swift/usr/bin/clang++`), CMake 3.31.6, Ninja 1.12.1. This is not the user's Arch computer.

## Completed Debian tests

| Compiler | Build configuration | Static/shared core SDK | CTest |
|---|---|---|---:|
| GCC 14.2 | Debug | Built and installed | 4/4 passed |
| GCC 14.2 | Release | Built and installed | 4/4 passed |
| Clang 17 | Debug | Built and installed | 4/4 passed |
| Clang 17 | Release | Built and installed | 4/4 passed |

**Total: 16/16 core CTests passed.** The tests cover EngineHost/core/input lifecycle, synthetic GPU selection policy (including preference/UUID/compatibility/split queues), static C ABI and shared C ABI. The selected C/C++ compiler paths are present in each fresh CMake cache, and verbose logs show those compiler invocations.

Four independent Debug install consumers also configured, built, linked and ran: GCC static, GCC shared, Clang static, Clang shared. Each reported SDK version `0.1.0`.

## Generic CTest timeout/skip control harness

A separate throwaway CTest harness (not MEngine graphics) verified:

- `SKIP_RETURN_CODE 77` produces `***Skipped` and CTest exit code 0, while preserving verbose marker output.
- CTest `TIMEOUT 1` produces a nonzero exit (`8`) and a timeout record.
- Outer `timeout(1)` returns `124` and retains output emitted before termination.

This tests CTest/timeout behavior only; it does not compile or test the MEngine SDL3/Vulkan runtime test.

## Static and configuration checks

- `bash -n scripts/archlinux_m1_verify.sh`: PASS.
- All eight embedded Python blocks in the Arch script parsed: PASS.
- `cmake --list-presets=all`: PASS; all four Arch graphics configure/build presets listed.
- `CMakePresets.json`, dependency lock JSON and dependency manifest TOML parsed: PASS.
- Arch script executed on Debian: expected host guard `BLOCKED`/`SKIPPED`, exit code 2; no Arch build was attempted.

## Runtime-test robustness source review

The SDL3/Vulkan runtime test is split into independent core-presentation and window-manager CTests. The resize subtest polls actual logical and drawable-pixel dimensions at 50ms intervals for at most five seconds. If both dimensions change, the new extent must remain stable over multiple consecutive polls before a resize-driven swapchain recreation is triggered and verified through a renderer swapchain-generation increment. Minimize is successful only after the SDL minimized flag or a zero drawable stable across multiple polls is observed. Restore requires a non-minimized positive drawable stable across multiple polls and a swapchain-generation increment. Compositor-limited operations produce `CAPABILITY_LIMITED`/`PENDING`; the WM executable returns 77, which CTest marks `Skipped`. Both CTests carry a 150-second timeout; the Arch script adds a 180-second outer guard, retains logs and continues report generation after timeout. These changes are source-reviewed only because graphics dependencies are absent.

## Graphics limitation

A fresh graphics-enabled GCC CMake configure (`MENGINE_BUILD_GRAPHICS=ON`, tests and runtime tests ON) exited `1` at `find_package(SDL3 3.2 CONFIG REQUIRED)`: SDL3 package config is unavailable. `/usr/include/vulkan/vulkan.h` and `/dev/dri` are also absent. The SDL3/Vulkan test source, renderer translation units and shader build were not compiled here. No Vulkan runtime or triangle presentation was tested.

**M1 NOT ACCEPTED.** Arch graphics builds and Intel GPU presentation remain pending user execution. AMD/NVIDIA hardware remains unverified.


Final static workflow recheck: `bash -n` passed, `cmake --list-presets=all` passed, both dependency metadata files parsed, all eight embedded Python blocks parsed, and the Arch script host guard again returned the expected exit code 2 on Debian (`BLOCKED` host check, Arch work `SKIPPED`). See `final-static-checks.txt` and `arch-script-debian-guard-final.log`.

Latest graphics-test static audit: 14/14 source/configuration assertions passed (`runtime-test-static-audit.log`); no SDL3/Vulkan translation unit or runtime test was compiled/run. The final Arch verifier invocation on Debian again returned the designed host-guard exit 2 (`arch-script-debian-guard-final.log`, run ID `20261221T150800Z-3452`).
