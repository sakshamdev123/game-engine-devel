> Historical analysis for the earlier run `20261222T114109Z-37334`. The later two-run evidence supplied in `INCREMENT_02_ARCH_FAILURE_ANALYSIS.md` supersedes it for the latest target result; this file is retained as historical evidence and is not the latest failure assessment.

# M2 Increment 2 — Arch Failure Analysis

## Evidence source and integrity

The authoritative evidence is the user-supplied archive `MEngine-M2-Increment02-20261222T114109Z-37334.tar.gz`, extracted from the current conversation upload. Original archive SHA-256:

`8b64d16f0720bdc2e645dc0729baf3922a11c1c9d8993907efb2441c28d6710a`

Run ID: `20261222T114109Z-37334`. Target environment: Arch Linux x86-64, kernel `7.3.8-arch1-1`, GCC/G++ 16.2.1, Clang/Clang++ 23.1.7, CMake 4.5.2, Ninja 1.13.2, SDL3 3.4.22, Vulkan pkg-config 1.4.370, Vulkan headers/loader package 1.4.370, Vulkan validation layers 1.4.370 and Intel Mesa Vulkan driver 26.3.1.

`REPORT.md`, `REPORT.json` and `results.tsv` agree: 23 operations total, PASS=15, FAIL=6, SKIPPED=2, overall FAIL, exit code 1. Four configure logs and four verbose build logs agree with the compiler caches. The configure logs identify the requested compilers correctly and each find SDL3 and `/usr/lib/libvulkan.so`.

The Vulkan system diagnostic succeeded. `vulkaninfo --summary` returned exit code 0 and enumerated the actual Intel device:

- Name: `Intel(R) UHD Graphics (TGL GT2)`
- Vendor/device: `0x8086:0x9a78`
- Driver: `Intel open-source Mesa driver`, `Mesa 26.3.1-arch1.3`
- Physical device API: `1.4.363`
- Device UUID: `8680789a-0100-0000-0002-000000000000`

This proves the system Vulkan loader/ICD can enumerate the Intel physical device through `vulkaninfo`. It does not prove that the MEngine adapter created a logical device, SDL surface or swapchain.

The uploaded archive had 358 members, but only 128 regular files after extraction. It contains no CTest XML/logs, consumer logs, MEngine GPU-report JSON, SDL surface/swapchain logs, validation output or cleanup log. All four builds failed before CTest, install, consumer and runtime report stages. The original report's generic statement that CTest XML is retained is therefore inaccurate for this run.

## Six failed operations

### F1 — `vulkan-loader`

| Field | Finding |
|---|---|
| Environment | User's Arch Linux x86-64 target |
| Exact check | `if ! ldconfig -p 2>/dev/null | grep -q 'libvulkan.so'; then record FAIL vulkan-loader ...; fi` (verified in the exact verifier script contained in the supplied source ZIP) |
| Exit code | The check returned 1: `ldconfig` itself was available, but `grep -q` found no matching cache entry. The original `results.tsv` did not serialize a separate numeric exit-code field; the source's `set -o pipefail` plus the false `grep` predicate establishes the failing pipeline result. |
| Error | `Vulkan loader shared library not found by ldconfig` |
| Root cause | False-negative loader detection. The same run's four CMake configure logs say `Found Vulkan: /usr/lib/libvulkan.so`, and `vulkaninfo --summary` ran successfully and enumerated the Intel device. Thus the loader was installed and usable; the `ldconfig -p`-only check was not a reliable test on this Arch environment. |
| Classification | Verification script / dependency detection |
| Correction | Check the Vulkan pkg-config libdir for `libvulkan.so`/`libvulkan.so.1`; use the ldconfig cache only as a fallback. Preserve CMake's `find_package(Vulkan)` result and `vulkaninfo` as separate checks. |
| Regression test | Run the updated script on Arch; require the loader check to resolve a real library path. Also verify the operation stays FAIL when neither a real pkg-config library path nor a cache entry exists. |
| Status | **Fixed in script; Arch re-verification pending.** |

### F2 — `gcc-debug-build`

