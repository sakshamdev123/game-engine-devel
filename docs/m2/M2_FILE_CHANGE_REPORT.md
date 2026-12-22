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


# M2 Increment 2 — Arch Failure-Evidence Reconciliation

## Changes made in this reconciliation

- `docs/m2/increments/INCREMENT_02_FAILURE_ANALYSIS.md` — records the user-reported run ID and aggregate `15/6/2`, but explicitly leaves all six operation-level failures and both skip/pending operations unclassified because the raw Arch run directory was not present in the supplied archive or accessible file library. It records required evidence fields for each unknown item and the command to package the existing run directory.
- `examples/gpu_report/main.cpp` — statically reviewed; no C++ change was made because the required Arch operation-level failure evidence is missing and the task requested failure diagnosis before source changes. The current `SDL initialization/window creation -> 77` path is documented as a possible skip-misclassification issue, not mapped to the six failures. Other `77` paths cover no enumerated Vulkan device and zero-size drawable capability limitation.
- `scripts/archlinux_m2_increment02_verify.sh` — final JSON/Markdown include each operation's status/name/detail. Overall JSON status now uses `INCOMPLETE_SKIPPED_OR_PENDING` when there are skips and no failures; exit `3` makes such a run non-successful. Exit `0` is reserved for no failures and no skips; `1` means operation failure; `2` means host/architecture guard rejection.
- `README.md`, `FEATURE_STATUS.md`, `docs/m2/M2_IMPLEMENTATION_STATUS.md`, and `docs/m2/increments/INCREMENT_02_VULKAN_RHI_ADAPTER.md` — distinguish the user-supplied aggregate result from Debian verification and document the evidence gap and verification-script report/exit-code correction; the CLI skip-classification issue remains open.
- `artifacts/m2/failure-reconciliation/debian/` — preserves Debian environment, fresh compiler/configuration build and CTest evidence, eight installed SDK consumer logs, a normalized matrix summary, CMake/CLI/script checks and the graphics dependency blocker.

## What was deliberately not changed

- No Vulkan adapter, SDL surface, logical-device, queue, swapchain or GPU-report C++ implementation was changed in response to the six unknown failures; there is no raw failure evidence to justify such changes.
- M1 direct renderer source was not changed.
- Increment 1 public RHI contracts were not changed.
- No Increment 3 source was started.
- Original Phase 0.1 planning documents, the M1 acceptance report/evidence, and `dependencies/lock.json` were preserved.
- No Git/GitHub operations were performed.

## Verification boundary

Debian 13 core-only GCC/Clang Debug/Release builds pass 9/9 CTests each (36/36), and eight clean installed static/shared consumers pass. The Vulkan/SDL translation units were not compiled on Debian due missing SDL3 development files and Vulkan headers. The Arch run `20261222T101917Z-30908` is user-reported only; raw logs were not included and are required before operation-level failure diagnosis.


# File-change report — Increment 2 failure reconciliation

Compared current project files to the exact `MEngine-M2-Development.zip` recovered from the Library at the start of this turn. New files under `artifacts/m2/failure-reconciliation/` and the new failure-analysis document are listed separately as this reconciliation evidence.

- Existing files modified: **7**
- New project files: **17** (including the failure analysis)
- Existing files removed: **0**

## Modified files
- `ARCHIVE_CONTENTS.md`
- `FEATURE_STATUS.md`
- `README.md`
- `docs/m2/M2_FILE_CHANGE_REPORT.md`
- `docs/m2/M2_IMPLEMENTATION_STATUS.md`
- `docs/m2/increments/INCREMENT_02_VULKAN_RHI_ADAPTER.md`
- `scripts/archlinux_m2_increment02_verify.sh`

## New project documentation
- `docs/m2/increments/INCREMENT_02_FAILURE_ANALYSIS.md`

