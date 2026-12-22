# ADR-027: Common RHI contracts with explicit backend capability extensions

**Status:** Proposed — conformance-audited M2 planning; not accepted for implementation
**Date:** 2026-12-21
**Supersedes:** None. Elaborates Phase 0.1 ADR-003/004 and Master Architecture §§5.1–5.4.

## Context

Phase 0.1 requires five distinct backend identities: Vulkan, desktop OpenGL 4.6, GLES 3.x, WebGL2 and optional WebGPU. These APIs differ in queue submission, command storage, resource binding, state transition, shader, query and presentation models. A Vulkan-shaped public API would leak native types; a false common denominator would conceal meaningful native capability.

## Decision proposed

1. Define engine-owned common contracts only for semantics that are genuinely portable: backend identity, device/capability descriptions, buffers/textures/views/samplers, shader artifacts, logical bindings, raster pipeline state, render-target attachment intent, ordered render command context, execution/completion result, presentation target and diagnostics.
2. Preserve five distinct backend identities and separate implementation/build targets. M2 implements only `rhi_vulkan`. Future backends are not represented by empty targets or dummy renderer classes.
3. Use an ordered `IRenderCommandContext`/`ICommandExecutor` as the portable command/execution concept. Vulkan command pools/buffers remain backend-private. A context/immediate API is not forced to expose fake command pools.
4. Keep native queue topology as an optional typed extension. `QueueIntent` describes desired work; it does not guarantee the backend exposes native queue families. Async transfer is a typed capability available only with actual independent ordering and supported synchronization.
5. Use `IPresentationTarget` as the portable presentation contract. Explicit acquired swapchain images, image views and generation semantics are exposed through optional `IExplicitSwapchain`; context/browser-managed APIs do not have to emulate Vulkan swapchain images.
6. The common synchronization contract exposes only opaque completion where the selected backend can provide a real completion guarantee. Binary semaphores, fences and cross-queue dependencies are backend-private or optional typed capabilities, not universal common objects.
7. Represent capabilities as a snapshot of compiled backend support, API profile, driver/device, platform constraints and active renderer path. Include feature semantics, limits, formats/usages, queue/presentation data and unavailable reasons.
8. Distinguish `Required`, `Preferred` and `Optional` renderer feature requirements. A missing required feature fails with all rejection reasons; fallback for preferred/optional features is explicit and diagnosed.
9. Optional typed interfaces include compute commands, async transfer queue, indirect draw, GPU timestamp queries, external memory/semaphore interop and native backend access. A query returns an interface only when exact semantics can be honoured.
10. Native API headers/types/results remain in the backend-private implementation. Scoped native interop includes backend identity, object type, opaque handle, device epoch, lifetime and explicit state/synchronization reconciliation.

## Affected Phase 0.1 requirements and decisions

- Master Architecture §§5.1–5.4 and §14.
- `GRAPHICS_BACKENDS.md` §§1, 4–8.
- Requirements inventory rows “RHI”, “Backends” and “Shaders”.
- `MODULE_DEPENDENCIES.md` RHI/backend/rendergraph module rows and dependency DAG.
- ADR-003 (Vulkan-first, API-specific backends), ADR-004 (separate GL/GLES/WebGL identities), ADR-007 (opaque generational handles), ADR-013 (host/target split) and ADR-015 (thread ownership).

## Alternatives considered

- Vulkan types in common headers: rejected due to API lock-in and public SDK dependency leakage.
- One minimum feature set for every API: rejected because it erases genuine native functionality and misrepresents parity.
- One generic GL backend: rejected by ADR-004 because desktop GL, GLES and WebGL2 have different profiles/lifecycle.
- Universal native queue/command-pool API: rejected because several APIs do not expose equivalent queue families or command-pool semantics.
- Universal explicit swapchain-image API: rejected because context/browser-managed presentation does not expose equivalent acquired image objects.
- Universal binary semaphore object: rejected because dependency/synchronization semantics differ by API.
- Untyped `void*` as the primary extension system: rejected; opaque handles are limited to a scoped expert native-access extension.

## Compatibility consequences

- Public/common headers remain independent of SDL, Vulkan, GL, GLES and browser SDKs.
- M1's existing Vulkan backend is wrapped incrementally; its device/surface/swapchain implementation remains available as the direct regression path.
- Vulkan can expose explicit queues, command pools, fences and swapchain images through its adapter without imposing these on future backends.
- Future GL/Web adapters implement the portable command/presentation meaning and publish limitations via capabilities; they do not fake native features.
- Existing monolithic static/shared SDK products remain; no module-specific installed binaries or C ABI expansion is introduced.

## Test and migration implications

- Header self-containment tests compile common headers without native SDK headers.
- Synthetic capability profiles cover one immediate ordered context, one native queue and multiple queues; these are CPU tests, not real backend tests.
- Future conformance suites are backend-specific and assert unsupported operations fail explicitly.
- Vulkan adapter tests cover queue families, command lifetime, swapchain generation and presentation synchronization.
- Keep the M1 direct renderer until RHI runtime/resize/presentation/validation parity is proven.

## M2 constraints

Vulkan is the only implemented M2 backend and Vulkan 1.1 remains the baseline. GL/GLES/WebGL2/WebGPU are separate future backends with contract/capability preparation only. This ADR does not authorize implementation.
