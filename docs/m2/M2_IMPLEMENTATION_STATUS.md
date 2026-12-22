# M2 Implementation Status

**Overall:** `IN_PROGRESS — M1 ACCEPTED / M2 NOT ACCEPTED`  
**Completed increments:** 1 complete; 2 source implemented with graphics verification pending; reported Arch run has six failures and two skipped/pending operations whose raw evidence is not yet available  
**Development environment:** Debian GNU/Linux 13 x86-64  
**Target environment:** user-managed Arch Linux x86-64; not accessible from this workspace.

## Increment status

| Increment | Work package | Status | Evidence boundary |
|---:|---|---|---|
| 1 | Portable RHI contracts, backend identities and capabilities | `COMPLETED — CPU TESTED (DEBIAN)` | Four GCC/Clang Debug/Release core-only builds; 9/9 CTests each in the current combined suite; installed consumer evidence in increment-02 matrix |
| 2 | Vulkan 1.1 backend adapter and runtime capability report | `SOURCE IMPLEMENTED — ARCH RUN REPORTED 15 PASS / 6 FAIL / 2 SKIPPED; FAILURE ANALYSIS OPEN` | The user reports Arch run `20261222T101917Z-30908` as 15/6/2, but raw `REPORT.md`, `REPORT.json`, `results.tsv` and operation logs are absent from the supplied package. The six failures and two skips cannot be diagnosed without them. On Debian, the core-only matrix passes; SDL3/Vulkan translation units remain uncompiled because required development packages are absent. |
| 3 | Resource identity registry and CPU/GPU ownership bookkeeping | `PENDING` | Resource identity value types exist from Increment 1; registry/ownership behavior is not implemented |
| 4 | Vulkan buffers, textures, views, samplers and allocation | `PENDING` | No full Vulkan resource implementation |
| 5 | Command context, queue/executor, frame contexts and completion | `PENDING` | No command submission/completion implementation |
| 6 | Host-native shader tool and reproducible shader packages | `PENDING` | No M2 shader tool implementation |
| 7 | Logical bindings, pipelines, render passes and framebuffers | `PENDING` | Portable descriptors exist; backend implementation is pending |
| 8 | Render-graph builder and CPU compiler | `PENDING` | No graph builder/compiler source |
| 9 | Vulkan 1.1 render-graph executor and barriers | `PENDING` | No graph executor or graph barrier implementation |
| 10 | Graph-backed triangle and M1 regression gate | `PENDING` | Existing M1 direct renderer retained; no graph-backed path |
| 11 | Minimum 2D renderer | `PENDING` | No 2D implementation |
| 12 | Minimal forward 3D renderer | `PENDING` | No 3D implementation |
| 13 | Benchmarks, capture and backend conformance | `PENDING` | No M2 benchmark/capture framework |

## Increment 2 implementation details

- Internal CMake object target: `rhi_vulkan`; its objects are linked into the existing static/shared SDKs only when graphics is enabled.
- Private backend: `src/graphics/vulkan/vulkan_backend.hpp/.cpp` implements Vulkan 1.1 loader/instance setup, optional debug validation, physical-device discovery, identity/UUID/driver details, queue families, format feature masks, memory types/heaps, limits, features/extensions, and SDL surface capability queries.
- Device selection uses the established vendor-neutral policy, integrated/discrete/automatic/software preferences and stable UUID requests. Required features are filtered before ranking; preferred/optional missing features are recorded without rejecting the device. Split graphics/presentation families remain supported.
- Logical-device creation makes actual `vkCreateDevice`/`vkGetDeviceQueue` calls and exposes only engine-owned logical queue IDs through the typed queue-topology extension. Vulkan family indices stay in backend diagnostics.
- The private SDL bridge exposes required instance extensions, creates/destroys `VkSurfaceKHR`, and is implemented by the existing `Sdl3Window`. Surface format, color space, mode, image-count and extent queries are real Vulkan API calls when run.
- `mengine_gpu_report` is source-implemented; it supports a hidden SDL surface or explicit `--headless` discovery, GPU preference/UUID and validation policy. It creates a logical device and writes schema-v1 JSON.
- Increment 2 creates and destroys a short-lived `VkSwapchainKHR` smoke-test object and verifies its image enumeration, but does not acquire images, submit commands, present, create full RHI resources or implement command completion. The accepted M1 renderer remains the only verified swapchain/render/present path.
- The example JSON is a synthetic CPU fixture with an explicit marker, not physical-device evidence.

