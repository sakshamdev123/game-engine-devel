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
