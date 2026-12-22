# M2 Regression Strategy — Protecting the Accepted M1 Baseline

## 1. Golden rule

The Git tag `mengine-m1-accepted` is immutable. M2 work branches from it. The direct M1 Vulkan renderer and triangle path remain available until graph-backed rendering has passed equivalent runtime, resize, presentation, synchronization, validation and shutdown tests. A green CPU build is not evidence that the Intel Vulkan path still works.

## 2. Verification layers

| Layer | Tests | Environment | Evidence label |
|---|---|---|---|
| Core CPU | EngineHost lifecycle, Result/Error, logging, C ABI, input state, GPU selection policy | GCC/Clang host, no GPU | `CPU TESTED` |
| RHI/graph CPU | Handle generation/epoch, descriptor validation, capability rules, graph dependencies, version hazards, cycles, load/store, subresource overlap, lifetime and deterministic export | No graphics SDK/GPU | `RHI CPU TESTED` |
| Shader host tool | Include dependency resolution, input/tool/option hashes, compile invocation/manifest, deterministic SPIR-V digest, reflection and validation failure | Build host with qualified shader compiler/validator | `SHADER TOOL TESTED` |
| Graphics compilation | RHI Vulkan translation units, SDL3/Vulkan package, shader compile, SPIR-V Vulkan 1.1 validation, static/shared SDK | Graphics development packages installed | `GRAPHICS BUILD TESTED` |
| Software Vulkan | Vulkan instance/device, resource/graph execution under lavapipe or another software ICD | Software ICD | `SOFTWARE VULKAN` (not physical hardware) |
| Physical Intel | Direct M1 triangle, graph triangle, 2D and forward 3D samples, buffers/images/pipelines, synchronization/retirement, resize, validation and shutdown | Intel `8086:9a78` target | `INTEL GPU REGRESSION VERIFIED` |
| GPU capture | Actual Vulkan frame from deterministic M2 sample, capture metadata/tool/device/hash | Physical Vulkan run and appropriate capture utility | `GPU CAPTURE RECORDED` |
| Benchmark | Deterministic 2D and forward 3D runs; graph/resource/draw/batch data; CPU timings; GPU timestamps if supported | Named software/physical device with toolchain metadata | `BENCHMARK RECORDED` |
| SDK integration | Installed static/shared external consumers, public-header leak tests, C ABI tests | GCC/Clang | `SDK CONSUMER VERIFIED` |

## 3. Required M1 checks after renderer-affecting changes

1. Build static/shared SDK with GCC and Clang Debug/Release.
2. Run core, C ABI, input and GPU-selection policy tests.
3. Build and execute all four installed external consumers.
4. Run shader compilation and SPIR-V validation for the Vulkan 1.1 target.
5. Run the retained direct M1 triangle on Intel with validation enabled.
6. Run the graph-backed triangle on the same Intel device.
7. Exercise resize; verify swapchain generations advance, old-generation resources retire only after graphics uses and presentation ownership are complete, and rendering continues.
8. Verify per-image present-semaphore reuse/retirement, validation warnings/errors and shutdown/resource destruction.

The physical Intel test is repeated if M2 changes frame synchronization, resource lifetime, swapchain retirement, shader/pipeline layout or backend object destruction. It is not necessary to rerun it for isolated documentation changes or CPU-only graph algorithm changes with no shared renderer code.

## 4. CPU property and failure-injection tests

- Random DAGs compared with a reference reachability/topological implementation.
- Cycles and conflicting version declarations fail deterministically with named cycle/hazard paths.
- Multi-reader versions and chained writes validate RAW/WAR/WAW edge construction.
- `Load`, `Clear`, `DontCare`, imported initial state and transient read-before-write are tested.
- Random subresource ranges cover overlapping/disjoint mip, layer, aspect and buffer-byte intervals.
- Random resource owner/drop/command-retain/submit/complete sequences must never destroy before all required completion tickets.
- Synthetic queue completion ordering includes two queues completing in opposite orders and a one-ordered-context backend profile.
- Device epoch invalidation prevents stale handles resolving after simulated device loss/recreation.
- Partial object-creation failure unwinds in reverse dependency order.
- External side-effect and present passes cannot be incorrectly culled.

Synthetic queue/device/capability inputs are CPU tests, not physical Vulkan evidence.

## 5. Image and graph regression

Capture reference frames only from a real application execution. Store scene description/seed, GPU/backend/driver, compiler/shader-tool versions, extent, colour-space, capture tool/version and tolerance. Use documented per-backend tolerances; exact bitwise identity is not required across drivers. Graph dumps, state/barrier plans, resource lifetime reports and capability JSON are also golden-tested where deterministic. A checked-in expected image or capture must never be fabricated or generated from a mock backend.

## 6. Deterministic benchmark procedure

- Use seed `0x4D454E32`, a 1280×720 target, 1,024 fixed 2D sprite quads grouped across four predeclared material/texture/blend combinations, and 64 indexed 3D instances from four fixed mesh geometries. Store all sample assets and parameters in the benchmark manifest.
- Comparable baseline runs use 60 warm-up frames and 300 measured frames. Any reduced CI/diagnostic profile is explicitly labelled and is not compared as the baseline. Retain the raw or losslessly retained sample series.
- Record graph pass count/order, resource count, transient allocation decisions/bytes, draw calls and 2D batch splits.
- Measure CPU batch generation, command recording and submission separately with a monotonic host clock.
- Collect GPU timestamps only when the selected queue exposes valid timestamp bits and timestamp period; otherwise report `GPU_TIMING_UNAVAILABLE` and the reason.
- Include median and P95, variance where meaningful, commit, OS, compiler/flags, build type, dependency/tool identity, GPU UUID/driver/API and render extent.
- Do not introduce an arbitrary pass/fail performance threshold before a repeatable baseline has been captured. Any later threshold requires repeated comparable runs and a documented workload.

## 7. Capture procedure

Capture at least one actual Vulkan frame from the graph-backed deterministic triangle, 2D or forward 3D sample using an available appropriate tool. Retain the native capture artifact, tool/version, GPU/driver, scene/frame/extent, engine commit and SHA-256. If no suitable tool is available, mark capture `PENDING` and record the reason; do not substitute screenshots, mocks or synthetic artifacts. Capture utilities remain external diagnostic tools, not engine runtime dependencies.

## 8. Failure classification

`FAIL` means a command ran and failed. `SKIPPED` means the prerequisite/host capability was unavailable. `PENDING` means not executed. `SOFTWARE VULKAN` means execution on software and never substitutes for Intel physical hardware. `USER-SUPPLIED` indicates evidence provenance, not a test status. `GPU CAPTURE RECORDED` identifies a real capture artifact, not a screenshot. All reports include host OS, compiler, backend/device, dependency/tool identities and commit.
