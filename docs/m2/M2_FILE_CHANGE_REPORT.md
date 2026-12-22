# M2 Increment 1 — File Change Report

## Added public RHI contracts

- `include/mengine/rendering/backend.hpp`
- `include/mengine/rendering/error.hpp`
- `include/mengine/rendering/capabilities.hpp`
- `include/mengine/rendering/device.hpp`
- `include/mengine/rendering/resource.hpp`
- `include/mengine/rendering/execution.hpp`
- `include/mengine/rendering/render_pass.hpp`
- `include/mengine/rendering/pipeline.hpp`
- `include/mengine/rendering/presentation.hpp`
- `include/mengine/rendering/extensions.hpp`
- `include/mengine/rendering/rhi.hpp`

## Added verification script

- `scripts/archlinux_m2_increment01_verify.sh` — non-privileged Arch-only Increment 1 build/test/install/consumer matrix with fresh compiler directories and per-operation evidence.

## Added tests

- `tests/rhi_cpu/test_rhi_contracts.cpp`
- `tests/rhi_cpu/header_backend.cpp`
- `tests/rhi_cpu/header_error.cpp`
- `tests/rhi_cpu/header_capabilities.cpp`
- `tests/rhi_cpu/header_resource.cpp`
- `tests/rhi_cpu/header_device.cpp`
- `tests/rhi_cpu/header_execution.cpp`
- `tests/rhi_cpu/header_render_pass.cpp`
- `tests/rhi_cpu/header_pipeline.cpp`
- `tests/rhi_cpu/header_presentation.cpp`
- `tests/rhi_cpu/header_extensions.cpp`
- `tests/rhi_cpu/header_rhi.cpp`
- `tests/rhi_cpu/check_public_header_boundary.cmake`

## Modified integration and SDK checks

- `CMakeLists.txt` — add RHI contract CTest and per-header self-containment compile target.
- `examples/consumer-static/main.cpp` — include and exercise the installed RHI public header.
- `examples/consumer-shared/main.cpp` — include and exercise the installed RHI public header.

## Added M2 status and evidence records

- `docs/m2/increments/INCREMENT_01_PORTABLE_RHI_CONTRACTS.md`
- `docs/m2/M2_IMPLEMENTATION_STATUS.md`
- `docs/m2/M2_FILE_CHANGE_REPORT.md`
- `artifacts/m2/increment-01/` — actual Debian configure/build/CTest/XML/install/consumer evidence.

## Explicitly unchanged

- No files under `src/core/`, `src/platform/` or `src/graphics/vulkan/` were modified.
- No original `planning/` files were modified.
- No M1 acceptance record or M1 evidence file was modified.
- No dependency manifest or lock entry was added; `dependencies/lock.json` remains `NOT_FROZEN`.
- No Git commit, branch, remote, tag or push operation was performed.

## Additional project-status/documentation updates for the authorized implementation start

- `README.md` — current M2 increment status, exact verification command and Debian-vs-Arch evidence boundary.
- `FEATURE_STATUS.md` — M2 implementation status while retaining M1 acceptance and qualifications.
- `docs/m2/M2_SCOPE.md` and `docs/m2/M2_ARCHITECTURE.md` — header/status notes reflect the user's implementation authorization; technical scope is unchanged.
- `docs/m2/M2_IMPLEMENTATION_PLAN.md` — records implementation authorization, sequential increments and user-managed Git/ZIP delivery.
- `docs/m2/M2_ACCEPTANCE_CRITERIA.md`, `docs/m2/M2_RISKS.md`, `docs/m2/M2_OPEN_DECISIONS.md` — update the execution/decision process to use the approved defaults and isolate unresolved items.
- `docs/m2/M2_PLANNING_STATUS.json` and `docs/m2/M2_PROPOSED_SOURCE_TREE.md` — machine-readable planning status and proposed-vs-implemented tree status.
- `docs/m2/CONFORMANCE_AUDIT.md` — retains the historical audit and records the later authorization without altering original Phase 0.1 source files.
- `docs/m2/increments/INCREMENT_01_PORTABLE_RHI_CONTRACTS.md` — exact scope, constraints, tests and environment evidence for Increment 1.
- `artifacts/m2/increment-01/` — final build matrix, exact command ledger, environment/toolchain, GCC/Clang builds and CTest XML, SDK install manifests, downstream consumer logs, and development note.
- `artifacts/m2/archlinux/20261222T081614Z-4510/` — corrected Debian host-guard result for the Arch-only CPU verifier; explicitly not an Arch test.

