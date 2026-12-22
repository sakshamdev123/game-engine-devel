# MEngine Phase 0.1 — Review Summary

**Status:** Ready for architectural review; implementation remains paused.

## Architectural changes

1. Graphics is divided into five independent implementations: Vulkan, desktop OpenGL 4.6, OpenGL ES 3.x, WebGL 2 and optional WebGPU. The RHI uses common contracts only for common semantics and exposes optional capability interfaces, native interop and backend parity/limitations.
2. Vulkan production minimums are explicit: 1.1 on Linux/Windows; Android's primary profile is API 29+ / Vulkan 1.1, with optional legacy 1.0.3 and newer 1.3/1.4 tiers subject to device/driver checks. Web has no Vulkan requirement.
3. Physics uses custom MEngine APIs and separate 2D/3D modules. 2D rigid-body physics is M4, 3D rigid-body physics is M6, and constraints/cloth/soft bodies/fluids/vehicles/ragdolls remain later tracked extensions. Box2D/Jolt are optional reference adapters only.
4. Algorithm choice is split into workload classification, equivalent-problem algorithm-family selection and quality/performance budgets. Quality, Balanced, Performance and Automatic remain available; no artificial comparison is required where alternatives are not equivalent.
5. Initial public SDK deliverables are monolithic `mengine_static` and `mengine_shared`; CMake/source modules remain internally modular. Per-module independently distributed binaries require a later ADR.
6. C++ ABI compatibility is constrained to a documented toolchain tuple. A versioned C ABI is the stable external boundary with explicit ownership, lifetime, errors, callbacks and threading contracts.
7. All external bindings consume the C ABI except embedded Lua's internal C++ bridge. Each binding requires a separate runnable sample and tests before receiving a supported status.
8. Immutable dependency revisions, hashes, license notices, security review and toolchain provenance are required. Candidate inventory exists, but lock state is intentionally `NOT_FROZEN` until dependencies are actually qualified.
9. Testing uses per-subsystem coverage targets and separates configured, compiled, linked, installed, packaged, runtime-tested and hardware-tested evidence.
10. Export manifests carry runtime/API/plugin/project/scene/asset/shader versions, migrations, hashes, dependency closure and license notices. Android signing and browser COOP/COEP threading requirements are explicit.
11. M1 is a real SDL3/Vulkan triangle application with input, diagnostics, resource cleanup, tests, GCC/Clang static/shared SDK builds and compiler-matched external installed-SDK consumers.

## Unresolved decisions to close before the relevant milestone

- Final immutable dependency commits and archive hashes, plus GCC/Clang qualification (M1 preflight). No dependency is currently marked tested.
- Exact M1 Vulkan 1.1 presentation/render-pass implementation details and the optional dynamic-rendering feature tier.
- Canonical shader authoring policy: GLSL-first with target variants versus a higher-level shader language; WebGPU WGSL remains a validated independent target.
- Backend-specific feature tiers and any renderer fallbacks that need project-visible guarantees.
- Physics broadphase and solver defaults; these are intentionally benchmark-gated, not fixed by assertion.
- Precise minimum Android device/ABI matrix and whether the legacy Vulkan 1.0.3 profile is worth maintaining.
- WebGPU toolchain/backend choice and supported browser matrix; optional until validated.
- Exact C ABI function coverage and C++ toolchain ABI support window for each release.

## Revised milestones

| Milestone | Main result | Gate |
|---|---|---|
| M0/M0.1 | Approved architecture and traceability | Explicit approval |
| M1 | SDL3 + Vulkan triangle; logs/input/lifecycle/cleanup; static/shared SDK and external consumers | Real Vulkan run + GCC/Clang tests + four compiler-matched consumer/linkage checks |
| M2 | RHI/render graph and initial 2D/3D rendering | Vulkan scenes, shader/resource tests and benchmarks |
| M3 | Hardened C++/C APIs and ABI package | C ABI compatibility and relocatable external consumers |
| M4 | 2D gameplay systems and custom Physics2D | Playable 2D game and physics suite |
| M5 | Standalone editor foundation | Create/edit/save/play E2E |
| M6 | 3D renderer and custom Physics3D | 3D physics and PBR/animation demo |
| M7 | Player/headless/CLI/Linux export | Clean-target standalone launch and export report |
| M8 | Desktop OpenGL 4.6 | Backend conformance and parity report |
| M9 | Android GLES, WebGL2, Windows/Android/Web runtimes | Device/runner/browser runtime evidence and package verification |
| M10 | Language bindings | Independent examples and automated lifecycle tests per language |
| M11 | Advanced physics/rendering/networking/editor/AI/plugins and optional WebGPU | Feature-specific correctness, performance and platform evidence |

## M1 acceptance criteria

- SDL3 creates a native Linux window and dispatches keyboard, mouse and window events.
- EngineHost initializes and shuts down with actionable structured diagnostics.
- Vulkan instance/device/surface/swapchain initialize on a supported physical device; capability report is saved.
- A triangle renders and resize/recreation succeeds.
- GPU resources are retired/destroyed without relevant Vulkan validation errors during the acceptance run.
- Unit and integration suites pass under GCC and Clang.
- GCC builds and installs static and shared SDK variants; GCC external consumers independently link and run against each matching install.
- Clang builds and installs static and shared SDK variants; Clang external consumers independently link and run against each matching install.
- Acceptance artifacts include build/test logs, dependency lock digest, validation report, screenshot, install manifests, symbol report and consumer logs.

All proof commands are in `BUILD_MATRIX.md`. They are planned commands and have not been executed.

## Implementation boundary

No engine source or implementation stubs have been added. The archive contains planning documents, ADRs, traceability, and a pre-qualification dependency manifest only. Implementation begins only after Phase 0.1 approval.
