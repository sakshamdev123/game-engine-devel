# M2 Acceptance Criteria — RHI and 2D/3D Rendering Baseline

**Status:** Proposed; requires explicit approval before implementation.
**Predecessor:** M1 accepted and frozen at `mengine-m1-accepted` (`707b95291fe1340bac8e4ec29f560ce520f46d46`).
**Authority:** Phase 0.1 requirements, roadmap, architecture and ADRs; see `PHASE_0_1_CONFORMANCE_MATRIX.md`.

M2 acceptance is evidence-based. Interface declarations, fake backend targets, synthetic GPU inputs, compilation alone or a planning report are not feature completion.

## 1. RHI architecture and public API

- Common RHI headers compile as C++20 without SDL, Vulkan, GL, GLES, WebGPU or browser SDK headers.
- The backend identity distinguishes Vulkan, desktop OpenGL 4.6, GLES 3.x, WebGL2 and optional WebGPU. M2 implements Vulkan only.
- Common contracts describe genuine portable resource, command-context, execution, presentation and completion semantics. Native queue topology, command pools, binary semaphores and explicit swapchain-image acquisition are optional/capability-specific where not common.
- Capabilities contain feature bits, semantic limits, format×usage×sample support and explicit unavailable reasons. Required feature failure is explicit; preferred/optional fallback is diagnosed.
- Native access is scoped, device-epoch-qualified and requires explicit resource-state/synchronization reconciliation.
- Vulkan/SDL/GL/GLES/WebGPU headers and types remain backend/platform-private.
- Static/shared SDK products and existing package targets remain compatible with M1; internal module targets remain private. Existing versioned C ABI behavior is regression-tested but not expanded into M3.

## 2. Vulkan 1.1 implementation

- Vulkan remains the normative runtime baseline and the existing M1 physical-device/surface selection behavior is reused.
- Physical-device selection considers all enumerated devices and actual presentation support. Graphics and present queue families may differ.
- Buffers, images/textures, views, samplers, shader modules, logical binding layouts, graphics pipelines, Vulkan 1.1 render passes/framebuffers and presentation work through RHI contracts.
- The baseline uses `VkRenderPass`/`VkFramebuffer`, `vkCmdPipelineBarrier`, fences and binary semaphores. It does not require Vulkan 1.2/1.3, dynamic rendering, synchronization2, `vkCmdPipelineBarrier2`, timeline semaphores or `vkQueueSubmit2`.
- Capability report is generated from runtime queries and covers device identity, vendor/device IDs, UUID, driver/API versions, device type, queue topology, present support, formats/usages, relevant limits, enabled/unavailable features and selection rationale.
- Device/resource creation failures unwind safely; device loss invalidates the current epoch and fails outstanding work without indefinite waits.

## 3. Shader tool and artifacts

- Host-native shader tool builds/runs on the build host under ADR-013 and does not link target-platform runtime code.
- Vulkan GLSL/HLSL-authored M2 shaders compile to the Vulkan 1.1 SPIR-V target using qualified compiler inputs.
- Recursive include dependencies are tracked. Source/include hashes, compiler identity/version, command options/defines, target profile, stage, entry point, reflection schema and output digest are stored in the shader manifest.
- Clean repeated builds with identical input/compiler/options produce identical SPIR-V digests; changing an include or compiler/profile/define/options invalidates the cache key.
- SPIR-V is validated for Vulkan 1.1 in the required graphics qualification job. Reflection/interface metadata supports pipeline validation for entry points/stages, descriptors, vertex inputs and fragment outputs; used push-constant ranges are included if the M2 pipeline uses them.
- Invalid source, invalid SPIR-V, unsupported target features and shader/pipeline interface mismatches produce actionable failures.
- No full cross-backend translation or WGSL generation is claimed.

## 4. Commands, synchronization and resource lifetime

