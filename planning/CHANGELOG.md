# Changelog

## Phase 0.1 — 2026-12-21

- Split Vulkan, desktop OpenGL, GLES, WebGL2 and optional WebGPU into independent backend implementations.
- Added explicit Vulkan per-platform minimum/optional profiles and runtime capability detection.
- Clarified shader compilation/translation per backend and WebGPU/WGSL as an independent path.
- Reworked physics into custom MEngine 2D-first, 3D-second and advanced-simulation-later milestones; retained optional Box2D/Jolt adapters.
- Separated workload classification/algorithm family from quality/performance tuning and benchmarked only equivalent problems.
- Replaced initial per-module public binary plan with monolithic static/shared SDK products and modular internal CMake components.
- Defined C++ ABI restrictions and versioned C ABI ownership/lifetime/error/thread contracts.
- Defined binding routes for Python, Rust, C#, Lua, Java/Kotlin and JS/TS.
- Added immutable dependency lock, license/security and reproducible build policies; marked candidate dependencies unqualified until tested.
- Added per-subsystem coverage targets and strict build/link/package/runtime verification distinctions.
- Added export/runtime/scene/asset/shader/plugin version manifests, migrations, Android signing and browser COOP/COEP requirements.
- Replaced M1 configure-only acceptance with SDL3/Vulkan triangle, cleanup, tests and static/shared installed SDK external consumers.
- No engine implementation was started.
