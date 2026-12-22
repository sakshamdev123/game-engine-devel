# M2 Implementation Status

**Overall:** `IN_PROGRESS — M1 ACCEPTED / M2 NOT ACCEPTED`  
**Completed increments:** Increment 1 complete; Increment 2 source corrections applied after the supplied Arch failure run; target graphics re-verification is still required.  
**Development environment:** Debian GNU/Linux 13 x86-64.  
**Target environment:** User-managed Arch Linux x86-64; no remote access from this workspace.

## Increment status

| Increment | Work package | Status | Evidence boundary |
|---:|---|---|---|
| 1 | Portable RHI contracts, backend identities and capabilities | `COMPLETE — CPU TESTED (DEBIAN)` | Fresh GCC/Clang Debug/Release core-only builds; 10/10 CTests per configuration (40/40); eight installed static/shared consumers pass. |
| 2 | Vulkan 1.1 backend adapter and runtime capability report | `SOURCE CORRECTIONS APPLIED — ARCH GRAPHICS RE-VERIFICATION REQUIRED` | User-supplied Arch run `20261222T114109Z-37334` reported 15 PASS, 6 FAIL and 2 SKIPPED. The four graphics builds failed on one source/API mismatch. The loader check was a false negative. The report executable was absent as a downstream build consequence. The supplied run did not reach CTest, SDK installation/consumers, MEngine GPU report, surface/swapchain smoke or M1 interactive regression. Corrections are applied but have not been rebuilt on Arch. |
| 3 | Resource identity registry and CPU/GPU ownership bookkeeping | `PENDING` | Resource identity value types exist from Increment 1; registry/ownership behavior is not implemented. |
| 4 | Vulkan buffers, textures, views, samplers and allocation | `PENDING` | No full Vulkan resource implementation. |
| 5 | Command context, queue/executor, frame contexts and completion | `PENDING` | No command submission/completion implementation. |
| 6 | Host-native shader tool and reproducible shader packages | `PENDING` | No M2 shader tool implementation. |
| 7 | Logical bindings, pipelines, render passes and framebuffers | `PENDING` | Portable descriptors exist; backend implementation is pending. |
| 8 | Render-graph builder and CPU compiler | `PENDING` | No graph builder/compiler source. |
| 9 | Vulkan 1.1 render-graph executor and barriers | `PENDING` | No graph executor or graph barrier implementation. |
| 10 | Graph-backed triangle and M1 regression gate | `PENDING` | Existing M1 direct renderer retained; no graph-backed path. |
| 11 | Minimum 2D renderer | `PENDING` | No 2D implementation. |
| 12 | Minimal forward 3D renderer | `PENDING` | No 3D implementation. |
| 13 | Benchmarks, capture and backend conformance | `PENDING` | No M2 benchmark/capture framework. |

## Increment 2 failure reconciliation

The supplied evidence archive is `MEngine-M2-Increment02-20261222T114109Z-37334.tar.gz`, SHA-256:

`8b64d16f0720bdc2e645dc0729baf3922a11c1c9d8993907efb2441c28d6710a`

Its run directory is preserved under `artifacts/m2/archlinux/20261222T114109Z-37334/`. The original `REPORT.md`, `REPORT.json` and `results.tsv` agree on 23 operations: `PASS=15 FAIL=6 SKIPPED=2`, overall failure, script exit 1.

### Six failures

1. `vulkan-loader`: false-negative script check. `vulkaninfo --summary` succeeded, all four CMake configure logs found `/usr/lib/libvulkan.so`, and Vulkan pkg-config reported 1.4.370. The old script relied on `ldconfig -p` only. The report did not preserve the predicate's numeric exit code; its false result is the recorded failure.
2. `gcc-debug-build`: compile error at `vulkan_backend.cpp:1228`; code accessed nonexistent `DeviceRejection::priority`.
3. `gcc-release-build`: same source/API mismatch as GCC Debug.
4. `clang-debug-build`: same source/API mismatch; the log also recorded a non-fatal signedness warning in JSON escaping.
5. `clang-release-build`: same source/API mismatch and the same non-fatal warning.
6. `gpu-report-headless`: executable was not produced because GCC Debug failed, so no child command ran. This was a blocked downstream operation, not an independent JSON/runtime defect.

The source correction now consumes the normalized `DeviceRejection::reason` values defined by Increment 1 and does not modify the public contract. Preferred/Optional feature gaps remain preference diagnostics rather than hard rejections. The JSON escaping loop now performs an explicit unsigned-byte conversion.

### Two skipped operations

- `gpu-report-surface`: no child command ran. The run environment had both `WAYLAND_DISPLAY=wayland-1` and `DISPLAY=:0`; the actual prerequisite missing was the GPU-report executable after the failed build. This is a build-blocked pending operation, not a compositor limitation. The verifier now reports it as `PENDING` when the executable is missing while a display is configured.
- `m1-direct-triangle`: intentionally opt-in. `MENGINE_RUN_M1_TRIANGLE=1` was not set; no child command ran. The interactive M1 regression was not re-executed in that run.