- Command/execution state machine rejects illegal begin/end/submit/reset transitions and enforces documented render-thread ownership.
- Vulkan command pools/buffers cannot reset until all submitted uses are complete; these native allocation concepts are not imposed on APIs that do not expose them.
- Every command-recorded resource use is retained until unsubmitted work is discarded or all submitted work completes.
- Completion tickets correspond to actual independently ordered queues. A queue completion does not imply completion on a different queue.
- Frame contexts reset only after their completion fences/tickets are observed. Cross-queue dependencies use the backend's supported semaphore/dependency path.
- Deferred destruction waits for CPU retirement request, no unsubmitted references, all submitted use completion and required external/presentation ownership completion.
- Swapchain generations stop receiving new submissions before retirement. The M1 per-image presentation semaphore ownership rule is retained; presentation consumption is not inferred from an unrelated graphics fence.
- Device loss, partial construction, failure unwind and shutdown paths pass CPU failure-injection tests and Vulkan validation tests.

## 5. Render graph compiler

- Imported and transient resources with explicit initial/final state, logical versions, reads/writes and normalized subresource ranges are supported.
- Transient read-before-write is rejected at subresource/byte-range granularity; a partial write does not initialize untouched ranges. Imported-resource reads are valid only for ranges declared initialized by the external owner.
- Each write declares one predecessor and produces exactly one immutable version. Multiple readers are supported. Multiple writers for the same output version and ambiguous version lineage are rejected.
- `Load` reads initialized predecessor contents; `Clear` initializes from a clear value without reading predecessor content; `DontCare` discards predecessor content and requires complete definition before a later read.
- WAR edges prevent a later destructive write to reused physical storage from overtaking readers of the prior version. WAW edges order overlapping writes. RAW edges connect producers to readers.
- Subresource overlap is evaluated by aspect/mip/layer or buffer byte range. Disjoint ranges avoid false dependencies; unsupported partial-overlap ambiguity is rejected conservatively.
- Conflicting accesses within a pass, undefined stored outputs, invalid load/store combinations, read-before-write and dependency cycles fail with named diagnostics.
- External side-effect passes are explicitly non-cullable and can declare ordering dependencies. Presentation is an explicit terminal consumer of the selected imported swapchain image/version.
- A deterministic topological order, first/last-use intervals and transient allocation plan are emitted. Physical memory aliasing is disabled by default and only enabled when backend memory requirements, alignment/type/format/usage/sample/flags and non-overlapping lifetime prove safety. Imported and persistent resources are never aliased.
- Required state transitions/barriers are generated; unsupported access semantics are rejected, not silently degraded.
- Text, DOT and JSON graph diagnostics are deterministic for identical declarations and capability profiles.

## 6. Renderer consumers

### 6.1 Direct M1 and graph-backed triangle

- The M1 direct triangle remains available as a regression path until graph parity is accepted.
- The graph triangle renders and presents on Vulkan 1.1, with correct synchronization, present transition, resize/swapchain generation retirement and clean shutdown.
- Direct and graph paths are both exercised on the physical Intel acceptance target; image tolerance and expected differences are recorded.

### 6.2 Minimum 2D renderer

- Orthographic camera/view and viewport/scissor behavior are deterministic and tested.
- Sprite quad rendering uses texture-atlas regions with correct UVs.
- Basic batching splits on material/texture/blend/pipeline/capacity incompatibility and exposes batch/draw statistics.
- Basic alpha/blend behavior is correct for the M2 profile.
- Text is rendered as quads using a supplied glyph atlas. Font rasterization and font import are not M2 requirements.
- A deterministic 2D sample has a recorded scene seed, parameters, graph passes, resources, batches and draw calls. CPU unit tests and actual Vulkan image/runtime regression are retained.

### 6.3 Minimal forward 3D renderer

- Basic indexed mesh vertex/index buffers and camera view/projection transforms are exercised.
- A depth attachment and depth test correctly resolve overlapping geometry.
- The minimal forward pipeline renders a deterministic 3D sample on Vulkan 1.1.
- Matrix/coordinate conventions, vertex/index binding, attachment compatibility and depth correctness are tested. This is not a full PBR renderer.

## 7. Performance, GPU captures and diagnostics