## Debian verification

- OS/toolchain: Debian GNU/Linux 13 x86-64; GCC/G++ 14.2.0; Clang/Clang++ 17.0.0; CMake 3.31.6; Ninja 1.12.1; Python 3.13.5.
- Fresh core-only GCC Debug, GCC Release, Clang Debug and Clang Release each passed 9/9 CTests (36/36 total).
- Eight compiler/configuration-matched installed static/shared SDK consumers built and executed successfully.
- Capability JSON serializer tests, Python structural validator and JSON Schema validation of the synthetic fixture passed.
- CMake presets parsed; public common header native-SDK boundary and all header self-containment tests passed; Arch verification script passed `bash -n` and its Debian host guard returned the expected code 2 with `host_os_id=debian`.
- Graphics-enabled CMake configure was attempted with GCC 14.2 and failed at `find_package(SDL3 3.2 CONFIG REQUIRED)` because `SDL3Config.cmake` is absent. `/usr/include/SDL3/SDL.h`, `/usr/include/vulkan/vulkan.h`, SDL3/Vulkan pkg-config metadata and `/dev/dri` are absent. Thus the `rhi_vulkan`, SDL3 and GPU report translation units have **not** been compiled on Debian, and no runtime GPU capability JSON, physical device enumeration or surface result was generated here.

Full logs/XML and the command/toolchain ledger are in `artifacts/m2/increment-02/`. No Debian evidence is represented as Arch or hardware verification.

## Arch verification

Run:

```bash
chmod +x scripts/archlinux_m2_increment02_verify.sh
./scripts/archlinux_m2_increment02_verify.sh
```

The script writes to `artifacts/m2/archlinux/<UTC-run-id>/` and uses no sudo, package installation or driver/system mutation. It builds the four fresh graphics configurations, tests, installs SDKs, builds external consumers and runs headless and SDL-surface `mengine_gpu_report` modes. Runtime report JSON is actual physical/software Vulkan output only when the loader and ICD enumerate a device. The M1 direct renderer regression is optional and interactive via `MENGINE_RUN_M1_TRIANGLE=1`; no such M2 run occurred in Debian.

## Preservation

- M1 remains `M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`.
- `src/graphics/vulkan/vulkan_context.cpp` and the direct M1 renderer implementation were not modified.
- `src/platform/sdl3_window.hpp/.cpp` were modified only to implement the private `VulkanSurfaceProvider` bridge; existing M1 window/input behavior remains in the same class and path. The Arch script supports a manual M1 triangle regression after this adapter change.
- All original Phase 0.1 files remain byte-for-byte unchanged; 53-file manifest check passes.
- The accepted M1 archive SHA-256 remains `be5927b242223422a99b90912afe9d53f4245fe8af5ec9572fe7da6c1ae3ef4e`.
- `dependencies/lock.json` remains unchanged and `NOT_FROZEN`.
- No Git/GitHub operation was performed.

## User-reported Arch Increment 2 run — raw evidence pending

The user reports Arch run `20261222T101917Z-30908` as `PASS=15 FAIL=6 SKIPPED/PENDING=2`. The target path is `/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T101917Z-30908`, which is on the user's separate Arch computer and is not mounted in this Debian workspace. The supplied M2 ZIP and available library files did not contain that run's `REPORT.md`, `REPORT.json`, `results.tsv` or individual failure logs. Therefore all six failures and both skips remain unclassified. No cause is inferred from the aggregate. The exact missing-evidence requirements and packaging command are in `docs/m2/increments/INCREMENT_02_FAILURE_ANALYSIS.md`.

A separate static source-review issue remains open: `mengine_gpu_report` currently returns CTest skip code `77` for SDL initialization/window-creation errors. This could mask a real runtime error as a skip when a display is available. It was not changed without the missing Arch operation-level evidence and is not attributed to any of the six failures. The Arch verifier's final report includes per-operation detail and returns `3` for a no-failure run containing skips/pending operations; its JSON overall status is `INCOMPLETE_SKIPPED_OR_PENDING`.

Latest Debian-only verification rerun: GCC Debug/Release and Clang Debug/Release each pass 9/9 CTests (36/36); all eight installed static/shared SDK consumers pass. Graphics-enabled compilation remains blocked by absent SDL3 development metadata/headers and Vulkan headers. See `artifacts/m2/failure-reconciliation/debian/`.