| Field | Finding |
|---|---|
| Environment | User's Arch Linux x86-64 target; GCC 16.2.1 |
| Exact command | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T114109Z-37334/build/gcc-debug --verbose -j2` |
| Exit code | 1 (`EXIT_CODE=1` in `gcc-debug-build-verbose.log`) |
| Error | `src/graphics/vulkan/vulkan_backend.cpp:1228:27: error: 'const struct mengine::rendering::DeviceRejection' has no member named 'priority'` |
| Root cause | The Vulkan selector accessed a nonexistent field. Increment 1's `DeviceRejection` contains only `device_name` and `reason`. The public `evaluate_device_request()` helper already converts only blocking failures (backend/API/UUID mismatch and missing Required features) to `DeviceRejection`; Preferred/Optional feature gaps stay in `feature_validation.unavailable_preferences`. |
| Classification | Source/API contract mismatch |
| Correction | Append each normalized `evaluation.rejections[].reason` to the candidate rejection reasons, de-duplicating exact strings. Do not add a `priority` field to the public contract. |
| Regression test | New CPU `mengine.device-request-evaluation` test verifies Required rejects, Preferred/Optional do not reject, and backend/API/UUID mismatches reject. Rebuild the graphics-enabled target on Arch with GCC Debug. |
| Status | **Source correction applied; graphics compile verification pending Arch.** |

### F3 — `gcc-release-build`

Same root cause as F2, independently reproduced by GCC 16.2.1 Release.

| Field | Finding |
|---|---|
| Environment | User's Arch Linux x86-64 target; GCC 16.2.1 |
| Exact command | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T114109Z-37334/build/gcc-release --verbose -j2` |
| Exit code | 1 |
| Error | Same missing `DeviceRejection::priority` diagnostic at `vulkan_backend.cpp:1228:27`. |
| Root cause | Same source/API contract mismatch as F2; not an independent Release-only problem. |
| Classification | Source/API contract mismatch |
| Correction | Same correction as F2. |
| Regression test | GCC Release graphics build and Increment 2 CTest after the source correction. |
| Status | **Source correction applied; graphics compile verification pending Arch.** |

### F4 — `clang-debug-build`

Same root cause as F2, independently reproduced by Clang 23.1.7 Debug.

| Field | Finding |
|---|---|
| Environment | User's Arch Linux x86-64 target; Clang 23.1.7 |
| Exact command | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T114109Z-37334/build/clang-debug --verbose -j2` |
| Exit code | 1 |
| Error | `vulkan_backend.cpp:1228:27: error: no member named 'priority' in 'mengine::rendering::DeviceRejection'` |
| Root cause | Same source/API contract mismatch as F2. Clang's log also reported a non-fatal sign-conversion warning in the JSON escaper. |
| Classification | Source/API contract mismatch (plus independent warning) |
| Correction | Same F2 correction; JSON loop now converts each `char` explicitly to `unsigned char` before switching, removing the reported sign-conversion warning. |
| Regression test | Clang Debug graphics build on Arch; CPU request-evaluation test and JSON serializer test on Debian. |
| Status | **Source corrections applied; graphics compile verification pending Arch.** |

### F5 — `clang-release-build`

Same root cause as F2, independently reproduced by Clang 23.1.7 Release.

| Field | Finding |
|---|---|
| Environment | User's Arch Linux x86-64 target; Clang 23.1.7 |
| Exact command | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T114109Z-37334/build/clang-release --verbose -j2` |
| Exit code | 1 |
| Error | Same missing `DeviceRejection::priority` diagnostic at `vulkan_backend.cpp:1228:27`; same non-fatal JSON sign-conversion warning. |
| Root cause | Same source/API contract mismatch as F2. |
| Classification | Source/API contract mismatch / warning |
| Correction | Same F2 correction and explicit JSON character conversion as F4. |
| Regression test | Clang Release graphics build on Arch; CPU request-evaluation and JSON serializer tests on Debian. |
| Status | **Source corrections applied; graphics compile verification pending Arch.** |

### F6 — `gpu-report-headless`

| Field | Finding |
|---|---|
| Environment | User's Arch Linux x86-64 target |
| Exact command | No executable command ran. The verifier checked `[[ -x /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T114109Z-37334/build/gcc-debug/mengine_gpu_report ]]`. |
| Exit code | Not applicable; no child process was launched. The operation was recorded as FAIL because the required executable was absent. |
| Error | `GPU report executable missing from GCC Debug build` |
| Root cause | Cascading prerequisite failure: F2 stopped the GCC Debug build before linking `mengine_gpu_report`. This is not an independent JSON or Vulkan runtime failure. |
| Classification | Build dependency / verification workflow |
| Correction | Keep the build failure as the primary FAIL; record the unavailable report tool as PENDING/blocked, not a second independent FAIL. Do not run a missing executable. |
| Regression test | Updated Arch verifier must record `gpu-report-headless=PENDING` with an explicit blocked-by build prerequisite whenever the GCC Debug build fails. After a successful build, run the tool and validate its output. |
| Status | **Classification/script correction applied; actual runtime report pending Arch.** |

