# Graphics Backend Architecture and Compatibility (Phase 0.1)

## 1. Independent backend implementations

| Backend target | API/profile | Platform | Status in roadmap |
|---|---|---|---|
| `rhi_vulkan` | Vulkan 1.1 baseline; optional 1.2/1.3/1.4 tiers | Linux, Windows, Android | First backend |
| `rhi_opengl` | Desktop OpenGL 4.6 core | Linux, Windows | Separate backend after Vulkan baseline |
| `rhi_gles` | OpenGL ES 3.0 baseline; optional 3.1/3.2 profiles | Android | Separate mobile backend |
| `rhi_webgl2` | WebGL 2 / GLSL ES 3.00 | WebAssembly browsers | Separate browser backend |
| `rhi_webgpu` | WebGPU API + WGSL | Browsers/hosts with validated support | Optional, later backend |

No native Vulkan or desktop OpenGL calls are used inside browser builds. WebGPU is its own API/backend, not a disguised Vulkan backend.

## 2. Vulkan API version policy

The engine selects the highest API version supported by the loader, OS platform, driver and physical device, but only requests features in the selected feature profile. Do not infer driver support from the OS version.

| Target | MEngine production minimum | Optional higher tiers | Compatibility notes |
|---|---|---|---|
| Linux x86-64 | Vulkan 1.1 | 1.2, 1.3, 1.4 | Requires a conformant loader/ICD and selected device features; 1.4 is optional, not the baseline |
| Windows x86-64 | Vulkan 1.1 | 1.2, 1.3, 1.4 | Same feature-profile rule; test both MinGW and MSVC application builds but driver is system-provided |
| Android ARM64 | Vulkan 1.1 for primary production profile (Android 10/API 29+ recommended) | 1.3 profile on supported Android 13+ devices; 1.4 profile on supported Android 16+ devices | Driver may expose less than OS maximum; optional legacy Vulkan 1.0.3 profile may be maintained for API 24+ devices only if separately tested |
| Android x86-64 | Vulkan 1.1 where device/driver supports it | 1.3/1.4 where available | Secondary target; hardware/driver availability is less predictable; OpenGL ES fallback required |
| WebAssembly | Not applicable | WebGPU is a separate optional API | Browser does not expose native Vulkan to the game runtime |

Android platform documentation distinguishes OS API level from the Vulkan version reported by the actual driver. Android native engine guidance recommends Android 10/API 29+ and Vulkan 1.1 for a modern Vulkan target, while older API 24+ devices may expose Vulkan 1.0.3. Android platform requirements are evolving; runtime enumeration remains authoritative. See official Android Vulkan guidance: https://developer.android.com/games/develop/vulkan/native-engine-support and AOSP: https://source.android.com/docs/core/graphics/implement-vulkan.

The Vulkan SDK installed on a developer host is a build/validation toolchain, not a minimum runtime driver requirement. At this planning date LunarG announced SDK 1.4.370.0 on 2026-12-15; SDK revision may be pinned separately from the engine's runtime API baseline: https://www.lunarg.com/lunarg-releases-vulkan-sdk-1-4-370-0/.

## 3. OpenGL profiles

- Desktop OpenGL: 4.6 Core is the required MEngine desktop profile on Linux/Windows. A lower profile is not silently substituted. If a future compatibility profile is desired, it must be a separately declared target.
- OpenGL ES: 3.0 is the baseline; 3.1 adds compute/storage features when available, and 3.2 adds optional capabilities. The backend tests/profile are selected per device.
- WebGL 2: baseline browser API, approximately aligned with the ES 3.0 feature family. It does not provide desktop GL's geometry/tessellation pipeline or compute shader functionality.

## 4. RHI design without an artificial common denominator

### 4.1 Shared contract

Common RHI abstractions: device, surface/presentation, buffer, texture, sampler, shader artifact, pipeline, resource binding, command recording, render target, query, fence/completion token, capability profile and resource destruction/lifetime.

### 4.2 Optional typed feature interfaces

Optional interfaces include compute dispatch, storage-buffer operations, async transfer queue, indirect draw, multiview, external memory/semaphore interop, ray tracing, mesh/task shaders and API-specific debug facilities. A backend advertises these only when the compiled implementation and selected device can support the declared semantics.

### 4.3 Native escape hatch

An explicitly scoped `withNativeHandle`/extension query allows interop for expert users. Its handle validity, synchronization obligations, lifetime and backend restrictions must be documented. Public APIs never force clients to include native graphics headers unless they opt into the native extension.

### 4.4 Capability record

Record at least:

- backend name/version and engine backend build revision;
- API and shading-language versions;
- device vendor/device/driver identifiers;
- queue types and queue families where applicable;
- maximum image dimensions, layers, attachments and samples;
- format/usage support;
- compute/storage/indirect/multiview/ray-tracing feature bits;
- descriptor/binding limits;
- memory budget/heap data where exposed;
- presentation/surface support;
- required extensions and missing optional features.

