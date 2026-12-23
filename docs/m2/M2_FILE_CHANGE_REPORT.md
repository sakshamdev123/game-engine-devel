# MEngine M2 — Current File Change Report

This report covers the Increment 1 baseline already in the project and the Increment 2 failure reconciliation changes delivered in this source package. No Increment 3 implementation is included.

## Increment 1 files retained

- `include/mengine/rendering/*.hpp` — portable backend identities, errors, capabilities, device, resources, execution, render-pass, pipeline, presentation, optional extensions and umbrella contracts.
- `tests/rhi_cpu/` — common contract tests and public-header self-containment/native-SDK boundary tests.
- `tests/test_device_request_evaluation.cpp` — request feature-priority and backend/API/UUID regression test added during Increment 2 failure correction.
- `scripts/archlinux_m2_increment01_verify.sh` — non-privileged Arch Increment 1 verification.

## Increment 2 source changes

- `src/graphics/vulkan/vulkan_backend.hpp/.cpp` and `src/graphics/vulkan/vulkan_surface_provider.hpp` — backend-private Vulkan adapter and surface-provider bridge; the `.cpp` fix removes invalid `DeviceRejection::priority` access and consumes normalized blocking rejection reasons from Increment 1.
- `src/graphics/vulkan/vulkan_capability_report.hpp/.cpp` — backend-private report model/serializer; the `.cpp` escaper now performs explicit unsigned-byte conversion to remove the Clang sign-conversion warning.
- `src/platform/sdl3_window.hpp/.cpp` — private `IPlatformSurface`/Vulkan surface-provider implementation; existing public RHI headers remain SDL/Vulkan-free.
- `examples/gpu_report/main.cpp` — SDL surface initialization/window creation returns CTest skip 77 only when no display/video backend is configured; with an explicitly configured display/backend, SDL failure is a runtime failure. No-device, incompatible request and capability-limited drawable conditions retain distinct outcomes.
- `CMakeLists.txt` — register device-request evaluation CPU regression and existing GPU-report/test targets.
- `tests/test_device_request_evaluation.cpp` — Required/Preferred/Optional feature and backend/API/UUID rejection regression.
- `scripts/archlinux_m2_increment02_verify.sh` — resolve loader using pkg-config library directory/real paths with `ldconfig` fallback; preserve per-operation command, exit and log fields; distinguish blocked prerequisites as PENDING; correct skip exit semantics; parse CTest JUnit XML and record skipped tests separately; avoid duplicate install records; bounded runtime commands.
- `examples/gpu_report/example-report.json` and `docs/m2/schemas/vulkan-capability-report-v1.schema.json` — explicitly synthetic report fixture and versioned schema.
- `docs/m2/increments/INCREMENT_02_FAILURE_ANALYSIS.md` — six failure and two skip analysis based on the actual supplied Arch logs.
- `docs/m2/increments/INCREMENT_02_VULKAN_RHI_ADAPTER.md` and `docs/m2/VULKAN_GPU_CAPABILITY_REPORT.md` — corrected status, exit semantics and target verification requirements.
- `docs/m2/M2_IMPLEMENTATION_STATUS.md`, `README.md`, `FEATURE_STATUS.md` — reconcile reported Arch failure run and latest Debian evidence.
- `docs/m2/M2_FILE_CHANGE_REPORT.md` — this change inventory.

## Supplied Arch evidence preserved

- `artifacts/m2/archlinux/20261222T114109Z-37334/` — original report JSON/Markdown, TSV, environment, Vulkan summary, four configure logs, four verbose build logs, compiler caches, ICD/layer manifests, DRM permissions, provenance and SHA-256 manifest.
- `artifacts/m2/archlinux/20261222T114109Z-37334/RECONCILIATION.json` and `RECONCILIATION.md` — operation-level diagnosis and correction status.

The original tar SHA-256 is `8b64d16f0720bdc2e645dc0729baf3922a11c1c9d8993907efb2441c28d6710a`. The original archive had no CTest XML, downstream consumer logs, MEngine GPU report output, surface/swapchain logs, validation output or cleanup logs; these stages were not reached because all four graphics builds stopped at the compiler error.

## Debian evidence

- `artifacts/m2/failure-reconciliation/debian/20261222T115604Z/` — fresh core-only GCC/Clang Debug/Release configure/build logs, compiler caches, 10/10 CTest logs/XML per configuration, installs, independent consumer logs, environment, command ledger and clean SDK file manifests.
- `artifacts/m2/failure-reconciliation/debian/RESULTS.json` and `MATRIX_SUMMARY.md` — latest 40/40 CTest and 8/8 consumer summary.
- `artifacts/m2/failure-reconciliation/debian/superseded-first-nine-test-run/` — earlier nine-test logs retained and clearly labelled superseded.
- `artifacts/m2/archlinux/20261222T120909Z-3440/` — final Debian host-guard run; script correctly returns 2 on Debian. This is not Arch verification.