## Two skipped operations

### S1 — `gpu-report-surface`

| Field | Finding |
|---|---|
| Environment | User's Arch Linux Wayland session |
| Exact command | No command ran. The script condition required both a configured display variable and an executable GPU report tool. |
| Exit code | Not applicable; no child process was launched. |
| Error/detail | `No display variables or GPU report executable` |
| Root cause | The display variables were present in `environment.txt` (`WAYLAND_DISPLAY=wayland-1`, `DISPLAY=:0`). The missing GPU report executable, due to F2, was the actual blocker. The original detail incorrectly combined two possible reasons and implied display absence. |
| Classification | Verification-script prerequisite handling |
| Correction | Record PENDING with reason `display configured but GPU report executable not built`; reserve SKIPPED for a genuinely absent display/video backend or a reported zero-drawable capability limitation. |
| Regression test | Updated script source checks executable absence before the display capability test; test the generated report on a future Arch run. |
| Status | **Reclassified and corrected in script; surface runtime pending Arch.** |

### S2 — `m1-direct-triangle`

| Field | Finding |
|---|---|
| Environment | User's Arch Linux Wayland session |
| Exact command | No command ran. The verifier is opt-in: it would run `timeout 600s <build>/mengine_triangle --gpu integrated` only when `MENGINE_RUN_M1_TRIANGLE=1`. |
| Exit code | Not applicable; no child process was launched. |
| Error/detail | `Set MENGINE_RUN_M1_TRIANGLE=1 in a graphical session to run the interactive M1 regression` |
| Root cause | The interactive regression was intentionally not enabled in this run. It was not a renderer failure, but the M1 direct triangle regression was not re-executed as part of this Increment 2 run. |
| Classification | Script / intentionally opt-in interactive test |
| Correction | Keep the opt-in behavior to avoid an unbounded GUI wait. Make the report say SKIPPED/NOT RUN rather than imply a regression pass. User can enable it explicitly on the next run. |
| Regression test | Run the new script with `MENGINE_RUN_M1_TRIANGLE=1` in the graphical Wayland session after successful build; close the window normally before the 600-second timeout. |
| Status | **Expected optional skip; actual M1 regression in this run remains pending.** |

## Script status-semantics audit

The old verifier's loader check is corrected to examine the actual `pkg-config` library directory (`libvulkan.so` or `libvulkan.so.1`) and standard linker paths, and only use `ldconfig -p` as a fallback. The Arch run proves the old test was a false negative: CMake found `/usr/lib/libvulkan.so` in all four configurations and `vulkaninfo --summary` successfully enumerated a physical GPU.

The verifier now records command, exit code and log path per operation in a six-column `results.tsv` and equivalent fields in `REPORT.json`. It parses CTest JUnit XML and adds a separate `SKIPPED` operation for every skipped test case; skipped tests are not hidden inside a passing CTest operation. It distinguishes `PENDING` prerequisites from `SKIPPED` capability/opt-in cases and no longer duplicates install records. Exit semantics remain: 0 complete; 1 required failure; 2 invalid host; 3 no failures but pending/skipped operations.

The `mengine_gpu_report` CLI also no longer maps every SDL initialization/window error to CTest skip code 77. It returns 77 only when no display/video backend was configured; if a display/video backend was explicitly configured and SDL initialization/window creation fails, it returns failure code 1. This is source-reviewed but still requires graphics compilation and runtime regression on Arch.

## Evidence gaps in the supplied run

The uploaded archive did not contain:

- CTest XML or CTest logs (builds stopped before CTest).
- SDK install logs or external consumer logs (builds stopped before install).
- MEngine headless capability JSON (GPU report executable did not link).
- SDL3 surface or swapchain report/log.
- Vulkan validation-layer output from MEngine.
- M1 direct triangle output (the interactive test was skipped).

The system `vulkaninfo` summary is present and succeeds, but it is not a substitute for MEngine adapter/device/surface/swapchain verification.

## Current conclusion

Four graphics builds failed for one repeated source compile defect. The loader failure is a false-negative detection check. The GPU report failure is downstream of the build defect. The surface skip is a prerequisite-blocked operation, not a Wayland capability limitation. The M1 direct triangle was intentionally not run. The applied changes are supported by this evidence, but they have not yet been compiled in a real SDL3/Vulkan build in the Debian workspace; Arch graphics re-verification remains required. Increment 2 is **NOT COMPLETE**. Increment 3 has not started.