Capability records are diagnostic and export-validation inputs, not an assumption that all devices of a platform are equivalent.

## 5. Backend feature parity matrix

Legend: `Core` = intended common support; `Native` = backend-specific/full semantics; `Partial` = restricted implementation; `No` = unavailable by API/profile; `Optional` = only if runtime capability query succeeds.

| Feature | Vulkan 1.1+ | Desktop GL 4.6 | GLES 3.0 | WebGL 2 | WebGPU |
|---|---|---|---|---|---|
| Basic raster 2D/3D | Core | Core | Core | Core | Core |
| Render targets/textures | Core | Core | Core | Core | Core |
| Depth/stencil/MSAA | Core/format-dependent | Core/format-dependent | Partial/format-dependent | Partial/format-dependent | Core/format-dependent |
| Compute shaders | Core | Core | No (ES 3.1+) | No | Core |
| Storage buffers | Core | Core | No (ES 3.1+) | No | Core |
| Geometry shaders | Core | Core | No | No | No in baseline WebGPU |
| Tessellation | Core | Core | No | No | No in baseline WebGPU |
| Indirect drawing | Core | Core/extension/profile | Partial/extension-dependent | Restricted/extension-dependent | Indirect support depends on API features and browser implementation; query |
| Explicit async queues | Native | No | No | No | No Vulkan-style multiple queue model |
| Explicit barriers/layouts | Native | Translated state/memory barriers | Translated | Translated | WebGPU validation-managed model |
| Descriptor sets | Native | Emulated binding tables | Emulated binding tables | Emulated binding tables | Bind groups (not identical semantics) |
| GPU timestamps/queries | Native | Core/extension | Partial | Restricted | Timestamp query feature optional |
| Ray tracing | Optional extensions/features | No standard core backend | No | No | Not baseline |
| External memory/semaphore | Native extensions | Platform extensions | Platform extensions | No general native interop | Browser-managed |

Every row must be validated on real hardware/browser versions. The table is a design expectation, not proof of implementation parity.

## 6. Shader translation and compilation

Each shader package stores source and per-target cooked artifacts. Use an engine shader interface/reflection schema to ensure compatible resource semantics.

| Backend | Compile/cook route | Runtime validation |
|---|---|---|
| Vulkan | GLSL/HLSL variant -> shaderc/glslang -> SPIR-V -> SPIRV-Tools validation/reflection | Vk shader module/pipeline creation and validation layers |
| Desktop GL 4.6 | Prefer SPIR-V -> SPIRV-Cross -> GLSL 4.60 where supported; retain explicit GLSL source variant for cases needing manual adaptation | Driver compile/link logs and debug output |
| GLES 3.x | GLSL ES source variant or validated SPIR-V cross-compilation to GLSL ES 3.00/3.10/3.20 target | Device compile/link and profile tests |
| WebGL 2 | GLSL ES 3.00 artifact only | Browser compile/link and automated render tests |
| WebGPU | WGSL source/artifact validated by WGSL tooling/browser; optional codegen only when compiler compatibility is proven | WebGPU shader/pipeline validation and browser tests |

SPIRV-Cross is a SPIR-V-to-GLSL/HLSL/MSL translator and reflection tool; do not plan it as a WGSL translator. Source: https://github.com/KhronosGroup/SPIRV-Cross. WGSL is WebGPU's shader language: https://www.w3.org/TR/WGSL/.

Shader cache key includes source and include hashes, tool versions/commits, target API/profile, feature defines, reflection schema version and compiler options. Do not reuse a shader binary across incompatible profiles just because the source filename matches.

## 7. Backend-specific limitations and diagnostics

- No silent capability downgrade. Log selected backend/device/profile and every fallback.
- The renderer selects a supported rendering path at project/device initialization (e.g. clustered unavailable -> forward path) and reports visual/quality differences.
- WebGL2 projects must avoid required compute paths or provide CPU/fragment alternatives; compute-only content is export-blocking for WebGL2.
- GLES 3.0 projects needing compute must declare GLES 3.1 as a requirement or provide a fallback.
- WebGPU may require different resource layouts and explicit shader variants; renderer feature parity is validated, not presumed.
- Headless runtime has no RHI dependency unless a headless GPU test profile is explicitly selected.

## 8. Tests

Backend-specific conformance suite: device discovery, context/surface creation, limits/formats, shader variants, buffer/texture upload, pipeline creation, render targets, depth/blend, resize/recreate, synchronization, resource retirement, debug output, device loss/error path, cleanup, parity scenes and image tolerance. CI distinguishes software GPU runtime, real device runtime, compile-only and not-yet-tested.
