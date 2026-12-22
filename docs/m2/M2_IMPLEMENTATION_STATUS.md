# M2 Implementation Status

**Overall:** `IN_PROGRESS — M1 ACCEPTED / M2 NOT ACCEPTED`  
**Current completed increment:** 1 of 13  
**Development environment:** Debian GNU/Linux 13 x86-64  
**Target hardware environment:** user-managed Arch Linux x86-64; not accessible from this workspace.

## Increment status

| Increment | Work package | Status | Evidence boundary |
|---:|---|---|---|
| 1 | Portable RHI contracts, backend identities and capabilities | `COMPLETED — CPU TESTED (DEBIAN)` | Four compiler/configuration builds; 24/24 CTests; four installed static/shared external consumers |
| 2 | Vulkan 1.1 backend adapter and runtime capability report | `PENDING` | SDL3/Vulkan development headers are unavailable in Debian; no implementation files added yet |
| 3 | Resource identity registry and CPU/GPU ownership bookkeeping | `PENDING` | Handle value types exist from Increment 1; registry/ownership behavior is not implemented |
| 4 | Vulkan buffers, textures, views, samplers and allocation | `PENDING` | No Vulkan resource implementation |
| 5 | Command context, queue/executor, frame contexts and completion | `PENDING` | Portable interfaces only; no submission implementation |
| 6 | Host-native shader tool and reproducible shader packages | `PENDING` | No shader tool implementation; shader compiler unavailable here |
| 7 | Logical bindings, pipelines, render passes and framebuffers | `PENDING` | Portable descriptors/interfaces only; no backend implementation |
| 8 | Render-graph builder and CPU compiler | `PENDING` | No graph builder/compiler source or CPU graph tests yet |
| 9 | Vulkan 1.1 render-graph executor and barriers | `PENDING` | No executor or Vulkan barrier implementation |
| 10 | Graph-backed triangle and M1 regression gate | `PENDING` | Existing M1 direct renderer preserved; no graph path |
| 11 | Minimum 2D renderer | `PENDING` | No renderer implementation |
| 12 | Minimal forward 3D renderer | `PENDING` | No renderer implementation |
| 13 | Benchmarks, capture and backend conformance | `PENDING` | No M2 benchmark/capture/runtime evidence |

## M1 preservation

- M1 accepted archive SHA-256 remains `be5927b242223422a99b90912afe9d53f4245fe8af5ec9572fe7da6c1ae3ef4e` and its exact archive is retained in `artifacts/m1/frozen/`.
- Existing `src/core/`, `src/platform/` and `src/graphics/vulkan/` M1 implementation files were not modified in Increment 1.
- Existing M1 acceptance summaries/evidence and the full original Phase 0.1 package remain present.
- `dependencies/lock.json` remains `NOT_FROZEN` and was not modified.

## Environment separation

All new build/test results in `artifacts/m2/increment-01/` are Debian core-only results. `scripts/archlinux_m2_increment01_verify.sh` is the corresponding user-run Arch CPU-only verification script; it was syntax-checked and its host guard returned the expected non-Arch exit code on Debian, but it has not been run on Arch. No Arch build, SDL3/Vulkan compilation, software Vulkan or physical Intel GPU test was performed during this increment. The accepted M1 Arch hardware evidence remains the prior user-supplied M1 evidence; it is not evidence for M2.

## Next work

Increment 2 is the next authorized step: adapt the accepted M1 Vulkan instance/device/surface/swapchain selection into an internal Vulkan RHI backend and emit a runtime capability report. It must be compiled and runtime-tested with real SDL3/Vulkan development dependencies; it will not be marked complete based on source review alone.
