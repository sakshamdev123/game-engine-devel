# External References Consulted for Phase 0.1

The following official/current upstream material informs the revised plan. Version and platform support can change; the dependency lock and CI image must be refreshed during implementation qualification.

## Vulkan
- LunarG Vulkan SDK 1.4.370.0 announcement (2026-12-15): https://www.lunarg.com/lunarg-releases-vulkan-sdk-1-4-370-0/
- Android native Vulkan support/version guidance: https://developer.android.com/games/develop/vulkan/native-engine-support
- Android Open Source Project Vulkan implementation and platform requirements: https://source.android.com/docs/core/graphics/implement-vulkan
- Vulkan Profiles overview: https://github.com/KhronosGroup/Vulkan-Profiles/blob/main/OVERVIEW.md

## Platform and shader systems
- SDL releases: https://github.com/libsdl-org/SDL/releases
- SPIRV-Cross capabilities and limitations: https://github.com/KhronosGroup/SPIRV-Cross
- W3C WGSL specification: https://www.w3.org/TR/WGSL/
- Emscripten pthreads and COOP/COEP requirements: https://emscripten.org/docs/porting/pthreads.html
- Web cross-origin isolation reference: https://web.dev/articles/coop-coep/

## Android packaging
- Android app signing: https://developer.android.com/studio/publish/app-signing
- apksigner: https://developer.android.com/tools/apksigner
- bundletool: https://developer.android.com/tools/bundletool

## Build and dependency management
- CMake FetchContent: https://cmake.org/cmake/help/latest/module/FetchContent.html
- CMake package config helpers: https://cmake.org/cmake/help/latest/module/CMakePackageConfigHelpers.html

## Version observations as of 2026-12-21
- LunarG announced Vulkan SDK 1.4.370.0 on 2026-12-15. This is the developer SDK version, not the runtime minimum API.
- SDL release listings showed 3.4.18 as a stable candidate and described 3.5.2 as a preview for a future 3.6.0 release; the plan prefers a stable release candidate pending build qualification.
- Android documents OS-level Vulkan version availability separately from what a particular device driver actually reports. Engine startup must query the driver.
- Emscripten pthread deployments require browser SharedArrayBuffer and cross-origin isolation headers; this is why threaded Web is optional and a single-thread baseline is retained.
