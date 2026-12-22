# ADR-030: Vulkan 1.1 render-graph execution profile

**Status:** Proposed — conformance-audited M2 planning; not accepted for implementation
**Date:** 2026-12-21
**Elaborates:** Phase 0.1 ADR-003, Master Architecture §§5.2–5.5, accepted M1 ADR-021/023.
**Supersedes:** None.

## Context

M2 must build an RHI and render graph without changing the approved minimum production runtime from Vulkan 1.1. Vulkan 1.3 dynamic rendering, synchronization2 and timeline semaphores are useful but cannot become accidental requirements for the baseline. Other planned backends do not share Vulkan's explicit queue/layout model.

## Decision proposed

1. The baseline Vulkan backend uses `VkRenderPass` and `VkFramebuffer`; common `RenderPassSignature` captures attachment formats, samples, load/store and clear semantics. M2's portable pass model is one subpass per graph pass.
2. The graph executor uses `vkCmdPipelineBarrier` with Vulkan 1.1 stage/access masks and image layouts. Buffer/image ranges are translated into the corresponding Vulkan barrier structures.
3. Cross-queue transfers use binary semaphores and matching release/acquire ownership barriers only when an actual queue split is enabled and the scheduler can prove dependencies. The first graph executor remains on one graphics queue.
4. Completion uses `VkFence`-backed submission tickets. Timeline semaphores and synchronization2 are optional capability extensions, not baseline requirements.
5. The graph builder/compiler remain backend-neutral. Vulkan translates abstract resource states to Vulkan layouts/stages/access masks; graph code does not include `VkImageLayout`, `VkPipelineStageFlags` or other native Vulkan declarations.
6. Imported resources provide explicit initial state and ownership; transient resources begin undefined. Graph versions and access declarations determine RAW/WAR/WAW dependencies, load/store validity, subresource overlap and final presentation state.
7. The Vulkan presentation path tracks swapchain generations and retains M1's per-image present-semaphore ownership. Graphics queue completion is not mistaken for present-engine completion; generation retirement uses an actual present ownership/completion rule or explicit teardown fallback.
8. GL-family future backends may use FBO/state tracking and API-appropriate memory barriers; WebGL2 uses browser-managed framebuffer semantics; WebGPU uses pass encoders/usage validation. These are documented differences, not claims of identical behavior.
9. M1's accepted direct triangle path and frame ownership rules remain regression paths during M2 migration.

## Affected Phase 0.1 requirements and decisions

- Master Architecture §§5.1–5.5 and §14.
- `GRAPHICS_BACKENDS.md` §§1–2, 4–8.
- Requirements inventory rows “RHI”, “Backends”, “Shaders”, “Rendering 2D” and “Rendering 3D”.
- ADR-003 (Vulkan-first with independent backend APIs), ADR-007 (resource ownership), ADR-015 (thread ownership), and accepted M1 ADR-021/023 (Vulkan render pass/frame synchronization).

## Alternatives considered

- Require Vulkan 1.3 dynamic rendering: rejected because it violates the Phase 0.1 Vulkan 1.1 production minimum.
- Use `vkCmdPipelineBarrier2`, synchronization2 or timeline semaphores in the baseline: rejected for the same version/profile reason.
- Use a single opaque render-target callback and expose native barriers to graph clients: rejected because resource-state/dependency correctness could not be enforced.
- Model all future backends as explicit Vulkan-style queues/swapchains: rejected because GL/WebGL/WebGPU do not expose identical queue/presentation models.
- Enable multi-queue execution immediately: rejected until capability, dependency, ownership-transfer and completion tests prove it safe.

## Compatibility consequences

- M2 runs on a conformant Vulkan 1.1 device without requiring a higher runtime feature tier.
- Pipeline/render-pass compatibility is portable enough for the initial raster baseline without exposing native subpasses.
- Graph state/access declarations remain API-neutral; backend maps them to Vulkan or future backend state models.
- Future optional Vulkan features remain additive and capability-gated.
- Direct M1 renderer remains available until graph output/resize/synchronization/validation parity is proven.

## Test and migration implications

- CPU graph compiler tests validate state transitions, version lineage, read-before-write, subresource overlap and deterministic barrier plans.
- Vulkan tests validate upload→vertex/index, transfer→sample, color/depth attachment→read, write-after-write and present transitions under validation.
- Execute direct and graph-backed triangle, deterministic 2D and forward 3D sample on Vulkan; retain image tolerances, graph dumps, capability report and validation logs.
- Resize tests verify generation retirement and per-image presentation semaphore ownership.
- Audit source/build artifacts to ensure the mandatory path has no dynamic-rendering, synchronization2 or timeline-semaphore dependency.

## M2 constraints

No OpenGL/GLES/WebGL2/WebGPU renderer is implemented in M2. Their profiles/contract tests are prepared only. Vulkan 1.1 remains the required runtime baseline. This proposed ADR is not implementation approval.
