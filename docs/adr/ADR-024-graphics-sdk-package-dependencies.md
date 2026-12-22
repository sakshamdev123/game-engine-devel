# ADR-024: Graphics-enabled installed SDK dependency discovery

**Status:** Accepted

The public C++ and C headers do not include SDL3 or Vulkan headers. The SDL3/Vulkan dependency is private to MEngine implementation sources, but static archives still require their link dependencies at the final consumer link step. Therefore the exported CMake targets retain private dependencies as link-only interface items where needed.

An installed graphics-enabled `MEngineConfig.cmake` must call `find_dependency(SDL3 3.2 CONFIG REQUIRED)` and `find_dependency(Vulkan 1.1 REQUIRED)` before including `MEngineTargets.cmake`. A core-only installation does not search for graphics packages. Shader compilers are host build tools used to build the triangle example and are not runtime dependencies of an installed SDK.

A consumer must install the matching SDL3 and Vulkan development packages for a graphics-enabled SDK; an MEngine package does not bundle those libraries or a Vulkan ICD. The graphics-enabled installation/consumer path has not yet been executed in the current workspace because SDL3 and Vulkan development files are unavailable.
