# M2 Implementation Plan — Incremental Work Packages

**Status:** Implementation authorized. Increment 1 (portable RHI contracts) is complete and CPU-tested on Debian; Increment 2 is next.
**Architecture authority:** The original Phase 0.1 package and the conformance matrix in this directory.
**Approval:** Explicit user authorization was received on 2026-12-22. All implementation remains constrained by the approved M2 scope and the unchanged Phase 0.1 architecture.

## Prerequisite — baseline and source-package discipline

- Start from the supplied M2 planning-review source package, which preserves the accepted M1 snapshot and planning history. The user manages all local Git operations; implementation deliveries do not create branches, commits, remotes, tags or pushes.
- Keep M1 direct-renderer source and behavior available throughout M2.
- Add an independently selectable RHI/graph path. Do not switch the triangle default until graph parity, resize, presentation, synchronization, validation and shutdown evidence pass.
- Keep static/shared SDK products as the only installable library products; internal component targets remain private.
- Preserve the versioned C ABI and do not broaden its surface as an M2 substitute for M3.
- Keep `dependencies/lock.json` at `NOT_FROZEN` until the complete ADR-017 gate is satisfied.
- Use host-native tools for shader processing; never execute target binaries as host tools (ADR-013).
- Increment status and verified evidence are tracked in `M2_IMPLEMENTATION_STATUS.md`; the first completed work package is recorded in `increments/INCREMENT_01_PORTABLE_RHI_CONTRACTS.md`.

## Increment 1 — Portable RHI contracts, backend identities and capabilities

**Traceability:** Master Architecture §§5.1–5.4; `GRAPHICS_BACKENDS.md` §§1, 4–8; requirements matrix rows “RHI” and “Backends”; ADR-003/004.

**Deliverables:** backend IDs that distinguish Vulkan, desktop GL 4.6, GLES 3.x, WebGL2 and optional WebGPU; engine-owned device/feature/resource/access descriptors; portable command-context and presentation-target semantics; typed optional extensions for explicit queue topology, async transfer, explicit swapchain image acquisition, compute, queries and native interop.

**Acceptance:** GCC/Clang public-header compile and self-containment tests without native graphics headers; no SDL/Vulkan/GL/GLES/Web SDK leakage; feature validation/rejection tests; synthetic capability profile tests; no false backend targets or support claims; unchanged M1 build/tests.

## Increment 2 — Vulkan 1.1 backend adapter and runtime capability report

**Traceability:** Master Architecture §§5.1, 5.3–5.4; `GRAPHICS_BACKENDS.md` §§1–2, 4.4; roadmap M2 capability report; ADR-003; M1 ADR-021/023/025.

**Deliverables:** `rhi_vulkan` adapter for M1 instance/device/surface/swapchain selection; actual device capability snapshot and a runtime JSON/text report. Report physical-device name, vendor/device IDs, UUID, driver/API version, queues, presentation support, format/usage/sample support, limits, enabled/unavailable features and explainable selection rationale.

**Acceptance:** actual Vulkan enumeration on supported host; report fields sourced from runtime queries, not constants; device UUID/preference and split graphics/present selection; capability rejection tests; SDL remains behind platform surface provider; M1 direct renderer still works.

## Increment 3 — Resource identity, registry and CPU/GPU ownership bookkeeping

**Traceability:** Master Architecture §4.4; requirements rows “Memory” and “RHI”; ADR-007/015; M1 ADR-023.

**Deliverables:** generational resource IDs qualified by device epoch; explicit RAII owners; registry validation; command-recording reference tokens; per-real-queue completion sets; deferred destruction records; resource diagnostics.

**Acceptance:** stale generation/epoch rejection; move/drop/double-release tests; recorded-but-unsubmitted reference retention and discard release; submitted-use retention until all queue tickets complete; device-loss invalidation and non-blocking error propagation; sanitizer/property/failure-injection tests.

## Increment 4 — Vulkan buffers, textures, views, samplers and conservative allocation

**Traceability:** Master Architecture §5.2; requirements row “RHI”; `MODULE_DEPENDENCIES.md` rendering/RHI ownership; ADR-007/003.