The graphics-enabled Debian configure was attempted but stopped at missing SDL3 package metadata. Vulkan headers and `/dev/dri` were absent. No graphics-enabled translation unit was compiled on Debian.

## Explicitly preserved

- M1 direct renderer implementation and M1 acceptance evidence remain unchanged.
- Increment 1 public RHI contract types remain unchanged.
- The original 53 Phase 0.1 planning files remain unchanged.
- `dependencies/lock.json` remains byte-for-byte unchanged and `NOT_FROZEN`.
- No Increment 3 resource registry or ownership implementation was added.
- No Git/GitHub operation was performed.


## Latest two-run Arch failure reconciliation and correction

- `examples/gpu_report/main.cpp` — qualify the SDL window as `mengine::platform::Sdl3Window`; the actual Arch logs in both supplied runs identified this exact namespace error as the shared cause of all four compiler build failures per run.
- `scripts/archlinux_m2_increment02_verify.sh` — M1 opt-in value is recorded; requested-but-unbuilt triangle is BLOCKED/NOT_LAUNCHED, unrequested is SKIPPED/NOT_LAUNCHED, and built-without-display is CAPABILITY_LIMITED. The command and child exit state are not fabricated.
- `scripts/lib/mengine_m1_triangle_gate.sh`, `tests/scripts/test_m1_triangle_gate.sh` — four-state gate and regression test.
- `docs/m2/increments/INCREMENT_02_ARCH_EVIDENCE_INVENTORY.md` — TAR integrity, run inventory, exact logs used, missing artifacts, and operation comparison.
- `docs/m2/increments/INCREMENT_02_ARCH_FAILURE_ANALYSIS.md` — eight failed build invocations (one shared root cause) and all 19 non-passing operations per run.
- `artifacts/m2/archlinux/20261222T123640Z-45602/` and `.../20261222T123802Z-46330/` — selected original reports, operation tables, environment, Vulkan summary, configure/build logs, compiler cache snapshots and per-file checksums copied from the supplied archive. Partial CMake/Ninja build caches were excluded.
- `artifacts/m2/archlinux/ORIGINAL-UPLOADED-TAR-MEMBERS.txt` and `ORIGINAL-UPLOADED-TAR-SHA256.txt` — original TAR inventory and uploaded archive digest.
- `artifacts/m2/failure-reconciliation/debian/20261222T174500Z-debian-final/` — fresh GCC/Clang Debug/Release CPU-only builds, 10/10 CTests per configuration, CTest XML, clean installs and eight independent static/shared consumers.
- `artifacts/m2/script-host-guard/debian/20261222T130447Z-2747/` — actual Debian-only host guard run, including opt-in environment capture; not Arch evidence.

The original Phase 0.1 planning files, Increment 1 portable RHI public headers, accepted M1 renderer and `dependencies/lock.json` were not changed. No Increment 3 implementation or Git operation was performed.


## Increment 2 delivery delta against the immediately preceding source ZIP

Compared file-by-file against the immediately preceding `MEngine-M2-Development.zip` (SHA-256 `8e886a19ddfd50897234e3c30496895753297dc4c53246473211ba3d6d0d7f49`): **9 modified, 132 added, 0 removed**. The complete path-level delta is in `artifacts/m2/INCREMENT_02_FILE_DELTA.txt`.

The only production C++ source modification relative to that archive is `examples/gpu_report/main.cpp`, which now qualifies `Sdl3Window` as `mengine::platform::Sdl3Window`. The only production verification-script modification is `scripts/archlinux_m2_increment02_verify.sh`; it captures the M1 opt-in, classifies a requested-but-unbuilt executable as BLOCKED/NOT_LAUNCHED, preserves numeric child exit codes only for launched processes, separates skipped/pending/capability-limited counts, and emits schema-v3 operation records. Remaining changes are source/test documentation and retained evidence, including both supplied Arch runs and the final Debian verification. Its final status accounting also treats an optional validator outside Increment 2 as NOT_APPLICABLE (visible but not pending), a missing required `vulkaninfo` diagnostic as BLOCKED/NOT_LAUNCHED, and absent validation-layer/DRM capabilities as CAPABILITY_LIMITED only when the corresponding host evidence records their absence.
