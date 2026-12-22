# MEngine Requirements Breakdown and Traceability

**Status:** Phase 0 baseline. All features remain in scope unless explicitly reclassified through an approved change record.

## Classification

- E = Essential foundation/first usable vertical slice
- A = Advanced mature-engine feature
- O = Optional/specialized extension
- P = Platform-specific requirement
- F = Future extension whose architecture must be preserved

A classification is about sequencing, not whether a requested feature is forgotten.

## Feature matrix

| Area | Requirements retained | Priority | Primary modules | Acceptance evidence |
|---|---|---:|---|---|
| Engine lifecycle | Startup/shutdown, game loop, pause/resume, fixed/variable timestep, time scale, timers, CLI args | E | core, runtime | lifecycle tests; fixed-step determinism tests |
| Memory | arenas, linear/stack allocators, pools, object pools, tracking, alignment, resource lifetime | E/A | memory, resources | allocator property tests; leak/lifetime tests; benchmarks |
| Jobs/concurrency | threads, scheduler, task groups, work stealing, synchronization, queues | E/A | jobs, events | stress tests, TSAN, work-stealing benchmarks |
| Logging/errors | levels, sinks, structured fields, rotation, JSON, source location, codes, propagation, crash diagnostics | E | diagnostics, core | formatting/filter/file/concurrency/failure tests |
| Platform | windows, display, file system, clocks, input devices, lifecycle, capabilities | E/P | platform | per-OS runtime smoke tests |
| Math | vectors, matrices, quaternions, transforms, rays, planes, bounds, frustum, intersection, projection | E | math | numeric/property tests and convention docs |
| ECS | entities, components, systems, queries, safe handles, lifecycle, serialization, object facade | E/A | ecs, objects | correctness and scaling benchmarks |
| Scene | hierarchy, transforms, prefabs, instantiate, streaming, async load, schema migration | E/A | scene, serialization | round-trip, migration, reference validation tests |
| Rendering 2D | sprites, textures, spritesheets, atlases, tilemaps, cameras, parallax, lights/shadows, particles, text, render targets, clipping, post effects | E/A | renderer2d, assets, RHI | rendered sample scenes and image regression |
| Rendering 3D | meshes, buffers, materials, PBR, lighting, shadows, cameras, culling, LOD, terrain, water, foliage, sky, post effects | E/A/F | renderer3d, RHI | feature tests, reference scenes, GPU benchmarks |
| RHI | devices, queues, commands, buffers, images, samplers, pipelines, descriptors, render pass/graph, swapchain, sync, GPU allocation, queries | E | rendering/rhi | validation-layer/debug-output tests, resource lifetime tests |
| Backends | Linux/Windows Vulkan+GL4.6; Android Vulkan+GLES; WebGL2; optional WebGPU | E/P/F | platform, RHI backends | runtime capability tests and backend parity matrix |
| Shaders | GLSL, SPIR-V, GLSL ES, optional WGSL; compile, reflect, cache, variants, hot reload | E/A | shader tools, RHI | compile/validation/cache/hotreload tests |
| Physics 2D/3D | rigid bodies, shapes, contacts, constraints, joints, forces, ray/shape casts, filtering, triggers, CCD, sleep/wake | E/A | physics2d, physics3d | analytic test suite, regression simulations, perf tests |
| Advanced physics | soft bodies, cloth, fluids, buoyancy, ragdoll, vehicles, terrain, destruction | A/O/F | physics extensions | reference scenarios, numerical stability, budget benchmarks |
| Animation | clips, skeletons, rigging, skinning, blend trees, state machines, IK, morphs, root motion, retargeting, compression | A | animation | pose/IK tests, animation demo, GPU skinning tests |
| Assets | importer, database/registry, GUID, hashing, dependencies, metadata, cache, async load, streaming, compression, cooking, hot reload | E/A | assets, tools | incremental cook tests, corruption and dependency closure tests |
| Audio | playback, channels/buses, music/SFX, spatial audio, attenuation, Doppler, filters, reverb, streaming, HRTF optional | E/A/O | audio | callback stress/latency, device matrix, audio feature tests |
| Input | keyboard/mouse/gamepad/touch, actions, rebinding, contexts, players, buffers, recording/replay | E/A/P | input, platform | action mapping tests and device smoke tests |
| Game UI | retained widgets, layout, anchors, focus, keyboard/controller, accessibility, localization, animation, HUD/menus | A | ui | layout/focus/scale tests and sample game |
| Editor UI | docking, panels, inspectors, asset browser, console, themes, shortcuts, layouts | E/A | editor/ui | editor workflow E2E tests |
| Scripting | Lua runtime, lifecycle, callbacks, coroutines, serialization, hot reload, debugging, safe handles | A | scripting | script integration and lifetime tests |
| AI | FSM, BT, Utility AI, GOAP, perception, blackboards, squad/tactical, diagnostics | A | ai | deterministic scenario tests and debug views |
| Navigation | navmesh/grid/graph, A*, Dijkstra, JPS, HPA*, D* Lite, funnel, dynamic obstacles, ORCA/RVO, crowds | A | navigation | path correctness, dynamic updates, crowd benchmarks |
| Networking | TCP/UDP, client-server, sequencing, reliable messages, replication, snapshots, prediction, reconciliation, rollback, validation, auth hooks | A/F/P | networking | packet fuzzing, latency/loss simulation, security tests |
| Data/save | serialization, save/load, config, preferences, migrations, localization resources | E/A | serialization, resources | schema compatibility and corruption recovery tests |
| Editor tools | project manager, templates, viewport, hierarchy, inspector, undo/redo, play/pause/step, specialized editors, plugins | E/A | editor | create/edit/save/play/export workflow |
| CLI/export | create/build/test/benchmark/validate/cook/package/export/report | E/A | cli, tools, packaging | clean-target package validation |
| Plugins | native runtime and editor extension APIs, manifests, versions, controlled unload | A | plugins, editor | ABI/version and unload safety tests |
| Profiling/debug | CPU/GPU/memory/network profiler, draw stats, pass stats, physics/nav visualizers, remote diagnostics | A | diagnostics, profiling | trace correctness and overhead benchmarks |
| Procedural | geometry, terrain, textures, content generation, destruction | A/O | procedural, tools | deterministic seeds, quality/perf tests |
| CI/testing | unit, integration, graphics, physics, fuzz, ABI, binding, coverage, sanitizer, cross-platform | E/A | tests, ci | CI artifacts and reports |
| Libraries | static/shared on Linux/Windows/Android, Wasm static archive; public headers; exported CMake package | E/P | SDK packaging | external installed consumer builds |
| Executables | Editor, Player, Headless, CLI, asset/shader/project/packaging tools | E/A | applications, tools | executable smoke tests and package checks |
| Bindings | C++, C, Python, Rust, C#, Lua, Java, Kotlin, JS, TS | E/A/P | api, bindings | per-language separate examples and lifetime tests |
| Export targets | Linux, Windows MinGW/MSVC, Android APK/AAB, WebAssembly; editable project package | E/P | export, platform | device/browser smoke tests and export report |