**Deliverables:** validated buffers/images, texture views, samplers, staging upload/readback where supported, explicit memory requirements and ownership. Start with conservative dedicated allocations or a simple suballocator only after memory type/alignment rules are covered. Physical aliasing remains off by default.

**Acceptance:** format × usage × sample validation; allocation/binding failure injection and reverse unwind; software Vulkan create/upload/readback tests where supported; Intel validation create/use/retire/destroy tests; no unsafe aliasing.

## Increment 5 — Command context, queue/executor, frame contexts and completion

**Traceability:** Master Architecture §§4.4, 5.2; requirements row “RHI”; ADR-015/007; M1 ADR-023.

**Deliverables:** portable ordered render-command context; backend-owned command-pool/buffer machinery; explicit executor submission; frame-context ring; fence-backed completion tickets and binary semaphore dependencies in Vulkan. Optional queue topology is queried rather than assumed.

**Acceptance:** command state-machine and thread-affinity tests; frame context cannot reset before completion; ticket completion is tied to the actual queue; cross-queue bookkeeping tests; Vulkan submission/presentation validation; no mandatory sync2/timeline semaphore; command storage remains backend-private where a future API does not expose command pools.

## Increment 6 — Host-native shader tool and reproducible shader packages

**Traceability:** Master Architecture §5.5; roadmap M2 “shader tool”; requirements row “Shaders”; `MODULE_DEPENDENCIES.md` host-tools ownership; ADR-013/017.

**Deliverables:** host-native `shaderc`/shader-tool command under `tools/`; Vulkan GLSL/HLSL-authored M2 variants compiled to Vulkan 1.1 SPIR-V using qualified glslang or shaderc; recursive include dependency tracking; source/include SHA-256, compiler identity/version, flags/defines, backend/profile, stage/entry point, output digest and reflection/interface metadata. Run `spirv-val` for the Vulkan 1.1 target when available in the required qualification job.

**Acceptance:** repeated clean builds with identical qualified tool/input/options produce the same artifact digest; changing any included source/compiler/define/profile invalidates the cache key; entry-point/stage/binding/vertex/fragment interface metadata is validated; malformed source and invalid SPIR-V fail with actionable diagnostics; host tool does not link target libraries; no cross-backend translation is claimed.

## Increment 7 — Logical bindings, pipelines, render passes and framebuffers

**Traceability:** Master Architecture §5.2/5.5; `GRAPHICS_BACKENDS.md` §§4–7; requirements row “RHI”; ADR-003.

**Deliverables:** backend-neutral logical binding groups and pipeline layouts; graphics pipeline descriptions; render-pass signatures, attachment load/store and clear behavior; framebuffer contracts. Vulkan maps to descriptor sets/layouts, graphics pipelines, `VkRenderPass` and `VkFramebuffer`.

**Acceptance:** reflection-to-layout/interface validation; descriptor/binding capability rejection; pipeline/render-pass compatibility tests; Vulkan 1.1 pipeline and draw test; no dynamic rendering; native objects remain backend-private.

## Increment 8 — Render-graph builder and CPU compiler

**Traceability:** Master Architecture §5.2; requirements row “RHI”; roadmap M2 render-graph baseline; `MODULE_DEPENDENCIES.md` `rendering/rendergraph`; ADR-028.

**Deliverables:** imported/transient resource declarations, immutable versions, pass reads/writes and subresource ranges, explicit side effects, load/store intent, dependency DAG, validation, deterministic sort, cycle diagnostics, lifetime intervals and deterministic text/DOT/JSON exports.

**Acceptance:** CPU-only/property tests for RAW/WAR/WAW, multiple readers, chained writes, clear/load/discard rules, read-before-write, overlapping/disjoint subresources, conflicting writes, external/present side effects, cycles, deterministic order and lifetime intervals. No GPU is required and results are labelled CPU-only.

## Increment 9 — Vulkan 1.1 render-graph executor and barrier generation

**Traceability:** Master Architecture §§5.2–5.4; `GRAPHICS_BACKENDS.md` §§2, 4, 7–8; ADR-003/007; proposed ADR-030.

