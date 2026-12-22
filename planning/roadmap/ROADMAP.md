# MEngine Implementation Roadmap (Phase 0.1)

Dates are intentionally omitted. Scope is sequenced by dependency and acceptance evidence. Advanced features remain tracked even when scheduled later.

## M0 — Planning and approval

**Scope:** Phase 0/0.1 requirements, architecture, module DAG, backend profiles, physics plan, SDK/ABI, bindings, dependency manifest, test/export matrix, risks and ADRs.

**Acceptance:** User approves Phase 0.1. No implementation before approval.

## M1 — Linux SDL3 + Vulkan triangle vertical slice

**Purpose:** Demonstrate a real, end-to-end engine foundation and prove the installed SDK contract, not merely configure CMake.

**Scope:**
- Repository/CMake presets; GCC and Clang builds.
- Pinned/qualified dependency lock for SDL3, Vulkan-Headers/loader/tooling and only the minimum supporting dependencies.
- EngineHost startup/shutdown with `LibraryMinimal` and `Test` profiles.
- Structured logger, Result/Error, source context and terminal/file sinks.
- SDL3 window, event pump and input state/actions required by the demo.
- Vulkan instance, SDL surface, physical-device selection, capability record, device/queue/swapchain and validation configuration.
- Render pass/dynamic rendering decision recorded in ADR; one triangle pipeline and frame loop.
- Frame synchronization, resize/out-of-date handling, GPU buffer/pipeline/resource ownership and deferred destruction.
- Minimal public C++ API and C ABI context/window surface needed for independent SDK consumer test.
- Build both monolithic `mengine_static` and `mengine_shared` variants in GCC and Clang build trees.
- Install each compiler-matched SDK to a clean staging prefix and build external static and shared consumers from outside the repository; do not cross-link C++ consumers against another compiler’s SDK.

**Tests:** Result/error, logging/sink failure, input state, RHI descriptor validation, Vulkan resource lifetime, resize/recreate, startup/shutdown, static/shared consumer. Run Vulkan validation layers; use lavapipe when available for CI but capture a real Linux GPU acceptance run.

**Acceptance criteria:**
1. GCC and Clang Debug builds configure and compile; Release static/shared builds also complete for both compilers.
2. GCC and Clang each produce the monolithic static and shared SDK from the same source revision, with matching compiler/toolchain builds.
3. Unit and integration CTest suites pass under both compiler families.
4. A real SDL3 window opens, receives keyboard/mouse/window events and closes cleanly.
5. Vulkan instance/device/surface/swapchain initialize on a supported Linux device with a saved capability report.
6. A visible triangle is rendered and resizing/recreation works.
7. Shutdown destroys engine-owned GPU resources without validation-layer lifetime/synchronization errors in the acceptance run.
8. GCC-built static and shared external C++ consumers configure/link/run using only their matching installed SDK variants.
9. Clang-built static and shared external C++ consumers configure/link/run using only their matching installed SDK variants.
10. Acceptance artifacts include compiler logs, CTest XML, dependency lock digest, validation log, screenshot, installed file manifests, symbol reports and all consumer logs.

**Planned proof commands:** use exact commands in `BUILD_MATRIX.md`; implement stable preset/target names. Baseline command shape:

```bash
cmake --preset linux-gcc-debug-both
cmake --build --preset linux-gcc-debug-both
ctest --preset linux-gcc-debug-both --output-on-failure
cmake --preset linux-clang-debug-both
cmake --build --preset linux-clang-debug-both
ctest --preset linux-clang-debug-both --output-on-failure
cmake --preset linux-gcc-release-static && cmake --build --preset linux-gcc-release-static
cmake --install build/linux-gcc-release-static --prefix "$PWD/stage/static"
cmake --preset linux-gcc-release-shared && cmake --build --preset linux-gcc-release-shared
cmake --install build/linux-gcc-release-shared --prefix "$PWD/stage/shared"
# Configure/build/run tests/consumer_static and tests/consumer_shared as specified in BUILD_MATRIX.md
./build/linux-gcc-debug-both/applications/mengine_m1_triangle
```

These are future proof commands, not reported execution results. M1 fails acceptance if any static/shared consumer or runtime step is skipped.

## M2 — RHI and 2D/3D rendering baseline