No `.git` history is created, altered, committed or included as part of this implementation delivery. The user's local Git management remains external to this source ZIP.


# M2 Increment 2 — Vulkan adapter and capability report

## Added private Vulkan backend and surface bridge

- `src/graphics/vulkan/vulkan_backend.hpp/.cpp` — actual Vulkan 1.1 instance creation, physical-device inspection, capability conversion, device request evaluation, logical-device and native queue creation, validation callback and typed queue/presentation-capabilities extensions.
- `src/graphics/vulkan/vulkan_surface_provider.hpp` — internal-only SDL/Vulkan surface-provider bridge.
- `src/graphics/vulkan/vulkan_capability_report.hpp/.cpp` — backend-private runtime report model and locale-independent, escaped JSON serializer.
- `examples/gpu_report/main.cpp` — `mengine_gpu_report` runtime executable with headless/surface modes, GPU preference/UUID and validation options.
- `examples/gpu_report/example-report.json` — synthetic CPU fixture; explicitly not a physical-device report.
- `docs/m2/schemas/vulkan-capability-report-v1.schema.json` and `docs/m2/VULKAN_GPU_CAPABILITY_REPORT.md` — versioned report schema and usage/semantics.
- `docs/m2/VULKAN_BACKEND_INCREMENT_02.md` and `docs/m2/increments/INCREMENT_02_VULKAN_RHI_ADAPTER.md` — backend design, ownership and Increment 2 scope boundary.

## Modified implementation/build/policy files

- `CMakeLists.txt` — adds internal `rhi_vulkan` object target, GPU report executable/schema install, serializer/JSON tests and optional graphics smoke tests. Existing static/shared SDK and M1 renderer targets remain.
- `include/mengine/graphics/gpu_selection.hpp` — adds software preference and an explicit `presentation_required` candidate field whose default remains true for the M1 windowed policy; headless discovery no longer fabricates present support.
- `src/platform/sdl3_window.hpp/.cpp` — implements the private Vulkan surface-provider extension while keeping SDL3/Vulkan native types out of public SDK headers. Existing M1 renderer source is unchanged.
- `tests/test_gpu_selection.cpp` — tests software preference and truthful headless/presentation candidate behavior.
- `tests/test_vulkan_capability_report.cpp`, `tests/validate_vulkan_capability_report.py` — serializer escaping/null/determinism/support tests and JSON structural validation.
- `scripts/archlinux_m2_increment02_verify.sh` — non-privileged Arch graphics build/runtime/device-report workflow.
- `README.md`, `FEATURE_STATUS.md`, `ARCHIVE_CONTENTS.md`, `docs/m2/M2_IMPLEMENTATION_STATUS.md` — current Increment 2 status and precise Debian/Arch verification boundary.

## Verification files

- `artifacts/m2/increment-02/` — Debian environment, GCC/Clang Debug/Release configure/build/CTest/XML, installs, eight independent consumer configure/build/run logs, synthetic report validation, graphics configure blocker, script syntax/host-guard results and toolchain/command ledger.
- `artifacts/m2/archlinux/` — previous Increment 1 host-guard history plus this increment's corrected Debian host-guard record. No actual Arch run is present.

## Explicit non-changes / pending work

- `src/graphics/vulkan/vulkan_context.cpp` (accepted M1 direct renderer) was not modified or replaced.
- No production OpenGL/GLES/WebGL2/WebGPU backend target was added.
- No Increment 3 resource registry/RAII owners, Increment 4 resource allocations, Increment 5 command submission/completion, shader tool (Increment 6), complete pipelines (Increment 7), render graph (8–10), 2D/3D renderers (11–12) or benchmarks/captures (13) were implemented.
- No persistent `VkSwapchainKHR` lifecycle, image acquire/present or new rendering path is implemented by Increment 2. A short-lived swapchain create/query/destroy smoke operation is implemented for surface validation; logical-device and swapchain smoke operations require the graphics-enabled runtime and have not been executed on Debian.
- `dependencies/lock.json` was not modified and remains `NOT_FROZEN`.
- No Git/GitHub operations were performed.

