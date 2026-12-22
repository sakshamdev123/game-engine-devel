# Reconciliation of Arch Increment 2 run 20261222T114109Z-37334

The original report totals agree with `results.tsv`: 23 operations, 15 PASS, 6 FAIL, 2 SKIPPED, script exit 1.

## Failures

1. **vulkan-loader — false-negative detection.** The old check was `ldconfig -p 2>/dev/null | grep -q 'libvulkan.so'`. The `grep` predicate returned 1 because the cache lacked the match; the old result table did not separately serialize that command/exit code. The same run's CMake configuration found `/usr/lib/libvulkan.so`, and `vulkaninfo --summary` successfully enumerated the Intel Vulkan device. The original verifier script from the supplied source ZIP confirms the check. The script now checks the actual pkg-config library directory and standard loader paths before falling back to `ldconfig`.
2. **gcc-debug-build — source compile defect.** Exit 1. The adapter read `DeviceRejection::priority`, which does not exist in the public Increment 1 type. Corrected by using normalized `DeviceRejection::reason` values. Graphics compilation remains pending on Arch.
3. **gcc-release-build — same source defect.** Exit 1; no separate Release-only defect identified.
4. **clang-debug-build — same source defect.** Exit 1. The log also shows a non-fatal sign-conversion warning in the JSON escaper; the source now uses explicit unsigned-byte conversion.
5. **clang-release-build — same source defect and warning.** Exit 1.
6. **gpu-report-headless — cascade.** No child command ran and no executable existed because the GCC Debug build failed. The script now records a missing executable as PENDING, not as an independent runtime failure.

## Skipped operations

- **gpu-report-surface:** no child command ran. The display variables were present; the executable was missing because the earlier build did not link. This is prerequisite-blocked, not a Wayland/compositor limitation. The script now records it PENDING in this state.
- **m1-direct-triangle:** no child command ran because the optional `MENGINE_RUN_M1_TRIANGLE=1` flag was not set. This is an intentional opt-in skip, but that run did not re-execute the M1 interactive regression.

## Evidence gaps

The uploaded archive contains four configure logs, four verbose build logs, compiler caches, environment information and system `vulkaninfo` output. It does not contain CTest, install/consumer, MEngine GPU JSON, surface/swapchain, validation, cleanup or M1 interactive logs because the build failure prevented those stages.

## Verification after source corrections

Debian core-only GCC/Clang Debug/Release builds pass 10/10 CTests each and eight installed SDK consumers pass. This validates the CPU contracts and C ABI only. Debian lacks SDL3 development metadata, Vulkan headers and `/dev/dri`; the corrected Vulkan translation unit was not compiled there. All corrected Arch graphics and runtime operations still require a fresh target run.
