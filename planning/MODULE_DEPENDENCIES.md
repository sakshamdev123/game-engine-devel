# MEngine Module Dependencies and Repository Architecture (Phase 0.1)

## 1. Dependency principles

- Dependencies point from higher-level consumers to lower-level contracts; foundational modules never depend on editor/gameplay modules.
- Public APIs depend on runtime contracts, not implementation headers.
- Backend implementations depend on RHI contracts and their native API; the renderer must not include Vulkan/OpenGL headers.
- Editor code depends on public engine/editor extension interfaces; runtime never depends on editor code.
- Host tools are host-native and do not link target-platform executables.
- `Physics2D` and `Physics3D` are separate; shared utilities are extracted only when semantics are actually shared.
- Bindings consume the C ABI except embedded Lua's internal C++ bridge.

## 2. Module ownership matrix

| Module | Owns | May depend on | Must not depend on |
|---|---|---|---|
| core | lifecycle, config, IDs, Result/Error, version info | memory contracts, diagnostics interfaces | renderer/editor/gameplay |
| diagnostics | logging, sinks, crash/trace interfaces | core primitives, platform sink adapters | renderer internals |
| memory | allocators, tracking, pools, resource lifetime | core | scene/editor |
| jobs | workers, task graph, synchronization | core, memory | renderer/gameplay |
| events | queues, event channels | core | backend types |
| math | vectors/matrices/quats/geometry | standard library | platform/backend |
| platform | window/surface, input devices, clocks, OS, lifecycle | core, math | renderer algorithms/game rules |
| filesystem | path, VFS, atomic file ops | core/platform | editor |
| ecs | entity IDs, sparse sets, queries | core, memory, math | rendering backend |
| objects | GameObject facade | ecs, scene handles | backend internals |
| scene | hierarchy, transforms, prefabs, world lifecycle | ecs, math, serialization | backend internals |
| serialization | schema, versioning, migration | core | concrete renderer/physics implementations |
| resources | generic handles, reference/lifetime manager | core, jobs, memory | asset importer UI |
| assets | registry, importer metadata, cooked loading | resources, filesystem, jobs, serialization | target GPU API specifics |
| rendering/rhi | resource/command/capability contracts | core, math, platform surface abstraction | concrete game/editor panel code |
| rendering/backend_vk | Vulkan translation | RHI, platform surface, Volk | GL backend |
| rendering/backend_gl | desktop GL translation | RHI, platform, GL loader | Vulkan backend |
| rendering/backend_gles | GLES translation | RHI, platform, GL loader | desktop GL implementation assumptions |
| rendering/backend_webgl2 | browser WebGL2 translation | RHI, Emscripten/browser adapter | native Vulkan/desktop GL |
| rendering/backend_webgpu | optional WebGPU translation | RHI capability extensions, browser adapter | assumption that Vulkan descriptors map identically |
| rendering/rendergraph | pass/resource graph | RHI, core | backend native handles except extension scopes |
| rendering/renderer2d | sprites/tilemaps/2D lights | RHI, rendergraph, assets, math | platform APIs |
| rendering/renderer3d | meshes/materials/lighting/visibility | RHI, rendergraph, assets, math | platform APIs |
| physics2d | 2D bodies, collision and solver | math, jobs, events, ECS integration adapter | physics3d implementation |
| physics3d | 3D bodies, collision and solver | math, jobs, events, ECS integration adapter | physics2d implementation |
| physics_extensions | cloth/softbody/fluid/vehicle/ragdoll | appropriate physics core, math/jobs | first-slice dependencies |
| animation | clips, skeletons, blend, IK | math, ecs, assets, jobs | renderer backend internals |
| audio | mixer, sources, DSP, spatialization | core, jobs, platform audio adapter | renderer backend |
| input | actions, contexts, players, recording | platform input, events | editor UI |
| ui_runtime | retained game UI | input, rendering abstraction, assets, text | ImGui/editor internals |
| scripting | Lua runtime and script bridge | C++ API contracts, ECS handles, events | raw unowned internal pointers |
| navigation | grids/navmesh/graphs/path algorithms | math, jobs, scene query interface | editor widgets |
| ai | FSM/BT/utility/GOAP/perception | navigation, scene query, jobs, ECS handles | renderer backend |
| networking | transport, packet codec, replication interfaces | core, serialization, jobs | unvalidated game state mutation |
| plugins | plugin manifest/API/version/lifetime | versioned C ABI, core | cross-compiler C++ ABI assumption |
| profiling | sampling/traces/counters | core, diagnostics, backend extension query | gameplay policy |
| editor | panels, commands, project manager, inspectors | public APIs, editor extension API, ImGui | runtime dependency on editor |
| tools | asset/shader/project/package host tools | source parsers/import libraries, schemas | target binary execution |
| bindings | language wrappers | C ABI (Lua embedded adapter exception) | private runtime headers |