**Scope:** backend-independent resource contracts, Vulkan buffers/textures/pipelines, shader tool, capability report, render graph baseline, 2D batching/sprite/text foundation and forward 3D mesh/camera. Add backend conformance harnesses and document RHI extension semantics.

**Acceptance:** deterministic sample scenes render on Vulkan; resource lifetime/resize/shader tests pass; GPU captures and benchmarks recorded. Renderer interfaces do not require GL backends to be complete yet.

## M3 — SDK/C ABI hardening

**Scope:** C++ API and ABI policy, stable C handles/versioning/errors/thread annotations, export macros, CMake package relocation, install manifests, API/ABI diff and examples.

**Acceptance:** static/shared external consumers compile with GCC and Clang; C consumer uses versioned ABI; shared SONAME/symbol policy and C ABI compatibility tests pass. This extends M1 rather than postponing the initial consumer proof.

## M4 — 2D gameplay vertical slice and Physics2D

**Scope:** sparse-set ECS, GameObject facade, scene hierarchy, serialization/migration first slice, asset loading/cooking, action input, custom 2D rigid bodies/collision/solver, sound playback, clip animation, retained UI basics.

**Acceptance:** at least one playable 2D game using the installed SDK; Physics2D analytic/property/integration suite; no Box2D requirement in shipping runtime. Pong/platformer/top-down samples staged.

## M5 — Editor foundation

**Scope:** project manager, scene viewport, hierarchy, inspector, asset browser, console, undo/redo transactions, play/pause/step, save/reload and runtime debug connection.

**Acceptance:** independently create/open/edit/undo/save/run a project in editor using same installed/runtime APIs; E2E test passes.

## M6 — 3D renderer and Physics3D

**Scope:** PBR, directional/point/spot lights, shadow baseline, mesh import pipeline, skeletal animation, custom 3D rigid-body collision/solver, 3D queries, navigation and AI baseline, physics debug view.

**Acceptance:** representative PBR/animation/physics playground; 3D physics invariants and long-run stability suite pass. Advanced cloth/fluid/vehicle may develop in parallel but cannot block 3D rigid-body delivery.

## M7 — Runtime player, headless, CLI and Linux export

**Scope:** player/headless profiles, project CLI, shader/asset cooking, manifests, dependency closure, plugin compatibility, Linux packaging, license notices, migration and export report.

**Acceptance:** standalone Linux game launches on clean compatible environment without editor or source tree; headless server runs without graphics; package validation and smoke test pass.

## M8 — Desktop OpenGL 4.6 backend

**Scope:** independent GL backend, state tracker, resources, shaders, synchronization mapping, parity and limitation table.

**Acceptance:** declared shared feature set and scenes run under GL 4.6; backend-specific limitations are accurately reported; image regression and debug output pass.

## M9 — GLES, WebGL2 and platform runtime expansion

**Scope:** independent GLES 3.x and WebGL2 backends, Android lifecycle/Gradle/APK/AAB pipeline, Windows native/MSVC and MinGW pipelines, Emscripten package and browser deployment templates. WebGPU remains optional and separate.

**Acceptance:** actual Android device/emulator and real browser runtime tests. Windows native runner verifies output; cross-compilation alone is not runtime acceptance. APK/AAB signing checks pass.

## M10 — Language bindings

**Scope:** incrementally release Python, Rust, C#, Lua, Java/Kotlin, JS/TS. Every language has an independent example and automated test before being marked supported. Lua embedded bridge can be developed earlier for engine scripting; published language coverage remains tiered.

**Acceptance:** each completed binding independently builds/imports/runs its declared API slice and passes lifetime/callback/thread tests. No incomplete binding receives a full-support label.

## M11 — Advanced systems and maturity

**Scope:** advanced physics (joints, CCD, cloth, soft bodies, fluids, vehicles, ragdolls, buoyancy, destruction), renderer GI/ray tracing/temporal techniques, advanced animation, networking prediction/rollback, multiplayer, visual scripting, specialized editor tools, plugin ecosystem, profiling, WebGPU optional backend and collaboration interfaces.

**Acceptance:** each feature is independently tested, benchmarked where relevant, documented, and platform-labelled. Research-level features remain explicitly experimental until stability and quality criteria are met.

## Gate rule

A milestone is accepted only with implementation evidence, unit/integration/regression tests, sanitizer/fuzz evidence where applicable, performance data where relevant, documentation, feature-status update and known limitations. Main remains buildable. A compile-only platform is not runtime-verified.
