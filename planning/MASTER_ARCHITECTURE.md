# MEngine — Master Architecture (Phase 0.1)

**Revision:** 0.1.1 — required architecture revisions incorporated  
**Date:** 2026-12-21  
**Status:** Proposed for review; implementation remains prohibited pending approval  
**Language baseline:** C++20; C++23 only behind compiler/platform checks  
**Primary development host:** Linux x86-64 (Arch Linux)

## 1. Executive architecture

MEngine is one modular runtime exposed through a C++ SDK, a stable C ABI, editor tooling, standalone player/headless applications, and language bindings. The editor is a client of the runtime, not the owner of runtime systems. Exported games do not contain the editor.

The first distributable SDK is deliberately a **monolithic static library and a monolithic shared library**, both generated from the same modular internal CMake component graph. Internal module boundaries remain explicit. Separate public binary packages for Core, Rendering, Physics, etc. are deferred until actual deployment, ABI, dependency, and size requirements justify the added compatibility burden.

All originally requested systems remain in the requirements traceability matrix. Milestones stage implementation; they do not delete features. Advanced physics, advanced rendering, multiplayer, language binding coverage, and editor specialist tools remain in scope and receive explicit later milestones.

## 2. Feasibility and non-negotiable boundaries

The complete vision is feasible as a long-term engineering programme, not as one release. The main cost centres are graphics backend correctness, physics correctness, editor workflows, asset/version migration, ABI compatibility, and cross-platform runtime verification.

Non-negotiable rules:

- No implementation begins until Phase 0.1 is approved.
- A feature is not complete because its type, interface, or CMake target exists.
- Every feature retains a traceable requirement ID, owning module, dependency list, supported platform/backend set, tests, documentation, and known limitations.
- Platform compilation, successful linking, packaging, installation, and actual runtime operation are separate evidence states.
- RHI common interfaces cover only genuinely common semantics. API-specific capabilities remain expressible through typed extension interfaces and capability queries.
- Custom MEngine physics APIs and public data contracts are authoritative. Optional Box2D/Jolt adapters and differential tests do not replace those APIs.
- Workload classification and quality/performance policy are separate dimensions.
- Static/shared engine SDK products begin as one MEngine library per linkage mode; internal modularity is maintained in CMake and source boundaries.
- The C ABI is the cross-language binary compatibility boundary. A stable cross-compiler C++ ABI is not promised.
- Third-party source is pinned to immutable revisions and license metadata before it enters a build.
- Secrets, signing keys, tokens, and private credentials are never embedded in source or logs.

## 3. Requirements classifications

`E` = foundation/first usable vertical slice; `A` = advanced but retained; `O` = optional/specialised; `P` = platform-specific; `F` = future/research extension. Classification controls order and acceptance evidence, never silently removes scope. The full requirements inventory is in `REQUIREMENTS_TRACEABILITY.md` and the preserved `requirements/REQUIREMENTS.md`.

## 4. Product and runtime architecture

### 4.1 Products

| Product | Responsibilities | Must not depend on |
|---|---|---|
| `MEngineEditor` | Project management, scene editing, inspectors, tools, play/debug/export UI | Being present in exported games |
| `MEnginePlayer` | Cooked project runtime and platform startup | Editor code or editor assets |
| `MEngineHeadless` | Server, simulation, tests without surface/GPU/audio unless explicitly enabled | Window system, graphics backend, editor |
| `MEngineCLI` | Project creation, validation, build/export orchestration, diagnostics | GUI |
| Host tools | Asset/shader compilation, packaging, project generation | Target-architecture execution |
| External SDK consumer | Use installed static/shared SDK from an independent source tree | MEngine source tree |

### 4.2 Architecture diagram

