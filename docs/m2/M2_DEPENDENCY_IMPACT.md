# M2 Dependency Impact Assessment

**Decision proposed:** no new mandatory third-party dependency for the first M2 RHI/render-graph/2D/3D baseline.
**Dependency lock:** `dependencies/lock.json` remains `NOT_FROZEN`.
**Policy authority:** Phase 0.1 ADR-017 and `architecture/DEPENDENCY_SELECTION.md`.

## 1. Reuse of existing dependencies and system tools

| Dependency/tool | M2 role | Build/runtime classification | M2 treatment and qualification |
|---|---|---|---|
| SDL3 | Platform window/input and opaque surface provider | Target runtime + development package | Reuse accepted M1 dependency; headers/types stay inside platform adapter. |
| Vulkan-Headers | Vulkan declarations for backend translation | Build-time | Reuse M1 system package; header version does not raise Vulkan 1.1 runtime baseline. |
| Vulkan-Loader | Dispatch/link to runtime ICD | Link/build + target runtime | Reuse M1 dependency; ICD remains OS/vendor driver-owned. |
| Vendor Vulkan ICD | Physical GPU implementation | Target runtime | System/driver provided; no vendor ICD is bundled or hardcoded. |
| `glslangValidator` or `glslc` | Compile Vulkan GLSL/HLSL inputs to SPIR-V 1.3 / Vulkan 1.1 target | Host build tool | Reuse one existing installed/qualified compiler. Compiler identity, exact version, flags and package provenance are recorded. A compiler binary is not an MEngine runtime dependency. |
| `spirv-val` / SPIRV-Tools | Validate generated SPIR-V against Vulkan 1.1 environment | Host test/qualification tool | Required in the Vulkan shader qualification job. Optional local absence is reported as a blocked qualification, not a pass. |
| Khronos validation layer | Runtime API/resource/synchronization diagnostics | Test/runtime diagnostic package | Optional to end users; enabled for graphics acceptance jobs where available. |
| Vulkan-Tools (`vulkaninfo`) | Host diagnostics for loader/device enumeration | Host diagnostic only | Not linked, bundled or required at runtime by MEngine. |
| CMake/Ninja/CTest/C++20 library | Configure/build/test and CPU graph containers | Host build/test | Existing toolchain; no new runtime dependency. |
| RenderDoc or equivalent capture tool | Capture an actual Vulkan frame for M2 evidence | Optional host diagnostic/capture tool | No mandatory dependency. Use an available appropriate tool and record exact version/capture digest. If none is available, capture requirement remains pending. |
| Python (optional script use) | Optional host-side evidence/manifest processing | Host tool only | Do not make Python a required target runtime dependency; prefer CMake/C++ tool paths if portability is needed. |

## 2. No-new-dependency design choices

- Render-graph storage, dependency DAGs, deterministic topological sort and validation use engine-owned C++20 code; a third-party graph package is not justified.
- Resource registry, generational handles, completion tickets and deferred retirement use engine-owned code. No new general-purpose allocator is mandatory.
- Begin with conservative/dedicated Vulkan allocations. Physical aliasing is disabled by default; do not introduce Vulkan Memory Allocator without a separate measured need and ADR/dependency qualification.
- DOT and JSON diagnostic export is emitted by MEngine. Graphviz is an optional viewer, not a runtime/build requirement.
- The shader tool reuses glslang/shaderc and SPIRV-Tools. The narrow M2 reflection metadata may use compiler reflection output or a project-owned limited SPIR-V metadata reader. SPIRV-Cross is not required for the Vulkan-only M2 path.
- The supplied glyph-atlas text path does not require FreeType/font rasterization.
- Benchmarks use a project-owned deterministic harness; timestamps use Vulkan query facilities when supported. No mandatory Tracy/profiler package is introduced.

## 3. Candidates requiring separate qualification if a real need arises

| Candidate | Potential role | Alternatives/current decision | Qualification required before adoption |
|---|---|---|---|
| SPIRV-Cross | SPIR-V reflection and future GLSL/HLSL/MSL translation | Not required for M2 Vulkan artifacts; consider only when a future backend needs it | Immutable upstream revision, verified archive digest, SPDX identifier, exact license-text digest, host/target role, supported platforms, build options and conformance results. |
| SPIRV-Reflect | Narrow shader interface reflection | Compiler reflection output or project-owned limited parser are current candidates | Same immutable-source, digest, licence and toolchain qualification; approve separate dependency ADR if chosen. |
| FreeType | Font rasterization/import in a later text pipeline | M2 consumes a supplied glyph atlas | Exact release/options, FTL/GPL licensing choice, text digest and redistribution review. Not M2-required. |
| Tracy | Optional advanced profiling | Project-owned counters, CPU clocks and Vulkan timestamp queries meet M2 needs | Demonstrated measurement gap, exact revision/license and package review. |
| Vulkan Memory Allocator | Vulkan suballocation optimization | Conservative allocations first; engine-owned allocator only if required | Memory requirement tests, exact revision, digest, licence and measurable benefit. |
| RenderDoc | GPU frame capture | Any suitable available capture utility; no capture tool linked into MEngine | Record actual tool/version, capture format and host compatibility; not a build dependency. |

No candidate in this section is approved, added to the lock or assumed installed.

## 4. Lock freeze gate

Keep `dependencies/lock.json` at `NOT_FROZEN` until every required dependency has: immutable upstream identity or exact package ownership/version provenance; verified archive/package digest; actual SPDX licence identifier; licence-text digest; host/target role; build options/patches; supported platforms; redistribution review where applicable; qualification build IDs; and test report references.

A package version reported by one developer's system is not, by itself, sufficient provenance for a frozen cross-platform lock. The M1 acceptance state does not waive ADR-017. The M2 planning review does not qualify or freeze dependencies.