The exact evidence, commands where recorded, error output, classification, correction and regression test are in `docs/m2/increments/INCREMENT_02_FAILURE_ANALYSIS.md`. The original run did not include CTest XML, consumer logs, engine-generated GPU JSON, surface/swapchain logs, validation output or cleanup logs because compilation stopped before those stages.

## Corrections applied

- Fixed the Vulkan selector's invalid `DeviceRejection::priority` access without changing the Increment 1 public contract.
- Removed a Clang signedness warning in capability JSON escaping.
- Added CPU regression tests for Required vs Preferred/Optional device features and backend/API/UUID mismatch rejection.
- Corrected the GPU-report SDL initialization/window failure semantics: return skip 77 only when no display/video backend is configured; if a display/video backend is explicitly configured, initialization/window failure is a genuine failure (exit 1). No-device and zero-drawable capability cases retain explicit, documented non-success statuses.
- Corrected Arch loader detection to inspect the Vulkan pkg-config library directory and actual loader paths, using the `ldconfig` cache only as fallback.
- Corrected report operations so missing executables are `PENDING`, not cascading failures; skipped/pending operations are not counted as passes. Reports record per-operation command, exit code and log path when an operation was actually launched. The verifier parses CTest JUnit XML and records skipped test cases as a separate `SKIPPED` operation; a passing CTest process cannot hide skipped cases. Duplicate SDK-install operation recording was removed. Runtime timeouts remain failures.

These changes are source/script corrections. Their Arch graphics compilation/runtime verification is still pending.

## Debian verification (separate from Arch)

Environment: Debian GNU/Linux 13 x86-64; GCC/G++ 14.2.0; Clang/Clang++ 17.0.0 at `/usr/local/swift/bin/clang{,++}`; CMake 3.31.6; Ninja 1.12.1; Python 3.13.5.

| Compiler | Configuration | Static/shared SDK build | CTest | Independent consumers |
|---|---|---|---:|---|
| GCC 14.2.0 | Debug | Passed | 10/10 | Static and shared pass |
| GCC 14.2.0 | Release | Passed | 10/10 | Static and shared pass |
| Clang 17.0.0 | Debug | Passed | 10/10 | Static and shared pass |
| Clang 17.0.0 | Release | Passed | 10/10 | Static and shared pass |

Totals: **40/40 CTests** and **8/8** independently installed static/shared SDK consumer configure/build/run combinations. CMake preset parsing, shell syntax, JSON structural/schema validation and public-header isolation also passed. One initial Clang configure invocation used a non-existent absolute compiler path; it was discarded and a fresh build using the actual `/usr/local/swift/bin/clang` and `clang++` paths passed. One GCC Release batch was interrupted by the execution wrapper timeout; a resumed build completed and passed.

A fresh graphics-enabled CMake configure was attempted but stopped at missing SDL3 CMake package metadata (`SDL3Config.cmake`). Vulkan development headers and `/dev/dri` are also absent. Therefore the Vulkan and SDL3 translation units have not been compiled in this Debian workspace. No physical device, logical device, SDL surface, swapchain smoke, validation result or hardware capability report was generated here.

Full logs, CTest XML, consumer logs, compiler caches, environment and command ledger are under `artifacts/m2/failure-reconciliation/debian/20261222T115604Z/`. The final Debian host-guard run is under `artifacts/m2/archlinux/20261222T120909Z-3440/`; it is explicitly a Debian guard test and exited 2, not an Arch verification.

## Next Arch verification

From the extracted project directory on Arch:

```bash
chmod +x scripts/archlinux_m2_increment02_verify.sh
./scripts/archlinux_m2_increment02_verify.sh
```

To include the optional interactive M1 direct-triangle regression in the same run:

```bash
MENGINE_RUN_M1_TRIANGLE=1 ./scripts/archlinux_m2_increment02_verify.sh
```

Evidence is written to `artifacts/m2/archlinux/<UTC-run-id>/`. The script uses fresh GCC/Clang Debug/Release graphics build directories, CTest XML, SDK installs and independent consumers, headless/surface GPU report runs and per-operation result records. It uses no sudo, package installation or system configuration mutation. Exit codes: 0 all operations pass with no skipped/pending; 1 at least one failure; 2 unsupported host/architecture; 3 no failures but one or more skipped/pending operations.

## Preservation and scope

- M1 remains `M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`.
- M1 direct-renderer implementation and acceptance evidence remain unchanged.
- The 53 original Phase 0.1 planning files remain unchanged and their per-file manifest verifies.
- `dependencies/lock.json` remains byte-for-byte unchanged and `NOT_FROZEN`.
- No Increment 3 source is included.
- No Git commit, branch, remote, push or GitHub operation was performed.

**Increment 2 is NOT COMPLETE.** Source corrections are applied, but the fixed Vulkan translation units must compile on Arch and the device/logical-device, queue, headless JSON, SDL surface, real swapchain create/query/destroy, validation/cleanup and M1 regression evidence must be generated before acceptance.