- A deterministic benchmark record exists for the 2D and forward 3D samples using the approved initial profile: seed `0x4D454E32`, 1280×720 target, 1,024 2D sprite quads with four fixed material/texture/blend groups, and 64 indexed 3D mesh instances from four fixed geometries. The comparable baseline uses 60 warm-up frames and 300 measured frames; any reduced diagnostic run is separately labelled and is not substituted as the baseline. Each records scene parameters, graph pass count/order, resource count, allocation count/bytes, draw calls, batch statistics and correctness output.
- CPU batch-build, command-recording and submission timings use a monotonic host clock and are explicitly labelled CPU timings.
- GPU pass/frame timestamps are recorded only when the selected queue supports timestamp queries (`timestampValidBits` non-zero) and uses its reported `timestampPeriod`. Otherwise the record states `GPU_TIMING_UNAVAILABLE` with a reason. CPU timing is never presented as GPU timing.
- Benchmark metadata identifies commit, OS, compiler/version/flags, build configuration, shader compiler/tool versions, GPU UUID/name/IDs, driver/API version and dependency/tool provenance. Report median and P95 at minimum; include variance when meaningful. No performance number is fabricated and no threshold is invented without repeated baseline evidence.
- At least one actual Vulkan frame capture from an M2 deterministic sample is captured with an available appropriate tool. The capture file has tool/version, device/driver, commit, scene/frame and SHA-256 metadata. Capture tooling is not a mandatory runtime dependency. If no suitable capture tool is available, capture acceptance is explicitly pending and requires disposition; a mock frame or screenshot is not a substitute.
- Runtime GPU capability report is generated from actual Vulkan queries. Synthetic device profiles are used only in CPU tests and labelled synthetic.
- Vulkan validation warnings/errors, resource lifetime, swapchain generation and shutdown outcomes are retained with run/device/build metadata.

## 8. Build, tests and SDK package

- GCC and Clang Debug/Release build static and shared SDK variants.
- CPU-only RHI/graph/handle/device-selection tests pass without a graphics runtime.
- Graphics-enabled Vulkan source compiles with real SDL3/Vulkan headers and qualified host shader tools.
- Shader compile and SPIR-V validation pass for Vulkan 1.1.
- Installed static/shared SDK consumers configure, link and execute independently.
- Software Vulkan results are explicitly labelled software and do not replace physical GPU acceptance.
- Physical Intel Vulkan execution covers M1 direct path, graph triangle, 2D and 3D samples, resource retirement, resize/swapchain recreation, validation and shutdown.
- Future GL/GLES/WebGL2/WebGPU conformance definitions are reusable and backend-specific, but those production renderers are not claimed as implemented or executed.
- Logs, CTest XML, compiler identities, shader manifests, SPIR-V hashes, graph dumps, capability JSON, validation logs, benchmark JSON, capture metadata/file and consumer reports are retained.

## 9. M1 regression requirements

Any renderer, device, synchronization or resource-lifetime change must retain and re-run the relevant M1 tests:

1. GCC/Clang Debug/Release and static/shared build/package regression.
2. Existing core/C ABI/input/GPU-selection tests and four independent consumers.
3. Direct M1 triangle path startup, presentation, input, resize/swapchain recreation and shutdown.
4. Validation-layer checks and frame/image semaphore ownership.
5. Physical Intel `[8086:9a78]` test after changes to the renderer, synchronization, swapchain retirement or backend destruction.

Documentation-only and isolated CPU graph-algorithm changes without shared renderer code do not require needlessly rerunning the full Intel hardware matrix, but must retain their provenance and test records.

## 10. Scope boundaries and truthful status

- M2 does not implement later milestones M3 through M11 systems listed in `M2_SCOPE.md`.
- Future backend capability profiles and conformance definitions do not imply backend implementation.
- Programmatic Wayland minimize/restore and physical AMD/NVIDIA tests remain separate qualifications; they are not silently added to M2 requirements.
- `dependencies/lock.json` remains `NOT_FROZEN` until ADR-017 requirements are completely qualified.
- Build, link, install, CPU test, software Vulkan, physical GPU, GPU capture and benchmark statuses are reported separately. Skipped/pending is never green.

## 11. Implementation and acceptance gate

Implementation is authorized as of 2026-12-22. M2 remains `IN_PROGRESS / NOT_ACCEPTED` until every applicable criterion above has genuine build, test, runtime and evidence support. A header/interface declaration alone is not implementation acceptance. The accepted M1 direct-renderer path remains the regression baseline throughout.
