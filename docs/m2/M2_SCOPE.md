# M2 Scope — Rendering Hardware Interface and Render Graph

**Milestone:** M2 — Rendering Hardware Interface and Render Graph
**Implementation status:** Approved scope; implementation in progress (Increment 1 complete, Increment 2 next)
**M1 baseline:** `mengine-m1-accepted` → `707b95291fe1340bac8e4ec29f560ce520f46d46`
**Architecture authority:** The 53-file Phase 0.1 snapshot at `planning/`, byte-preserved from the M1 baseline. This document clarifies that architecture; it does not supersede it.

## 1. Objective

Deliver the rendering foundation explicitly described by Phase 0.1: backend-independent RHI contracts, the first Vulkan RHI implementation, a shader host tool and shader-artifact path, a runtime GPU capability report, deterministic render-graph compilation/execution, a minimum 2D renderer, a minimum forward 3D renderer, and reusable backend conformance tests/profile definitions.

Vulkan is the only implemented graphics backend in M2. The common RHI must represent genuinely portable semantics and must not flatten Vulkan, desktop OpenGL 4.6, OpenGL ES 3.x, WebGL 2 and optional WebGPU into one assumed API model.

## 2. Authoritative Phase 0.1 relationship

The scope is directly required by:

- `planning/IMPLEMENTATION_ROADMAP.md`, “M2 — RHI and 2D/3D rendering baseline”;
- `planning/MASTER_ARCHITECTURE.md` §5.1–§5.5, §14 and §16;
- `planning/GRAPHICS_BACKENDS.md` §§1–8;
- `planning/MODULE_DEPENDENCIES.md` module ownership/DAG;
- requirements rows “Rendering 2D”, “Rendering 3D”, “RHI”, “Backends” and “Shaders” in `planning/requirements/REQUIREMENTS.md`;
- ADR-003, ADR-004, ADR-007, ADR-013, ADR-015 and ADR-017.

The detailed mapping is in `PHASE_0_1_CONFORMANCE_MATRIX.md`. No original Phase 0.1 file is changed by this review.

## 3. In scope

### 3.1 RHI and Vulkan implementation

- Portable engine-owned contracts for backend identity, physical/logical device descriptions, capabilities, feature requirements, resource descriptors, execution, commands, presentation, completion and diagnostics.
- Independent backend identities and implementation/build boundaries for Vulkan, desktop OpenGL 4.6, OpenGL ES 3.x, WebGL 2 and optional WebGPU. Only `rhi_vulkan` is implemented in M2.
- A Vulkan 1.1 adapter reusing and incrementally generalizing the accepted M1 device selection, SDL surface, swapchain, render pass, synchronization and diagnostics path.
- Queues/execution endpoints, command recording/submission, buffers, textures/images, views, samplers, shaders, logical bindings, graphics pipelines, render passes, framebuffers and presentation.
- Backend capability snapshots and a runtime, machine-readable GPU capability report.
- Scoped native backend extensions; native API types remain private to backend-specific headers and source.

### 3.2 Shader tool and artifact path

- A host-native MEngine shader tool, separate from target runtime binaries under the ADR-013 host/target split.
- Vulkan shader compilation to the SPIR-V target supported by the Vulkan 1.1 profile, using already qualified/available glslang or shaderc tooling.
- Source and recursive include dependency tracking, canonical dependency paths, source/include content hashes, compiler identity/version, command-line options, defines, entry point, stage, target profile and output digest in a reproducible manifest.
- SPIR-V validation with SPIRV-Tools where available and required for the Vulkan acceptance job; clear compiler/validator diagnostics.
- Reflection/interface metadata for M2 pipeline creation: entry points/stages, descriptor set and binding declarations, push-constant ranges if used, vertex input locations/formats and fragment output locations/formats.
- No full cross-backend shader translation in M2. Backend-specific shader artifact families remain later work.

### 3.3 Render graph

- Imported and transient resources, immutable logical resource versions, explicit read/write declarations and subresource ranges.
- RAW, WAR and WAW dependencies; multiple-reader handling; explicit side-effect and presentation dependencies.
- Validation for read-before-write, undefined loads, conflicting/ambiguous writes, access overlap and unsupported states.
- Deterministic topological sorting and actionable cycle diagnostics.
- First/last-use analysis; conservative transient pooling; physical memory aliasing disabled by default and available only after backend allocation-compatibility proof.
- Backend-neutral state/access intent translated into Vulkan 1.1 pipeline barriers, image layouts and queue ownership transfers when supported.
- Deterministic text, DOT and JSON diagnostics.

### 3.4 2D rendering baseline

- Orthographic camera and viewport/scissor handling.
- Sprite quads, texture-atlas regions and basic batching.
- Basic alpha/blend modes supported by the M2 Vulkan profile.
- Text quads consuming a supplied glyph atlas.
- Deterministic sample scene and batch/draw statistics.

The text path does not include font rasterization/import. The 2D path does not include a full scene/gameplay/UI system.

### 3.5 3D rendering baseline

- Basic mesh vertex/index buffers.
- Camera/view/projection transforms and viewport/depth state.
- Depth attachment and depth testing.
- Minimal forward rendering pipeline with a deliberately small material/lighting contract.
- Deterministic sample scene and draw/resource statistics.

This is a mesh/camera/forward baseline, not the M6 full 3D renderer.

### 3.6 Backend conformance preparation

