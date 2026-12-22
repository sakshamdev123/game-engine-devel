# Testing and Quality Matrix (Phase 0.1)

## 1. Verification states

Every platform/product uses separate status fields: `configured`, `compiled`, `linked`, `installed`, `packaged`, `smoke-tested`, `runtime-verified`, `hardware-verified`. A later state implies earlier states but not the reverse. Tests report exact runner/device, compiler, dependency lock, backend and test revision.

## 2. Test classes retained

| Test class | Coverage |
|---|---|
| Unit/property | Math, allocators, handles, errors, logger, event queues, ECS, transform hierarchy, serialization, asset metadata, algorithms |
| Integration | Input→gameplay, physics→transform, asset→render, scene save/load, audio events, scripting, network replication |
| Regression | Fixed issues and saved deterministic fixtures across backends/platforms |
| Graphics | Device/context creation, resource lifetime, shaders, pipeline, render targets, barriers/sync, resizing, debug output, image regression |
| Physics | Analytic collision, manifolds, solver, friction, joints, CCD, stability, advanced simulations as implemented |
| Fuzz | Asset importers, scene/project/serialization parsers, shader metadata, network packet parser, manifests |
| ABI | C symbols, versioned structs, handle lifetime, static/shared consumer, compatibility baseline |
| Binding | Import/build/sample, GC/Drop/SafeHandle/JNI/JS lifecycle, callback/thread contract |
| Export | Manifest/dependency closure, assets, shaders, package validity, missing/corrupt resources, signing verification |
| Cross-platform | GCC/Clang, Windows MSVC/MinGW, Android NDK, Emscripten browser runtime |
| E2E | Editor create/edit/save/play/export, external SDK consumer games, player/headless startup |

## 3. Per-subsystem coverage targets

Coverage is a diagnostic target, not the sole definition of correctness. Targets apply to mature testable CPU-side lines and exclude generated code/third-party code with documented filters.

| Subsystem | Mature line coverage target | Additional required evidence |
|---|---:|---|
| core, Result/Error, diagnostics | 85% | failure injection, concurrency and sink failure tests |
| math | 90% | property tests, numeric edge cases, scalar/SIMD equivalence |
| memory/resource handles | 90% | sanitizer, leak, lifetime and alignment tests |
| jobs/events | 80% | stress, cancellation, TSan and starvation tests |
| ECS/scene/serialization | 85% | invariants, fuzzing, migration and round-trip tests |
| Physics2D/3D | 85% | analytic suites, stability scenarios, differential adapter optional |
| assets/import/cooking | 80% | fuzz corpus, malformed input, deterministic cook hashes |
| RHI CPU-side management | 80% | backend validation and GPU resource retirement tests |
| backend GPU code | No single line threshold | validation layers/debug output, real hardware and image regression |
| animation/navigation/AI | 80% | deterministic scenario and quality metrics |
| audio DSP | 80% | impulse/frequency response, real-time stress, latency |
| networking | 85% for parser/protocol | fuzz, loss/reorder/latency simulation, security invariants |
| C ABI | 90% for C wrapper | ABI diff, invalid handles, ownership and threading tests |
| bindings | 80% wrapper code | independent language examples and runtime lifetime tests |
| editor | 70% initially, rising by maturity | workflow E2E and transaction/undo invariants |
| export/packaging | 85% parser/manifest code | clean-target install/launch, reproducible artifact checks |

A coverage target can be deferred only with a recorded reason, compensating tests and approval. GPU/driver branches are not falsely scored by CPU line coverage.

## 4. Compiler/build CI

### Linux required

- GCC Debug and Release.
- Clang Debug and Release.
- Static SDK consumer.
- Shared SDK consumer.
- ASan/UBSan on supported unit/integration jobs.
- TSan on jobs not using incompatible proprietary runtime components.
- Formatting and Clang-Tidy.

### Windows

- Native MSVC build/test on Windows runner.
- MinGW-w64 cross-compile from Linux plus native Windows runtime job where possible.
- Separate ABI/artifact directories; never mix MSVC and MinGW libraries.

### Android

- NDK configure/build for ARM64 and optional x86_64.
- APK/AAB packaging and signature verification.
- Emulator lifecycle/smoke tests plus physical hardware graphics/audio/input tests before claiming device coverage.

### WebAssembly

- Emscripten static link/package.
- Browser automation (Chromium and at least one other supported browser engine where feasible).
- WebGL2 runtime rendering, resize/input/audio activation and asset fetch checks.
- Separate optional WebGPU runtime matrix.
- Optional threaded build only in COOP/COEP-enabled deployment fixture.

## 5. M1 vertical slice tests

Unit:
- Result/Error value/error propagation.
- Logging format/filter/sink and concurrent writes.
- Input state transition and event ordering.
- SDL/window lifecycle state tests where mockable.
- RHI descriptor validation and GPU resource state/lifetime bookkeeping.

Integration:
- SDL3 window + Vulkan surface + instance/device/swapchain.
- Input event dispatch to application.
- Render clear + triangle with resize handling.
- Frame synchronization and deferred resource destruction under validation layers.
- Shutdown with no validation errors/leaked engine-owned GPU objects.
- Static and shared installed SDK external consumers compile/link/run.

Runtime evidence:
- One real Linux Vulkan device.
- Software Vulkan CI path (e.g. Mesa lavapipe) where available; recorded separately from hardware.
- Saved screenshot and runtime/validation log.

## 6. Fuzzing and regression

Fuzz target inputs must be length-bounded, corpus-versioned and run under sanitizers. Initial targets: project/scene parsing, binary serialization, manifest parsing, shader metadata, C ABI handle validation and network packet parsing. Regression fixtures preserve minimized inputs and expected outcomes.

## 7. Benchmarking

Google Benchmark or equivalent harness with pinned workload seeds. Record CPU/GPU/driver, compiler, flags, dependency revisions, test conditions, mean/median/variance/P95/P99 as meaningful, memory/allocation count and correctness/quality metrics. Performance claims require repeated runs and workload documentation.

## 8. CI artifacts and gating

Every CI run uploads logs, CTest XML, coverage, sanitizer reports, ABI symbol diffs, dependency lock digest, package manifests, exported package hashes, benchmark JSON and screenshots where applicable. Required branch protection is based on the matrix's required jobs; unavailable hardware jobs are clearly marked pending, not green by assumption.