```mermaid
flowchart TB
  subgraph Clients[Products and clients]
    ED[MEngine Editor]
    GAME[C++ Games]
    CAPI[C ABI clients]
    BIND[Python / Rust / C# / Lua / Java-Kotlin / JS-TS]
    PLAYER[MEngine Player]
    HEAD[MEngine Headless]
    CLI[MEngine CLI and host tools]
  end
  subgraph Public[Public interface]
    CPP[C++ API facade]
    ABI[Versioned C ABI]
    HOST[EngineHost and profiles]
  end
  subgraph Runtime[Shared engine runtime]
    ECS[ECS and GameObject facade]
    SCENE[Scenes and serialization]
    ASSET[Asset/resource runtime]
    RENDER[Renderer and RenderGraph]
    PHYS[Physics 2D and 3D]
    ANIM[Animation]
    AUDIO[Audio]
    INPUT[Input]
    UI[Game UI]
    SCRIPT[Scripting]
    AI[AI and navigation]
    NET[Networking]
  end
  subgraph Foundation[Foundation]
    CORE[Core, errors, lifecycle, config]
    MEM[Memory and resource lifetime]
    JOB[Jobs and synchronization]
    EVENT[Events and queues]
    MATH[Math and geometry]
    DIAG[Logging, diagnostics, profiling]
    SER[Serialization and reflection metadata]
  end
  subgraph Adapters[Explicit backend adapters]
    SDL[SDL3/platform adapters]
    VK[Vulkan backend]
    GL[Desktop OpenGL backend]
    GLES[OpenGL ES backend]
    WEBGL[WebGL 2 backend]
    WGPU[Optional WebGPU backend]
    AUD[Audio backend]
  end
  ED --> CPP
  GAME --> CPP
  CAPI --> ABI
  BIND --> ABI
  PLAYER --> HOST
  HEAD --> HOST
  CLI --> CORE
  CPP --> HOST
  ABI --> HOST
  HOST --> Runtime
  Runtime --> Foundation
  INPUT --> SDL
  RENDER --> VK
  RENDER --> GL
  RENDER --> GLES
  RENDER --> WEBGL
  RENDER -. optional .-> WGPU
  AUDIO --> AUD
```

### 4.3 Lifecycle

`EngineHost` owns deterministic startup and shutdown. Initialization order: command-line/config; emergency logging; platform/CPU/memory discovery; allocators/jobs/events; SDL platform/window/input if requested; selected RHI/device/swapchain if requested; resource/asset registry; world/scenes; optional audio/network/script subsystems; game loop. Shutdown stops submissions, joins worker jobs, drains asynchronous resources, stops audio/network, waits only for required GPU completion, destroys backend resources, tears down platform surfaces, and flushes diagnostics.

Profiles include `Editor`, `Player`, `Headless`, `LibraryMinimal`, and `Test`. Headless must never initialize an implicit graphics or window backend.

### 4.4 Threading and ownership

- Main/game thread: platform event pump, app lifecycle, default game callbacks, committed world mutations.
- Worker pool: asset decode, scene parsing, independent jobs, AI/path queries, animation tasks and selected physics islands.
- Render ownership: one render-thread owner initially; parallel recording is later and only after validation/benchmarking.
- Audio callback/thread: real-time safe, preallocated bounded command exchange; no blocking I/O, general allocation, or complex logging.
- Network I/O: bounded receive/send queues; packet parsing is isolated from authoritative world mutation.
- Editor UI: editor thread by default, sends transactional commands to the engine world.

Objects crossing threads use explicit ownership or handles. ECS structural mutation is staged at defined synchronization points. Resource handles are generational; GPU destruction is deferred until fences/timeline completion. No lock-free structure is introduced without measured benefit.

## 5. Rendering architecture

### 5.1 Backend separation

MEngine has distinct backend implementations and build targets:

- `rhi_vulkan` — explicit Vulkan API backend.
- `rhi_opengl` — desktop OpenGL 4.6 backend.
- `rhi_gles` — OpenGL ES 3.x backend.
- `rhi_webgl2` — WebGL 2 browser backend through Emscripten/browser context facilities.
- `rhi_webgpu` — optional independent WebGPU backend.

They implement the common RHI core only where semantics genuinely match. They are not one `OpenGLFamilyBackend` with a single assumed capability set. Each has an independent device/context lifecycle, capability table, shader target, synchronization mapping and conformance tests.

### 5.2 RHI extensibility

The RHI core defines resources and operations that can be meaningfully represented across supported backends: device, surface, buffer, texture, sampler, shader/pipeline, command recording, render target, query, fence-like completion and presentation. It does not pretend all APIs have identical queues, descriptor models, barriers, compute support, indirect draw features or memory models.

Use:

1. Core typed interfaces for common semantics.
2. `BackendCapabilities` with explicit feature bits, limits and semantic constraints.
3. Optional typed extension interfaces, e.g. `IComputeCommands`, `IAsyncTransferQueue`, `IIndirectDraw`, `IExternalMemory`, `IRayTracing`.
4. Backend-specific extension structures and native interop scopes with documented validity/lifetime.
5. Renderer feature requirements (`required`, `preferred`, `optional`) and diagnostic fallback reports.

Never silently emulate an API feature with different semantics and report it as full parity.

### 5.3 Vulkan version policy

The production Vulkan feature baseline is API 1.1 on desktop and the supported Android Vulkan profile described in `GRAPHICS_BACKENDS.md`. Feature-specific use of Vulkan 1.2, 1.3 and 1.4 is optional and requires runtime device/version/extension/feature checks. Device API version is not inferred from OS version alone.

### 5.4 Runtime capability detection