## New evidence files
- `artifacts/m2/failure-reconciliation/ARCH_EVIDENCE_INVENTORY.md`
- `artifacts/m2/failure-reconciliation/arch-user-run-unverified.json`
- `artifacts/m2/failure-reconciliation/debian/M1-archive-final.sha256`
- `artifacts/m2/failure-reconciliation/debian/MATRIX_SUMMARY.md`
- `artifacts/m2/failure-reconciliation/debian/arch-host-guard-final.exit`
- `artifacts/m2/failure-reconciliation/debian/arch-host-guard-final.stderr`
- `artifacts/m2/failure-reconciliation/debian/arch-host-guard-final.stdout`
- `artifacts/m2/failure-reconciliation/debian/arch-host-guard.exit`
- `artifacts/m2/failure-reconciliation/debian/arch-host-guard.stdout`
- `artifacts/m2/failure-reconciliation/debian/arch-script-bash-n-final.log`
- `artifacts/m2/failure-reconciliation/debian/arch-script-bash-n.exit`
- `artifacts/m2/failure-reconciliation/debian/arch-script-bash-n.log`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/3.31.6/CMakeCCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_C.bin`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/3.31.6/CompilerIdC/CMakeCCompilerId.c`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/3.31.6/CompilerIdC/a.out`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/Export/82696ffb82746e1c38dfde9d27b740d4/MEngineTargets-debug.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/Export/82696ffb82746e1c38dfde9d27b740d4/MEngineTargets.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_c_api_shared_tests.dir/tests/test_c_api.c.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_c_api_tests.dir/tests/test_c_api.c.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_gpu_selection_tests.dir/tests/test_gpu_selection.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_queue_family_selection_tests.dir/tests/test_queue_family_selection.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_contract_tests.dir/tests/rhi_cpu/test_rhi_contracts.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_backend.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_capabilities.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_device.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_error.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_execution.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_extensions.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_pipeline.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_presentation.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_render_pass.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_resource.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_rhi.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_shared.dir/src/core/c_api.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_shared.dir/src/core/engine.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_shared.dir/src/core/log.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_static.dir/src/core/c_api.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_static.dir/src/core/engine.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_static.dir/src/core/log.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_tests.dir/tests/test_core.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_vulkan_report_json_tests.dir/src/graphics/vulkan/vulkan_capability_report.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/mengine_vulkan_report_json_tests.dir/tests/test_vulkan_capability_report.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/CTestTestfile.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/MEngineConfig.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/MEngineConfigVersion.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/Testing/Temporary/CTestCostData.txt`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/Testing/Temporary/LastTest.log`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/artifacts/m2/failure-reconciliation/debian/clang-debug-ctest-final.xml`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/install_manifest.txt`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/libmengine_shared.so`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/libmengine_shared.so.0`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/libmengine_shared.so.0.1.0`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/libmengine_static.a`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/mengine_c_api_shared_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/mengine_c_api_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/mengine_gpu_selection_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/mengine_queue_family_selection_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/mengine_rhi_contract_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/mengine_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/mengine_vulkan_report_json_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-debug/vulkan-capability-report-fixture.json`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/3.31.6/CMakeCCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_C.bin`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/3.31.6/CompilerIdC/CMakeCCompilerId.c`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/3.31.6/CompilerIdC/a.out`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/Export/82696ffb82746e1c38dfde9d27b740d4/MEngineTargets-release.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/Export/82696ffb82746e1c38dfde9d27b740d4/MEngineTargets.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_c_api_shared_tests.dir/tests/test_c_api.c.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_c_api_tests.dir/tests/test_c_api.c.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_gpu_selection_tests.dir/tests/test_gpu_selection.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_queue_family_selection_tests.dir/tests/test_queue_family_selection.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_contract_tests.dir/tests/rhi_cpu/test_rhi_contracts.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_backend.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_capabilities.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_device.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_error.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_execution.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_extensions.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_pipeline.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_presentation.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_render_pass.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_resource.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_rhi.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_shared.dir/src/core/c_api.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_shared.dir/src/core/engine.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_shared.dir/src/core/log.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_static.dir/src/core/c_api.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_static.dir/src/core/engine.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_static.dir/src/core/log.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_tests.dir/tests/test_core.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_vulkan_report_json_tests.dir/src/graphics/vulkan/vulkan_capability_report.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/mengine_vulkan_report_json_tests.dir/tests/test_vulkan_capability_report.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/CTestTestfile.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/MEngineConfig.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/MEngineConfigVersion.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/Testing/Temporary/CTestCostData.txt`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/Testing/Temporary/LastTest.log`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/artifacts/m2/failure-reconciliation/debian/clang-release-ctest-final.xml`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/install_manifest.txt`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/libmengine_shared.so`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/libmengine_shared.so.0`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/libmengine_shared.so.0.1.0`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/libmengine_static.a`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/mengine_c_api_shared_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/mengine_c_api_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/mengine_gpu_selection_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/mengine_queue_family_selection_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/mengine_rhi_contract_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/mengine_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/mengine_vulkan_report_json_tests`
- `artifacts/m2/failure-reconciliation/debian/build/clang-release/vulkan-capability-report-fixture.json`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/3.31.6/CMakeCCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_C.bin`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/3.31.6/CompilerIdC/CMakeCCompilerId.c`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/3.31.6/CompilerIdC/a.out`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/Export/82696ffb82746e1c38dfde9d27b740d4/MEngineTargets-debug.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/Export/82696ffb82746e1c38dfde9d27b740d4/MEngineTargets.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_c_api_shared_tests.dir/tests/test_c_api.c.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_c_api_tests.dir/tests/test_c_api.c.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_gpu_selection_tests.dir/tests/test_gpu_selection.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_queue_family_selection_tests.dir/tests/test_queue_family_selection.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_contract_tests.dir/tests/rhi_cpu/test_rhi_contracts.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_backend.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_capabilities.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_device.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_error.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_execution.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_extensions.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_pipeline.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_presentation.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_render_pass.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_resource.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_rhi.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_shared.dir/src/core/c_api.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_shared.dir/src/core/engine.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_shared.dir/src/core/log.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_static.dir/src/core/c_api.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_static.dir/src/core/engine.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_static.dir/src/core/log.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_tests.dir/tests/test_core.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_vulkan_report_json_tests.dir/src/graphics/vulkan/vulkan_capability_report.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/mengine_vulkan_report_json_tests.dir/tests/test_vulkan_capability_report.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/CTestTestfile.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/MEngineConfig.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/MEngineConfigVersion.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/Testing/Temporary/CTestCostData.txt`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/Testing/Temporary/LastTest.log`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/artifacts/m2/failure-reconciliation/debian/gcc-debug-ctest-final.xml`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/install_manifest.txt`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/libmengine_shared.so`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/libmengine_shared.so.0`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/libmengine_shared.so.0.1.0`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/libmengine_static.a`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/mengine_c_api_shared_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/mengine_c_api_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/mengine_gpu_selection_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/mengine_queue_family_selection_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/mengine_rhi_contract_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/mengine_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/mengine_vulkan_report_json_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-debug/vulkan-capability-report-fixture.json`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/3.31.6/CMakeCCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_C.bin`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/3.31.6/CompilerIdC/CMakeCCompilerId.c`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/3.31.6/CompilerIdC/a.out`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/Export/82696ffb82746e1c38dfde9d27b740d4/MEngineTargets-release.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/Export/82696ffb82746e1c38dfde9d27b740d4/MEngineTargets.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_c_api_shared_tests.dir/tests/test_c_api.c.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_c_api_tests.dir/tests/test_c_api.c.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_gpu_selection_tests.dir/tests/test_gpu_selection.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_queue_family_selection_tests.dir/tests/test_queue_family_selection.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_contract_tests.dir/tests/rhi_cpu/test_rhi_contracts.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_backend.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_capabilities.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_device.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_error.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_execution.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_extensions.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_pipeline.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_presentation.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_render_pass.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_resource.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_rhi_header_self_containment.dir/tests/rhi_cpu/header_rhi.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_shared.dir/src/core/c_api.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_shared.dir/src/core/engine.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_shared.dir/src/core/log.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_static.dir/src/core/c_api.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_static.dir/src/core/engine.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_static.dir/src/core/log.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_tests.dir/tests/test_core.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_vulkan_report_json_tests.dir/src/graphics/vulkan/vulkan_capability_report.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/mengine_vulkan_report_json_tests.dir/tests/test_vulkan_capability_report.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/CTestTestfile.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/MEngineConfig.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/MEngineConfigVersion.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/Testing/Temporary/CTestCostData.txt`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/Testing/Temporary/LastTest.log`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/artifacts/m2/failure-reconciliation/debian/gcc-release-ctest-final.xml`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/install_manifest.txt`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/libmengine_shared.so`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/libmengine_shared.so.0`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/libmengine_shared.so.0.1.0`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/libmengine_static.a`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/mengine_c_api_shared_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/mengine_c_api_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/mengine_gpu_selection_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/mengine_queue_family_selection_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/mengine_rhi_contract_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/mengine_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/mengine_vulkan_report_json_tests`
- `artifacts/m2/failure-reconciliation/debian/build/gcc-release/vulkan-capability-report-fixture.json`
- `artifacts/m2/failure-reconciliation/debian/checks-final.tsv`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-build.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-compiler-cache.txt`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-configure.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-consumer-shared-build-final.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-consumer-shared-build.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-consumer-shared-configure.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-consumer-shared-run-final.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-consumer-shared-run.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-consumer-static-build-final.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-consumer-static-build.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-consumer-static-configure.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-consumer-static-run-final.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-consumer-static-run.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-ctest-final.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-ctest.log`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-ctest.xml`
- `artifacts/m2/failure-reconciliation/debian/clang-debug-install.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-build.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-compiler-cache.txt`
- `artifacts/m2/failure-reconciliation/debian/clang-release-configure.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-consumer-shared-build-final.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-consumer-shared-build.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-consumer-shared-configure.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-consumer-shared-run-final.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-consumer-shared-run.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-consumer-static-build-final.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-consumer-static-build.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-consumer-static-configure.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-consumer-static-run-final.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-consumer-static-run.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-ctest-final.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-ctest.log`
- `artifacts/m2/failure-reconciliation/debian/clang-release-ctest.xml`
- `artifacts/m2/failure-reconciliation/debian/clang-release-install.log`
- `artifacts/m2/failure-reconciliation/debian/cmake-list-presets-final.log`
- `artifacts/m2/failure-reconciliation/debian/cmake-list-presets.exit`
- `artifacts/m2/failure-reconciliation/debian/cmake-list-presets.log`
- `artifacts/m2/failure-reconciliation/debian/commands-and-toolchain.txt`
- `artifacts/m2/failure-reconciliation/debian/compiler-identities-final.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/CMakeFiles/consumer.dir/main.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-shared/consumer`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/CMakeFiles/consumer.dir/main.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-debug-static/consumer`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/CMakeFiles/consumer.dir/main.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-shared/consumer`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/CMakeFiles/consumer.dir/main.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/clang-release-static/consumer`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/CMakeFiles/consumer.dir/main.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-shared/consumer`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/CMakeFiles/consumer.dir/main.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-debug-static/consumer`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/CMakeFiles/consumer.dir/main.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-shared/consumer`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/.ninja_deps`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/.ninja_log`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/CMakeCache.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/CMakeFiles/3.31.6/CMakeCXXCompiler.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/CMakeFiles/3.31.6/CMakeDetermineCompilerABI_CXX.bin`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/CMakeFiles/3.31.6/CMakeSystem.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/CMakeFiles/3.31.6/CompilerIdCXX/CMakeCXXCompilerId.cpp`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/CMakeFiles/3.31.6/CompilerIdCXX/a.out`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/CMakeFiles/CMakeConfigureLog.yaml`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/CMakeFiles/TargetDirectories.txt`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/CMakeFiles/cmake.check_cache`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/CMakeFiles/consumer.dir/main.cpp.o`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/CMakeFiles/rules.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/build.ninja`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/cmake_install.cmake`
- `artifacts/m2/failure-reconciliation/debian/consumers/gcc-release-static/consumer`
- `artifacts/m2/failure-reconciliation/debian/dependency-lock-final.sha256`
- `artifacts/m2/failure-reconciliation/debian/environment.txt`
- `artifacts/m2/failure-reconciliation/debian/final-consumer-rerun.tsv`
- `artifacts/m2/failure-reconciliation/debian/final-ctest-rerun.tsv`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-build.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-compiler-cache.txt`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-configure.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-consumer-shared-build-final.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-consumer-shared-build.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-consumer-shared-configure.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-consumer-shared-run-final.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-consumer-shared-run.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-consumer-static-build-final.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-consumer-static-build.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-consumer-static-configure.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-consumer-static-run-final.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-consumer-static-run.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-ctest-final.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-ctest.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-ctest.xml`
- `artifacts/m2/failure-reconciliation/debian/gcc-debug-install.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-build.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-compiler-cache.txt`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-configure.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-consumer-shared-build-final.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-consumer-shared-build.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-consumer-shared-configure.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-consumer-shared-run-final.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-consumer-shared-run.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-consumer-static-build-final.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-consumer-static-build.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-consumer-static-configure.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-consumer-static-run-final.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-consumer-static-run.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-ctest-final.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-ctest.log`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-ctest.xml`
- `artifacts/m2/failure-reconciliation/debian/gcc-release-install.log`
- `artifacts/m2/failure-reconciliation/debian/matrix.tsv`
- `artifacts/m2/failure-reconciliation/debian/phase0.1-manifest-final.log`
- `artifacts/m2/failure-reconciliation/debian/phase0.1-manifest-verification.log`
- `artifacts/m2/failure-reconciliation/debian/preservation-verification.txt`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/c/mengine.h`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/engine.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/export.h`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/graphics/gpu_selection.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/input.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/log.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/rendering/backend.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/rendering/capabilities.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/rendering/device.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/rendering/error.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/rendering/execution.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/rendering/extensions.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/rendering/pipeline.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/rendering/presentation.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/rendering/render_pass.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/rendering/resource.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/rendering/rhi.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/include/mengine/result.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/lib/cmake/MEngine/MEngineConfig.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/lib/cmake/MEngine/MEngineConfigVersion.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/lib/cmake/MEngine/MEngineTargets-debug.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/lib/cmake/MEngine/MEngineTargets.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/lib/libmengine_shared.so`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/lib/libmengine_shared.so.0`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/lib/libmengine_shared.so.0.1.0`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-debug/lib/libmengine_static.a`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/c/mengine.h`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/engine.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/export.h`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/graphics/gpu_selection.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/input.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/log.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/rendering/backend.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/rendering/capabilities.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/rendering/device.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/rendering/error.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/rendering/execution.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/rendering/extensions.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/rendering/pipeline.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/rendering/presentation.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/rendering/render_pass.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/rendering/resource.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/rendering/rhi.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/include/mengine/result.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/lib/cmake/MEngine/MEngineConfig.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/lib/cmake/MEngine/MEngineConfigVersion.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/lib/cmake/MEngine/MEngineTargets-release.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/lib/cmake/MEngine/MEngineTargets.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/lib/libmengine_shared.so`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/lib/libmengine_shared.so.0`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/lib/libmengine_shared.so.0.1.0`
- `artifacts/m2/failure-reconciliation/debian/stage/clang-release/lib/libmengine_static.a`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/c/mengine.h`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/engine.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/export.h`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/graphics/gpu_selection.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/input.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/log.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/rendering/backend.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/rendering/capabilities.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/rendering/device.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/rendering/error.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/rendering/execution.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/rendering/extensions.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/rendering/pipeline.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/rendering/presentation.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/rendering/render_pass.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/rendering/resource.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/rendering/rhi.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/include/mengine/result.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/lib/cmake/MEngine/MEngineConfig.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/lib/cmake/MEngine/MEngineConfigVersion.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/lib/cmake/MEngine/MEngineTargets-debug.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/lib/cmake/MEngine/MEngineTargets.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/lib/libmengine_shared.so`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/lib/libmengine_shared.so.0`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/lib/libmengine_shared.so.0.1.0`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-debug/lib/libmengine_static.a`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/c/mengine.h`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/engine.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/export.h`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/graphics/gpu_selection.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/input.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/log.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/rendering/backend.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/rendering/capabilities.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/rendering/device.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/rendering/error.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/rendering/execution.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/rendering/extensions.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/rendering/pipeline.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/rendering/presentation.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/rendering/render_pass.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/rendering/resource.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/rendering/rhi.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/include/mengine/result.hpp`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/lib/cmake/MEngine/MEngineConfig.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/lib/cmake/MEngine/MEngineConfigVersion.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/lib/cmake/MEngine/MEngineTargets-release.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/lib/cmake/MEngine/MEngineTargets.cmake`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/lib/libmengine_shared.so`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/lib/libmengine_shared.so.0`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/lib/libmengine_shared.so.0.1.0`
- `artifacts/m2/failure-reconciliation/debian/stage/gcc-release/lib/libmengine_static.a`
- `artifacts/m2/failure-reconciliation/phase0_1-verify.log`

## Removed files
- None.

## Code-change boundary

- No Vulkan adapter, SDL3 bridge, GPU-report C++ source, Increment 1 public RHI header, CMake target, or M1 direct renderer source was changed during this reconciliation.
- The Arch verification script report output was clarified: JSON/Markdown now preserve all operation results, and runs with skips are explicitly incomplete (exit code 3 when there are no failures).
- The GPU report SDL initialization return-code concern is documented as a static finding but intentionally not changed until the target failure logs are available.
- No Increment 3 source was added.