- Backend-neutral conformance test definitions, capability-profile validation and reporting schema.
- Vulkan conformance suite execution in M2.
- Future backend adapters may register later against the same test definitions.
- The future GL/GLES/WebGL2/WebGPU identities and known differences remain explicit.

No empty backend targets or dummy implementations are added. A capability profile or conformance definition is not evidence that a backend exists.

### 3.7 Diagnostics, capture and performance evidence

- Resource identifiers/generations/device epochs; resource create/use/retire/destroy traces; queue/execution and submission diagnostics.
- Runtime capability JSON with selected device, IDs/UUID, driver/API versions, queue information, formats/usages, limits, enabled/unavailable features and selection rationale.
- Small deterministic 2D and forward 3D benchmark scenes, graph statistics, draw/batch counts, allocation summaries and CPU timings.
- GPU timestamp timings where the device/queue exposes valid timestamp support; unsupported GPU timing is reported as unavailable, never copied from CPU time.
- At least one genuine Vulkan frame-capture artifact plus tool/device/driver/commit metadata when an appropriate capture tool is available. Capture tooling is not a mandatory runtime/build dependency.

## 4. Out of scope and milestone boundaries

- **M3:** full SDK/C ABI hardening, language binding work, ABI diff/release policy and broader package compatibility work. M2 must preserve existing M1 SDK products/C ABI but must not expand into M3.
- **M4:** full ECS/GameObject gameplay integration, complete scene hierarchy/serialization workflow, custom Physics2D, full asset cooking/loading, game audio/animation and full game UI. M2 includes only the renderer-facing 2D baseline above.
- **M5:** editor implementation of any kind.
- **M6:** full PBR/advanced 3D renderer, advanced lighting/shadows, skeletal animation, full mesh import, Physics3D and advanced 3D scene/gameplay systems. M2 includes only the minimal forward mesh/camera/depth path above.
- **M7:** runtime player/headless profiles, project CLI, shader/asset cooking pipeline, manifests, dependency closure, plugin compatibility, Linux export and packaging workflows. M2 builds a host-native shader compiler tool and runtime shader artifacts only; it does not implement the M7 project/player cooking or export pipeline.
- **M8–M9:** production desktop OpenGL, GLES, WebGL2, Android and Windows backend/runtime implementation. M2 defines seams and conformance preparation only.
- **M10–M11:** language bindings and advanced systems.
- Full deferred/clustered rendering, ray tracing, mesh shaders, advanced post-processing, advanced material graphs, asynchronous multi-queue scheduling as the default, editor/game UI, physics and gameplay.
- Replacing or deleting the accepted M1 direct Vulkan path before graph-backed parity is demonstrated.

## 5. Normative technical constraints

- C++20; monolithic static/shared SDK products remain the installable products.
- Vulkan 1.1 is the normative runtime baseline. No required Vulkan 1.2/1.3 feature, dynamic rendering, synchronization2, `vkCmdPipelineBarrier2` or timeline semaphore.
- Vulkan 1.1 render passes/framebuffers, `vkCmdPipelineBarrier`, fences and binary semaphores are used on the baseline path.
- SDL3, Vulkan, GL/GLES and browser SDK headers/types do not leak into common public RHI headers.
- Backend identities remain independent. A shared `QueueIntent` or command-context contract does not imply every backend has native queue families or command pools.
- Portable presentation is defined as a presentation target/operation. Explicit image acquisition/swapchain-image enumeration is an optional typed capability; Vulkan implements it in M2, while APIs with browser/context-managed presentation are not forced to emulate it.
- Render-thread ownership and serial single-graphics-queue execution are the initial policy. Parallel recording and speculative multi-queue scheduling are deferred.
- GPU resource destruction waits for all recorded/submitted uses and required presentation ownership/completion. Per-queue completion tracking is used only for actual independently ordered queues.
- Physical memory aliasing is off by default.
- `dependencies/lock.json` remains `NOT_FROZEN` until ADR-017 qualification gates are met.

## 6. Deliverables

1. Versioned common RHI contracts/API documentation and public-header hygiene tests.
2. `rhi_vulkan` implementation and actual Vulkan capability-report command/output schema.
3. CPU resource registry, generational/device-epoch handles, RAII ownership and deferred retirement.
4. Vulkan buffer/image/view/sampler and shader/pipeline/render-pass/framebuffer resources.
5. Host-native reproducible shader tool, manifests, reflection metadata and SPIR-V validation path.
6. Command recording/submission, completion tickets, frame contexts and Vulkan 1.1 synchronization.
7. Render-graph builder/compiler/executor, state/barrier plan and DOT/JSON/text exports.
8. Graph-backed triangle plus retained direct M1 regression path.
9. Deterministic minimum 2D and forward 3D sample renderers.
10. Reusable backend conformance contracts/fixtures, with Vulkan as the only executed backend.
11. Automated regression, benchmark results, capture artifacts where available, validation logs and capability reports.
12. GCC/Clang Debug/Release static/shared build and independent SDK-consumer regression evidence.

## 7. Exit and approval boundary

M2 is complete only when every applicable requirement in `M2_ACCEPTANCE_CRITERIA.md` is supported by actual implementation and evidence. Build, link, install, CPU test, software Vulkan, physical GPU, capture and benchmark statuses are reported separately. No planning artifact satisfies implementation acceptance by itself.

This scope was conformance-audited against Phase 0.1 and explicitly authorized for implementation on 2026-12-22. The current status is maintained in `M2_IMPLEMENTATION_STATUS.md`. Scope boundaries remain binding: Vulkan is the only backend implemented in M2; no later milestone systems are included.
