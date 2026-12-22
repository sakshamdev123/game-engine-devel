# M1 graphics dependencies and qualification

MEngine links against operating-system-provided SDL3 and Vulkan development/runtime packages. It does not vendor SDL, Vulkan headers, the loader, an ICD, validation layers or shader tooling. The graphics-enabled installed SDK config calls `find_dependency(SDL3 3.2 CONFIG REQUIRED)` and `find_dependency(Vulkan 1.1 REQUIRED)` before importing exported targets, so private link-only dependencies are available to static SDK consumers. SDL3/Vulkan headers do not appear in the public MEngine C++ API.

## Host/build tools versus target/runtime components

| Component | Build-time role | Runtime role |
|---|---|---|
| SDL3 | Headers, CMake package and `SDL3::SDL3` link target | SDL video/events/window/input and Vulkan surface; shared SDL3 library when dynamically linked |
| Vulkan-Headers | Vulkan 1.1 API declarations | None |
| Vulkan-Loader | Vulkan CMake imported target and loader library | Dispatches calls to installed vendor ICDs |
| Vendor Vulkan ICD | Not a MEngine build requirement; runtime may be diagnosed | Hardware/software Vulkan implementation chosen by the loader |
| `glslangValidator` or `glslc` | Compiles checked-in GLSL to Vulkan 1.1 SPIR-V | Not needed after SPIR-V has been generated |
| `spirv-val` | Optional validation of generated SPIR-V, when present | None |
| Khronos Validation Layers | Not required to compile; runtime test expects layer when validation is enabled | `VK_LAYER_KHRONOS_validation` and `VK_EXT_debug_utils` provide runtime checks |
| `vulkaninfo`, `vkcube` | Host diagnostics only; never linked to MEngine | Diagnostics only; `vkcube` is not the MEngine application |
| CMake, Ninja, CTest | Configure/build/install/test | None |

The Vulkan header/package version may be newer than 1.1. MEngine requests a Vulkan 1.1 instance and uses render passes/framebuffers; Vulkan 1.3 dynamic rendering is not a requirement.

## Arch Linux target workflow

The user has supplied package-version information that includes SDL3, Vulkan headers/loader/tools, Vulkan validation layers, shaderc/glslang and an Intel Vulkan driver. Those entries are treated as already-installed user-provided context; this project does not ask the user to reinstall the package list. Whether the package configs, binaries, manifests, libraries and Vulkan device actually work is established only by running `scripts/archlinux_m1_verify.sh` on that Arch machine.

The verifier checks `find_package(SDL3 3.2 CONFIG REQUIRED)` and `find_package(Vulkan 1.1 REQUIRED)`, command availability, Arch package database records, loader library cache, ICD and validation-layer manifests plus their declared library paths, successful `vulkaninfo --summary`, DRM render-node access and the Wayland/X11 environment. It performs no package installation or system configuration changes.

## Shader compilation

CMake selects `glslc` if present; otherwise it uses `glslangValidator`. Both compile checked-in GLSL for the explicit `vulkan1.1` target environment. If `spirv-val` is found, `mengine_validate_shaders` validates each generated SPIR-V output with `--target-env vulkan1.1`. Missing both shader compilers is a graphics configure error. Missing `spirv-val` is recorded as an optional validator skip, not a shader build pass.

## Build and runtime dependencies

Use the four `arch-*-*-graphics` CMake presets or the scripted matrix:

```sh
cmake --preset arch-gcc-debug-graphics
cmake --build --preset arch-gcc-debug-graphics
ctest --test-dir build/archlinux/gcc-debug-graphics --output-on-failure
```

The graphics runtime CTest requires a display server, a working Vulkan loader/ICD with SDL surface presentation, compiled shaders, and (because the test explicitly requests validation) the Khronos validation layer and debug-utils extension. A software Vulkan CPU implementation can establish a software runtime test, but it is labelled `SOFTWARE VULKAN` and does not replace a physical Intel GPU test.

## Lock status

`dependencies/lock.json` is intentionally `NOT_FROZEN`. The workspace could not resolve upstream DNS, and it cannot inspect the exact installed Arch package archive contents or license metadata. No immutable commits, archive SHA-256 hashes or SPDX IDs are fabricated. The lock must only be frozen after the actual package/source identities and licenses are inspected, hashes verified, graphics builds and SPIR-V validation pass, and software/physical runtime evidence is captured.