**Deliverables:** graph resource realization; same-queue state tracking; `vkCmdPipelineBarrier` for buffer/image hazards and layouts; Vulkan 1.1 render-pass/framebuffer execution; present transition; generation-scoped resources; optional split-queue release/acquire only after capability detection and tested semaphore path.

**Acceptance:** barrier unit tests for upload→vertex/index, transfer→sample, color/depth attachment→read, write-after-write and present; graph clear/triangle runtime on Vulkan 1.1; validation-clean resize/recreation; async transfer remains disabled unless its full queue and ownership tests pass. No `vkCmdPipelineBarrier2`, timeline semaphore or dynamic rendering on baseline.

## Increment 10 — Graph-backed triangle and M1 regression gate

**Traceability:** roadmap M1/M2; ADR-020/003; M1 ADR-021/023/026; `M2_REGRESSION_STRATEGY.md`.

**Deliverables:** select direct M1 or graph-backed triangle at runtime/build; keep the direct path as a regression fixture until parity is demonstrated.

**Acceptance:** both paths compile and run; graph path presents on Intel Vulkan; image comparison uses documented tolerance; frame synchronization, resize/swapchain generation, deferred destruction, validation and shutdown pass; M1 SDK consumers still pass. Re-run physical Intel acceptance for renderer/lifetime changes.

## Increment 11 — Minimum 2D renderer

**Traceability:** roadmap M2 scope; Master Architecture §5; requirements row “Rendering 2D”; `MODULE_DEPENDENCIES.md` `renderer2d`.

**Deliverables:** orthographic camera and viewport; sprite quads; atlas regions; basic batching; basic alpha/blend states; text quads using a supplied glyph atlas; deterministic sample scene. No font rasterizer/importer or M4 gameplay layer.

**Acceptance:** predictable camera/viewport mapping; atlas UV correctness; batch boundaries for texture/material/state/capacity changes; blend correctness; glyph quad layout; CPU batch-builder tests; Vulkan image-regression run on software and physical Intel where available.

## Increment 12 — Minimal forward 3D renderer

**Traceability:** roadmap M2 scope; Master Architecture §5; requirements row “Rendering 3D”; `MODULE_DEPENDENCIES.md` `renderer3d`.

**Deliverables:** basic indexed mesh vertex/index data; camera view/projection transforms; depth attachment/test; minimal forward pipeline and deterministic mesh/camera sample.

**Acceptance:** matrix/coordinate convention tests; vertex/index binding validation; depth-order correctness; graph pass/attachment checks; Vulkan image-regression on software and physical Intel where available. No PBR, advanced lighting/shadows, skeletal animation or full importer.

## Increment 13 — Backend conformance preparation, benchmark/capture and final qualification

**Traceability:** Master Architecture §§5.1–5.5, 14; `GRAPHICS_BACKENDS.md` §§1, 4, 8; roadmap M2 acceptance; requirements rows “Backends”, “Shaders”, “RHI”; ADR-003/004/016.

**Deliverables:** reusable backend conformance definitions and capability tests; only Vulkan adapter is executed. Deterministic 2D and forward 3D benchmark manifests/results; graph/resource/draw/batch statistics; CPU recording/submission timing; GPU timestamp timing where supported; at least one genuine Vulkan frame-capture artifact where a suitable capture tool is available; full regression report.

**Acceptance:** capability tables advertise only tested Vulkan features; future backend conformance definitions are API-specific and do not create empty backend targets; benchmark records include test scene, seed, extent, compiler/flags, commit, device/driver/tool IDs, warmup/sample count and distributions; CPU and GPU values are separate; capture is an actual Vulkan frame with capture tool/device/driver metadata; M1 direct triangle, graph triangle, 2D, 3D, lifetime, resize, validation and SDK consumer gates pass.

## Increment exit reporting

Each increment report records commit, OS/environment, compiler and version, CMake/build mode, dependency identities, exact commands, configured/compiled/linked/installed/runtime-verified states, test class and log paths. CPU-only, software Vulkan, physical Intel, capture and benchmark evidence remain separate. A skipped or unavailable test is never a pass. If an increment changes renderer, synchronization or resource lifetime code, rerun the relevant physical Intel regression gates.