## 3. Dependency DAG

```mermaid
flowchart TD
  CORE[Core / Result / Version]
  DIAG[Diagnostics]
  MEM[Memory]
  JOB[Jobs]
  EVENT[Events]
  MATH[Math]
  PLATFORM[Platform / SDL3]
  FS[Filesystem]
  SERIAL[Serialization]
  ECS[ECS]
  RES[Resources]
  SCENE[Scene / Objects]
  ASSET[Assets]
  RHI[RHI contracts]
  VK[Vulkan backend]
  GL[Desktop GL backend]
  GLES[GLES backend]
  WEBGL[WebGL2 backend]
  WGPU[Optional WebGPU backend]
  GRAPH[RenderGraph]
  RENDER[2D/3D renderers]
  PHYS2[Physics2D]
  PHYS3[Physics3D]
  ADV[Advanced physics]
  GAME[Animation / Audio / Input / UI / AI / Net / Script]
  API[Public C++ and C APIs]
  EDITOR[Editor]
  TOOLS[Host tools]
  CORE --> DIAG
  CORE --> MEM
  CORE --> JOB
  CORE --> EVENT
  CORE --> MATH
  CORE --> PLATFORM
  CORE --> FS
  CORE --> SERIAL
  MEM --> ECS
  MATH --> ECS
  ECS --> SCENE
  SERIAL --> SCENE
  FS --> ASSET
  RES --> ASSET
  JOB --> ASSET
  PLATFORM --> RHI
  RHI --> VK
  RHI --> GL
  RHI --> GLES
  RHI --> WEBGL
  RHI -. optional .-> WGPU
  RHI --> GRAPH
  GRAPH --> RENDER
  ASSET --> RENDER
  ECS --> PHYS2
  ECS --> PHYS3
  PHYS2 --> ADV
  PHYS3 --> ADV
  SCENE --> API
  RENDER --> API
  GAME --> API
  API --> EDITOR
  ASSET --> TOOLS
  SERIAL --> TOOLS
```

## 4. Repository tree

```text
MEngine/
├── CMakeLists.txt
├── CMakePresets.json
├── cmake/{toolchains,dependencies,modules,packaging}/
├── include/mengine/{mengine.hpp,c/,core,math,rendering,physics,scene}/
├── engine/
│   ├── core/ diagnostics/ memory/ jobs/ events/ math/
│   ├── platform/{common,sdl3,android,web}/
│   ├── filesystem/ serialization/ resources/ ecs/ objects/ scene/
│   ├── rendering/{rhi,backend_vulkan,backend_opengl,backend_gles,backend_webgl2,backend_webgpu,rendergraph,renderer2d,renderer3d,shaders}/
│   ├── physics/{physics2d,physics3d,extensions,adapters}/
│   ├── animation/ audio/ input/ assets/ ui_runtime/
│   ├── scripting/ ai/ navigation/ networking/ plugins/ profiling/
├── editor/{application,project_manager,scene,inspector,hierarchy,assets,debugging,plugins}/
├── runtime/{player,headless}/
├── applications/{editor,player,headless,cli}/
├── tools/{assetc,shaderc,projectgen,pack,bench,codegen}/
├── library/{cpp,c,bindings/{python,rust,csharp,lua,java,js}}/
├── examples/{2d,3d,systems,languages}/
├── templates/{project,android,web}/
├── tests/{unit,property,integration,graphics,physics,abi,bindings,export,fuzz,e2e}/
├── benchmarks/ docs/ scripts/ third_party/ dependencies/
└── packaging/{linux,windows,android,web}/
```

## 5. Internal CMake component graph

Initial external deliverables are monolithic. Internally use component object/static targets such as `mengine_core_obj`, `mengine_platform_obj`, `mengine_rhi_obj`, `mengine_physics2d_obj`, etc. Build-system target graph expresses dependencies and compile definitions. The final public targets are `mengine_static` and `mengine_shared`. Avoid exporting private component targets from the installed package. Module-specific public libraries can be reconsidered only after an ADR based on actual SDK consumer needs.

## 6. Rules for future module extraction

A module can become an independently distributable library only if all are true: stable public boundary; no cycles; dependency closure documented; ABI/version policy defined; static/shared behavior tested; at least one real independent consumer; measurable package/build/runtime benefit; licensing and transitive dependencies reviewed. Splitting modules for directory symmetry alone is not justification.
