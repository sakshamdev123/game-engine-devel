# M2 Implementation Status

**Overall:** `IN_PROGRESS — M1 ACCEPTED / M2 NOT ACCEPTED`  
**Increment 1:** `COMPLETE — CPU TESTED (DEBIAN)`  
**Increment 2:** `SOURCE CORRECTION APPLIED — ARCH GRAPHICS RE-VERIFICATION REQUIRED`  
**Development environment:** Debian GNU/Linux 13 x86-64.  
**Target environment:** User-managed Arch Linux x86-64; no remote access from this workspace.

## Increment status

| Increment | Work package | Status | Evidence boundary |
|---:|---|---|---|
| 1 | Portable RHI contracts, backend identities and capabilities | `COMPLETE — CPU TESTED (DEBIAN)` | Fresh GCC/Clang Debug/Release core-only builds; 10/10 CTests per configuration (40/40); eight installed static/shared consumers pass. |
| 2 | Vulkan 1.1 backend adapter and runtime capability report | `SOURCE IMPLEMENTED — ARCH GRAPHICS RE-VERIFICATION REQUIRED` | Latest supplied Arch runs `20261222T123640Z-45602` and `20261222T123802Z-46330`: each reports 16 PASS, 4 FAIL, 18 PENDING and 1 SKIPPED. All four builds failed on one source namespace error in the GPU-report example. That source is corrected in this package; it has not yet been graphics-rebuilt on Arch. |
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

## Latest Arch evidence: two runs

The user supplied `MEngine-M2-Increment02-Arch-Evidence.tar.gz`, SHA-256:

`463d9add83057d6d0326d0ddca2ad08a22c965c7bee9925862decbfd89b90a77`

It contains the two run directories below. The raw per-run summaries (`REPORT.md`, `REPORT.json`, `results.tsv`) agree on 39 operations each:

| Run | PASS | FAIL | PENDING | SKIPPED | Overall / exit |
|---|---:|---:|---:|---:|---|
| `20261222T123640Z-45602` | 16 | 4 | 18 | 1 | FAIL / 1 |
| `20261222T123802Z-46330` | 16 | 4 | 18 | 1 | FAIL / 1 |

The four failures in each run are GCC Debug, GCC Release, Clang Debug and Clang Release build operations. The compiler diagnostic is the same in all eight invocations: `examples/gpu_report/main.cpp:158` used unqualified `Sdl3Window`, while the class is declared in `mengine::platform`. The source now uses `mengine::platform::Sdl3Window`. This is one source defect repeated across four configurations in two runs, not eight independent defects.

All four CMake configure operations passed in both runs. Both `rhi_vulkan` translation units, the M1 Vulkan context, and SDL3 window translation units were compiled in all eight partial build directories. The final GPU-report example failed to compile, so neither `mengine_gpu_report` nor `mengine_triangle` was linked. Consequently, CTest, install, consumers, GPU report runtime, SDL surface/swapchain runtime, validation/cleanup and M1 interactive execution were not reached.

### Eighteen pending and one skipped per run

- Four CTest operations were blocked by failed builds; they were not launched.
- Four install operations were blocked by failed builds; they were not launched.
- Four static and four shared consumer operations were blocked because install was not reached; they were not launched.
- The headless and surface GPU-report commands were not launched because `mengine_gpu_report` did not exist. Both Wayland and X11 display environment variables were set, so the surface operation was build-blocked, not compositor-limited.
- `m1-direct-triangle` was recorded SKIPPED in both raw reports. Run 2 was described by the user as invoked with `MENGINE_RUN_M1_TRIANGLE=1`, but the raw environment record did not capture that variable. The report stores a placeholder command, `exit_code=NOT_RUN`, no interactive log exists, and `mengine_triangle` is absent from all partial build directories. Therefore the triangle child process did not launch. Given the user-supplied Run 2 flag, its correct interpretation is BLOCKED/NOT_LAUNCHED, not an optional skip. The archive cannot independently prove whether the earlier script read the variable.

The exact eight failed build records and all 19 non-passing operations per run are classified in `docs/m2/increments/INCREMENT_02_ARCH_FAILURE_ANALYSIS.md`. The complete list of evidence files, missing logs and run comparison is in `docs/m2/increments/INCREMENT_02_ARCH_EVIDENCE_INVENTORY.md`.

### Corrections in this package

