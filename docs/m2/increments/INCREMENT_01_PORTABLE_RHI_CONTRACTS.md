# M2 Increment 1 — Portable RHI Contracts

**Status:** `COMPLETED — CPU TESTED (DEBIAN)`  
**Implementation scope:** portable public contracts and capability/descriptor validation only.  
**Native backend implementation:** none in this increment.

## Implemented surface

Public headers live under `include/mengine/rendering/`:

- `backend.hpp` — distinct Vulkan, desktop OpenGL 4.6, OpenGL ES 3.x, WebGL2 and WebGPU identities; backend/API/shader profile values.
- `error.hpp` — structured backend-neutral errors and `RhiResult<T>`/`RhiResult<void>`.
- `capabilities.hpp` — feature support (including enabled vs supported state), queue semantics, format × usage × sample-count records, limits and explicit required/preferred/optional feature validation.
- `device.hpp` — physical-device identity and UUID, API/driver description, device request/rejection records, logical device/backend interfaces, typed extension lookup and portable resource/presentation factory contracts.
- `resource.hpp` — device-epoch/generation-qualified resource identities; typed buffer/texture/view/sampler/shader/pipeline/render-pass/framebuffer handles; descriptors and CPU-side validation.
- `execution.hpp` — portable command-context state and common draw/copy/render-pass contract; opaque completion token with bounded wait; submission contract.
- `render_pass.hpp` — attachment/load/store/signature/framebuffer descriptions.
- `pipeline.hpp` — shader artifacts and interface metadata, logical binding groups, pipeline layout and raster/depth/blend/vertex-input descriptors.
- `presentation.hpp` — platform-surface abstraction and presentation target; explicit acquired-image/swapchain semantics are a typed optional extension.
- `extensions.hpp` — typed queue topology, async transfer, compute, timestamp query, native backend and external-memory extension contracts.
- `rhi.hpp` — backend-neutral umbrella header.

These are contracts, not claims that their methods have a working Vulkan implementation. Backend identities for GL/GLES/WebGL2/WebGPU are identifiers only; no backend target or stub renderer has been created.

## Contract rules

- No public RHI header includes Vulkan, SDL3, desktop GL, GLES, WebGPU or browser SDK headers.
- A `Supported` feature is not considered usable unless enabled in the effective device profile. Conditional features require explicit enablement.
- Required features reject a device request; unavailable preferred/optional features are reported without silent emulation.
- Queue IDs are engine-owned logical identities, not native family/index values. Independent ordering is explicitly described.
- Explicit swapchain acquisition is not required of context/browser-managed presentation targets.
- Resource handles carry slot, generation, kind and device epoch; they are identities, not owners.
- Texture format/usage/sample support is queried from a capability snapshot, not inferred from a global format boolean.
- Vulkan-specific extensions remain typed and optional; no Vulkan 1.2/1.3 or synchronization2 requirement is introduced.

## Tests

`tests/rhi_cpu/test_rhi_contracts.cpp` covers backend identity separation, API version comparison, supported/enabled feature behavior, required vs preferred feature rejection, device request validation, generation/device-epoch identity, buffer/texture/view descriptor validation, format/usage/sample-count capability checks, and structured results.

Each public header is separately compiled by the `mengine_rhi_header_self_containment` object target. `tests/rhi_cpu/check_public_header_boundary.cmake` scans the common RHI header tree for native SDK includes. The contract test is part of the normal CPU CTest suite.

## Verification results

On Debian GNU/Linux 13 x86-64:

- GCC 14.2 Debug: build passed; 6/6 CTests passed.
- GCC 14.2 Release: build passed; 6/6 CTests passed.
- Clang 17 Debug: build passed; 6/6 CTests passed.
- Clang 17 Release: build passed; 6/6 CTests passed.
- Fresh installed SDKs and independent static/shared consumers: GCC 2/2 and Clang 2/2 built and ran.
- Public RHI header self-containment and no-native-header boundary: passed under both compilers.

The detailed configure/build/CTest/XML/install/consumer logs are in `artifacts/m2/increment-01/`. `scripts/archlinux_m2_increment01_verify.sh` was added for the same CPU-only verification matrix on the target Arch machine; its shell syntax and Debian host-guard behavior were tested here, but the Arch build portion has not been executed.

## Not covered by Increment 1

- SDL3/Vulkan translation-unit compilation, Vulkan adapter, physical-device enumeration and runtime capability reporting.
- Shader tool, SPIR-V compilation or reflection.
- Resource registry/RAII implementation and deferred destruction.
- Vulkan resource allocation, queue submission, pipeline creation, render graph or GPU rendering.

The Debian workspace has no SDL3 development package/config, Vulkan headers/pkg-config package, shader compiler (`glslc`, `glslangValidator`) or `/dev/dri`. No native graphics target was configured or compiled. These are subsequent increments, beginning with the Vulkan adapter, and require graphics dependencies or the user's Arch verification environment.

Clang Release note: the initial verbose build invocation was interrupted by the execution wrapper timeout before Ninja completed. The remaining build steps were then completed with a resumed `cmake --build` invocation; the complete resumed build log and final 6/6 CTest report are retained. This is a successful completed build, but not a single uninterrupted build invocation.