At startup enumerate instance extensions/layers, physical devices, API version, queue families, formats, image limits, sample counts, memory heaps, descriptor/storage limits, presentation support and feature structures. Select a device using an explainable score plus explicit user preference. Build a serializable capability profile. Backend capability is the intersection of API support, driver support, physical-device support, platform restrictions, compiled engine support, and selected renderer path. Report missing required features before creating dependent resources.

Capability changes are handled at device/backend initialization or project load, not unstable frame-by-frame backend switching.

### 5.5 Shader architecture

The shader system uses MEngine shader packages with entry points, material/resource declarations, defines, include dependency hashes, expected interface metadata and per-backend artifacts.

- Vulkan: GLSL/HLSL-authored variants compiled to SPIR-V using pinned glslang/shaderc; validate with SPIRV-Tools; reflect and build explicit pipeline layouts.
- Desktop OpenGL: SPIR-V cross-compiled to supported desktop GLSL where driver support requires source; runtime GL compile/link and debug logs remain authoritative. Direct GLSL variants may exist for unsupported translation cases.
- GLES: dedicated GLSL ES 3.00/3.10/3.20 variants or SPIR-V-to-GLSL ES cross-compilation where legal and validated against the chosen ES version.
- WebGL 2: GLSL ES 3.00 target; no compute shaders or desktop-only stages/features.
- WebGPU: WGSL is a native target, separately authored or generated only through a validated supported compiler path. Do not assume SPIRV-Cross emits WGSL; it is used for SPIR-V-to-GLSL/HLSL/MSL paths. WebGPU shaders require WGSL validation and WebGPU pipeline tests.

Cross-compilation is not a guarantee of semantic equivalence. Shader test scenes and binding-layout checks are required per target. Cache keys include source/include hashes, compiler revision, target profile, defines, reflection schema and engine shader ABI.

## 6. Physics architecture

The public API and scene-facing components are MEngine-owned. `Physics2D` and `Physics3D` are separate modules sharing only proven common utilities (math, handles, events, profiling, serialization conventions). Implement 2D rigid-body simulation first, then 3D rigid-body simulation. The initial usable game engine does not wait for cloth, fluids or vehicles.

Advanced extensions remain on the roadmap: joints/constraints, character controllers, CCD improvements, ragdolls, cloth, soft bodies, fluids, buoyancy, vehicles, terrain collision, destruction and GPU-assisted simulation. See `PHYSICS_ARCHITECTURE.md` for sequencing and algorithm choices.

Optional Box2D/Jolt comparison adapters can run the same conformance scenarios. An adapter is not the authoritative engine API and is not required in shipping builds. Differential results inform MEngine tests; they do not automatically establish correctness.

## 7. Algorithms and quality policy

Algorithm family selection is workload-driven; quality/performance mode is a separate control. For example, the broadphase may choose a dynamic tree for varied moving bodies or a spatial hash for uniform particles, while `Quality`/`Performance` changes update/refinement budgets within that family. Only alternatives solving the same problem with compatible semantics are compared in one benchmark. No artificial three-choice table is required when only one appropriate algorithm exists.

Modes: `Quality`, `Balanced`, `Performance`, `Automatic`. `Automatic` selects at stable boundaries using measured workload descriptors and hardware capabilities. It must not oscillate per frame. Configuration exposes subsystem-specific budgets, tolerances, iteration counts, precision, sample counts and memory budgets. Exact correctness invariants cannot be weakened.

## 8. ECS, scenes and objects

Start with a custom sparse-set ECS, generational entity IDs, query caches and staged structural changes. Provide a `GameObject` convenience façade over an entity handle. Scene hierarchy is a separate relation/component with explicit cycle prevention, transform dirty propagation and stable GUIDs. Persistent files never store runtime entity indices or raw pointers. Scene loading is staged, validated and committed atomically. Prefabs, variants, streaming and async loading remain planned features.

## 9. Assets, serialization and versioning

Asset source files are imported by host tools, validated, content-hashed, cooked for a target profile and collected into a manifest/bundle. Runtime consumes cooked assets with stable GUIDs, dependency hashes and versioned metadata. Project, scene, asset-cook, shader package, plugin and runtime versions are distinct manifest fields. Migration tooling is idempotent, transactional and retains a backup/rollback path. No absolute machine paths are written into distributable packages.

## 10. Editor and plugins

The editor is a separate executable built on the same engine SDK. It initially uses Dear ImGui docking for editor tools and maintains its own panel/command interfaces. Game UI is a separate retained-mode runtime system. Scene edits go through transactions/commands so undo/redo and play-mode isolation are reliable. Plugins use a versioned C ABI/plugin descriptor, required engine/plugin API versions, dependency manifest, capabilities and unload-quiescence protocol. C++ binary plugins are not assumed portable across compiler ABIs.