## M2 Increment 2 — Vulkan RHI adapter and runtime capability report

### Added private backend implementation

- `src/graphics/vulkan/vulkan_backend.hpp/.cpp` — Vulkan 1.1 loader/instance/validation setup, all-device enumeration and capability queries, UUID/driver/device conversion, request filtering and vendor-neutral selection, queue-family topology, logical-device and queue creation, surface compatibility, and a one-shot swapchain create/query/destroy smoke operation.
- `src/graphics/vulkan/vulkan_surface_provider.hpp` — internal-only bridge for platform-required instance extensions, surface creation and drawable pixel extent.
- `src/graphics/vulkan/vulkan_capability_report.hpp/.cpp` — versioned runtime-report data model and deterministic/escaped JSON serializer.
- `examples/gpu_report/main.cpp` — `mengine_gpu_report`, with headless or hidden SDL3 surface operation, integrated/discrete/software/automatic preference, UUID selection and validation policy.
- `docs/m2/schemas/vulkan-capability-report-v1.schema.json` and `docs/m2/VULKAN_GPU_CAPABILITY_REPORT.md` — schema, nullable-field semantics and swapchain-smoke result semantics.
- `examples/gpu_report/example-report.json` — generated serializer fixture explicitly marked `SYNTHETIC_CPU_TEST_FIXTURE_NOT_HARDWARE`.
- `scripts/archlinux_m2_increment02_verify.sh` — Arch-only non-privileged matrix, installed consumers, runtime capability reports, JSON validation, timeouts and CTest/evidence collection.

### Modified code/build files

- `CMakeLists.txt` — isolated internal `rhi_vulkan` object target, linked into existing SDK variants only with graphics enabled; installs the report executable and schema; adds serializer and JSON tests plus runtime report tests.
- `include/mengine/graphics/gpu_selection.hpp` — shared vendor-neutral selection now supports software preference, headless presentation requirements and supported preferred-feature tie-breaking while retaining primary GPU-class preference.
- `src/platform/sdl3_window.hpp/.cpp` — adds the private Vulkan surface provider implementation and drawable-pixel extent query. Existing M1 direct renderer implementation remains unchanged.
- `src/graphics/vulkan/vulkan_context.cpp` — unchanged; it remains the accepted M1 direct renderer.
- `tests/test_gpu_selection.cpp` — adds synthetic software, headless, preferred-feature and GPU-class policy checks.
- `tests/test_vulkan_capability_report.cpp` and `tests/validate_vulkan_capability_report.py` — exercise escaped JSON, nullability, deterministic serialization, enabled/support consistency and presentation-smoke data.
- `README.md`, `FEATURE_STATUS.md`, `ARCHIVE_CONTENTS.md`, `docs/m2/M2_IMPLEMENTATION_STATUS.md`, `docs/m2/M2_FILE_CHANGE_REPORT.md` — status and verification boundaries updated.

### Increment 2 verification evidence

- `artifacts/m2/increment-02/` — Debian environment/toolchain, compiler cache identity, GCC/Clang build logs, final CTest logs and XML, clean installed SDK manifests, 8 downstream consumer configure/build/run logs, serializer fixture validation, graphics configure blocker, shell syntax/host-guard records, source-change manifest and preservation report.
- `artifacts/m2/archlinux/` — only host-guard output generated from Debian during this task; no actual Arch hardware run is included.

### Explicit scope boundary

- No Increment 3 resource registry, Increment 4 resource allocators, Increment 5 command submission/completion, Increment 6 shader tool, Increment 7 full pipeline abstraction, Increment 8 CPU render graph, Increment 9 graph executor, Increment 10 graph-backed renderer, Increment 11 2D renderer, Increment 12 3D renderer or Increment 13 benchmark/capture implementation was added.
- The short-lived Vulkan swapchain smoke test does not acquire/present an image or submit rendering commands. The accepted M1 direct renderer remains the only rendering/presentation path.
- `dependencies/lock.json` remains unchanged and `NOT_FROZEN`. Original Phase 0.1 documents and M1 acceptance evidence remain unchanged.
- No Git/GitHub operation was performed.

- Capability report example was hardened to use an explicitly synthetic, non-enumerated device with reserved `0xFFFF` IDs, no surface, and `not_requested` swapchain status; it cannot be mistaken for user Intel hardware or a successful runtime smoke.