1. `examples/gpu_report/main.cpp`: qualify the private SDL window type as `mengine::platform::Sdl3Window`, matching the declaration and the compiler diagnostic. This is the direct correction for all four build failures per run.
2. `scripts/archlinux_m2_increment02_verify.sh`: capture `MENGINE_RUN_M1_TRIANGLE` in `environment.txt`. A requested but missing triangle executable is BLOCKED/NOT_LAUNCHED; an unrequested regression is SKIPPED/NOT_LAUNCHED; a built executable with no configured display is CAPABILITY_LIMITED; only a requested, built executable with a configured display is launched under timeout.
3. `scripts/lib/mengine_m1_triangle_gate.sh` and `tests/scripts/test_m1_triangle_gate.sh`: independently cover the four gate outcomes.
4. The verifier keeps command/exit/log data per operation and preserves `NOT_LAUNCHED` separately from a child exit status. The raw pre-correction reports remain unchanged and are preserved for audit.

These are source/script corrections. **The Arch graphics matrix has not yet been rerun after the namespace correction.**

## Debian verification (separate from Arch)

Environment: Debian GNU/Linux 13 x86-64; GCC/G++ 14.2.0; Clang/Clang++ 17.0.0 at `/usr/local/swift/bin/clang{,++}`; CMake 3.31.6; Ninja 1.12.1; Python 3.13.5.

| Compiler | Configuration | Static/shared SDK build | CTest | Independent consumers |
|---|---|---|---:|---|
| GCC 14.2.0 | Debug | Passed | 10/10 | Static and shared pass |
| GCC 14.2.0 | Release | Passed | 10/10 | Static and shared pass |
| Clang 17.0.0 | Debug | Passed | 10/10 | Static and shared pass |
| Clang 17.0.0 | Release | Passed | 10/10 | Static and shared pass |

Totals: **40/40 CTests** and **8/8** independent installed static/shared SDK consumer configure/build/run combinations. The standalone M1 triangle gate test passed all four states; CMake preset parsing, shell syntax, JSON fixture schema validation and public-header isolation also passed.

A graphics-enabled CMake configure was attempted but stopped at missing SDL3 CMake metadata (`SDL3Config.cmake`). Vulkan development headers and `/dev/dri` are also absent. Therefore the corrected GPU-report example and Vulkan/SDL translation units have **not** been compiled in this Debian workspace. No physical-device, logical-device, SDL surface, swapchain, validation or GPU runtime report was produced here.

Fresh logs, CTest XML, installed prefixes/manifests and consumer logs are under `artifacts/m2/failure-reconciliation/debian/20261222T174500Z-debian-final/`. The script host-guard test is under `artifacts/m2/script-host-guard/debian/20261222T130447Z-2747/` and is explicitly a Debian test that exited 2, not an Arch run.

## Next Arch verification

Run on the target Arch machine from the extracted project directory:

```bash
chmod +x scripts/archlinux_m2_increment02_verify.sh
./scripts/archlinux_m2_increment02_verify.sh
```

To request the interactive M1 triangle regression in that same run:

```bash
MENGINE_RUN_M1_TRIANGLE=1 ./scripts/archlinux_m2_increment02_verify.sh
```

The updated script records the flag in `environment.txt`. If the binary is not built, the operation is BLOCKED and explicitly NOT_LAUNCHED. If it is built and a display is configured, it launches the application with a 600-second timeout; close the triangle window normally to complete the regression operation.

Evidence is written to `artifacts/m2/archlinux/<UTC-run-id>/`. The verifier uses fresh GCC/Clang Debug/Release graphics build directories, CTest XML, SDK installs/consumers, headless/surface report runs and per-operation result records. It does not use sudo, install packages or modify system configuration. Exit codes: 0 all operations pass with no pending/skipped; 1 one or more failures; 2 unsupported host/architecture; 3 no failures but one or more blocked/skipped/capability-limited/not-applicable operations remain.

## Preservation and scope

- M1 remains `M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`.
- M1 direct-renderer implementation and acceptance evidence remain unchanged.
- The 53 original Phase 0.1 planning files remain unchanged and their manifest verifies.
- `dependencies/lock.json` remains byte-for-byte unchanged and `NOT_FROZEN`.
- No Increment 3 source is included.
- No Git commit, branch, remote, push or GitHub operation was performed.

**Increment 2 is NOT COMPLETE.** The source fix is applied and CPU/development checks pass, but the fixed graphics builds, logical-device creation, headless JSON, SDL surface, real swapchain create/query/destroy, validation/cleanup and M1 regression must produce fresh successful Arch evidence before Increment 2 acceptance.