## Quality modes and required policy

Quality, Balanced, Performance, and Automatic profiles are supported where meaningful. Every configurable strategy has:

- a defined parameter schema and validated range;
- documented defaults and fallback behaviour;
- expected effect on quality, latency, and memory;
- a benchmark workload;
- no unstable per-frame switching by default;
- logs/diagnostics for automatic decisions and unsupported capabilities.

Correctness-critical operations (serialization integrity, collision invariants, resource lifetime, packet validation) must not be silently weakened by a general quality slider.

## Binding coverage release gates

| Language | Initial coverage | Full intended coverage | Test requirement |
|---|---|---|---|
| C++ | Core, window, input, render, assets, scene, physics | Full stable high-level API | Installed external consumer and API tests |
| C | Window/resource/render/input subset | C-ABI-supported subsystem subset with stable handles | ABI, ownership, version and symbol tests |
| Python | lifecycle/window/input/render/assets/scene basics | broader gameplay and tooling APIs | package import, callbacks, GC/resource destruction |
| Rust | safe window/resource/render/scene wrappers | broader engine wrappers | compile tests, Drop, panic/unsafe boundary tests |
| C# | lifecycle/window/input/resource handles | gameplay API | P/Invoke, SafeHandle, runtime lifetime tests |
| Lua | game object, event, input, physics, assets | gameplay API and debug reload | script lifecycle, quotas, reload and stale-handle tests |
| Java/Kotlin | Android lifecycle, input, surface bridge | Android native runtime API | emulator/device lifecycle and JNI lifetime |
| JS/TS | browser init/input/render/asset loading | broad web runtime API | browser automation, Promise/resource lifetime |

## Definition of feature completion

Each feature record must contain: owner module, implementation paths, public/internal API, requirements, supported platforms/backends, failure modes, unit/integration tests, benchmark evidence where performance-sensitive, documentation, known limitations, and status (`Not started`, `Planned`, `In development`, `Implemented`, `Tested`, `Benchmarked`, `Documented`). A feature can be `Implemented` but must not be labelled complete until tested and documented.


## Phase 0.1 retention note

All features above remain in scope. Phase 0.1 changes implementation boundaries and order, not requirements. Specific clarifications:

- Graphics APIs are five separate backends (Vulkan, desktop OpenGL, GLES, WebGL2 and optional WebGPU), not one generic GL backend.
- Physics custom MEngine APIs are mandatory; 2D rigid bodies precede 3D rigid bodies; advanced simulations are staged and retained.
- Algorithms are compared only where they solve equivalent problems. Workload classification is separate from Quality/Balanced/Performance/Automatic budgets.
- First SDK products are monolithic static/shared; internal module components remain modular. Per-module distributable binaries are deferred pending ADR.
- All external language bindings use versioned C ABI except embedded Lua's internal C++ bridge.
- Static/shared consumer tests and M1 Vulkan triangle proof are required.
- Every project/export has engine, runtime, scene, asset, shader, C ABI and plugin version metadata.
