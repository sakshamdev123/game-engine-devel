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