## 11. SDK and ABI

The first SDK product is `mengine_static` and `mengine_shared`, each representing the full supported runtime API. Internal modules remain separable CMake components but are not initially installed as independently versioned public binaries. This reduces duplicate dependency graphs, runtime loader complexity and ABI coupling while preserving source/module modularity. Later module-specific binaries require a documented ADR supported by real consumer requirements.

C++ API: source-level usability is guaranteed within the declared toolchain/build compatibility matrix; binary compatibility is only promised for the documented compiler, standard library, runtime, ABI flags and MEngine release family. No cross-GCC/Clang/MSVC C++ ABI guarantee. Prefer pimpl/opaque ownership at long-lived binary boundaries.

C ABI: stable, versioned external interoperability boundary; opaque handles, fixed-width POD, UTF-8, explicit ownership, explicit result codes, versioned struct size, callbacks/userdata and documented thread affinity. No C++ exceptions, STL types, compiler-specific layouts or raw internal pointers cross the boundary.

## 12. Language bindings

All external language bindings consume the C ABI. The embedded Lua runtime is the exception: engine-hosted Lua scripts use an internal C++ bridge (`sol2` or a similarly pinned adapter) for lifecycle/performance, while still exposing engine-owned handles and validation. A standalone Lua host module may use the C ABI. Python uses CFFI/ctypes or a C-ABI extension; Rust uses generated raw declarations plus safe wrappers; C# uses P/Invoke/SafeHandle; Java/Kotlin use JNI shims over C ABI; JS/TS uses Emscripten-exported C functions and generated TypeScript declarations. Binding parity is incremental and evidence-based.

## 13. Build architecture

CMake/Ninja controls host tools and target builds independently. Build `mengine_static` and `mengine_shared` from internal module targets. Install headers, libraries, CMake package, runtime dependencies, API version and license notices. Build GCC and Clang independently. Windows uses separate MinGW-w64 and MSVC ABI builds; Android uses NDK/Gradle; Web uses Emscripten. Detailed matrix and reproducibility rules are in `BUILD_MATRIX.md` and `DEPENDENCY_MANIFEST.md`.

## 14. Testing, diagnostics and performance

Retain unit, property, integration, regression, fuzz, graphics, physics, ABI, binding, export and platform tests. Coverage thresholds are per subsystem and are supplemented by invariants and test quality; graphics/GPU conformance is not meaningfully captured by line coverage alone. Build, link, package and runtime are separate CI states. Structured diagnostics identify operation, subsystem, resource, error code and recovery path. See `TEST_MATRIX.md` and `RISK_REGISTER.md`.

## 15. Export, deployment and plugins

Every game export includes an engine/runtime compatibility manifest, project/scene/asset schema versions, plugin API requirements, target capabilities, cooked asset hashes, shader profiles, third-party license notices and runtime dependency closure. Android has explicit APK/AAB signing tracks. Browser packages document HTTPS/MIME/CORS, WebGL/WebGPU availability, user-gesture audio and optional COOP/COEP isolation when pthreads/SharedArrayBuffer are enabled. Export outputs are reproducible where toolchains permit; signatures/secrets are isolated from deterministic unsigned payload generation.

## 16. Milestones

- M0: Phase 0/0.1 planning approval.
- M1: Linux SDL3 + Vulkan triangle vertical slice, diagnostics/input, GPU lifetime tests, static/shared SDK and external consumer.
- M2: Rendering foundation and RHI baseline, 2D renderer; backend-specific conformance skeletons.
- M3: Public SDK/C ABI, package/ABI verification hardened.
- M4: 2D gameplay vertical slice including custom 2D rigid-body physics.
- M5: Editor foundation.
- M6: 3D renderer and custom 3D rigid-body physics; advanced physics begins independently.
- M7: Asset cooking, player/headless/CLI and validated Linux export.
- M8: Desktop OpenGL 4.6 backend.
- M9: Android GLES and WebGL2 backends; Windows/Android/Web runtime pathways.
- M10: Language bindings delivered incrementally, each with independent examples/tests.
- M11: Advanced physics, renderer, AI/navigation/networking/editor/plugin systems and optional WebGPU.

See `IMPLEMENTATION_ROADMAP.md` for dependencies, tasks, proof commands and gate details. All advanced systems remain tracked.

## 17. Approval boundary

This revision remains planning only. No engine source, implementation stubs or build system changes have been started. Approval is required before M1 implementation. Unresolved decisions are explicitly listed in `IMPLEMENTATION_ROADMAP.md` and ADRs.
