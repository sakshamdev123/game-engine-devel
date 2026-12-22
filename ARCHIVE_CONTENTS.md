# MEngine M1 Baseline + M2 Planning Review Archive Contents

This package preserves the accepted M1 source baseline and adds a Phase 0.1 conformance-audited, documentation-only M2 architecture proposal. The local Git repository, full available Git history and annotated tag `mengine-m1-accepted` are included. The tag points to the imported accepted M1 snapshot. No M2 source implementation, stubs, CMake targets or dependency changes have been added.

## M1 baseline

- C++20 engine core and public C++/C API.
- SDL3 platform adapter and input state.
- Vulkan 1.1 renderer, triangle shaders/example and vendor-neutral GPU selection.
- Static/shared SDK products, CMake install package, external consumers and tests.
- Full approved Phase 0.1 architecture package under `planning/`, preserved byte-for-byte.
- M1 acceptance report, machine-readable result, ADRs and accepted baseline freeze record.

## M1 evidence preserved

- Debian core-only GCC/Clang Debug/Release build, CTest, install and downstream consumer logs.
- User-supplied Arch graphics matrix summary for run `20261221T152430Z-74179`.
- User-supplied Intel hardware capability, triangle presentation, manual resize/swapchain generation and shutdown summary.
- Prior automated Vulkan validation summary (zero warnings/errors), clearly separated from the manual console summary.
- Historical Debian host-guard logs labelled as Debian, not Arch verification.
- The original raw Arch run folder was not present in the earlier workspace archive; its absence and the provenance of summaries are documented.

## Frozen M1 baseline identity

- Version: `0.1.0`.
- Accepted archive SHA-256: `be5927b242223422a99b90912afe9d53f4245fe8af5ec9572fe7da6c1ae3ef4e`.
- Git tag: `mengine-m1-accepted`.
- Tagged commit: `707b95291fe1340bac8e4ec29f560ce520f46d46`.
- Annotated tag object: `80fd92add9a965e92a056cea89d72fbea1885925`.
- Freeze records: `artifacts/m1/M1_BASELINE_FREEZE.md` and `.json`.
- Exact original accepted archive preserved at `artifacts/m1/frozen/MEngine-M1-ArchLinux.zip` with adjacent SHA-256 file.

The tag is an import snapshot because the accepted archive did not contain historical Git metadata. No earlier commit history was fabricated.

## Original Phase 0.1 architecture

- 53 approved files under `planning/`, preserved unchanged from the M1 baseline commit.
- `artifacts/m2/phase0_1-sha256-manifest.txt` verifies all 53 file paths and SHA-256 digests.
- The conformance audit references the frozen commit rather than mutable working copies.

## M2 conformance-audited planning package

- `docs/m2/PHASE_0_1_CONFORMANCE_MATRIX.md` — subsystem and all 13 increment traceability.
- `docs/m2/M2_SCOPE.md` — complete M2 scope and M3–M11 boundaries.
- `docs/m2/M2_ARCHITECTURE.md` — RHI, backend capabilities, resource lifetime, graph, shader tool, capability report, 2D/3D renderer and diagnostics.
- `docs/m2/M2_IMPLEMENTATION_PLAN.md` — 13 independently testable increments.
- `docs/m2/M2_ACCEPTANCE_CRITERIA.md` — M2 acceptance gates, M1 regression, capture and benchmark evidence.
- `docs/m2/M2_REGRESSION_STRATEGY.md` — retained M1 regression and environment-separated evidence.
- `docs/m2/M2_RISKS.md` — technical risks and mitigations.
- `docs/m2/M2_DEPENDENCY_IMPACT.md` — dependency reuse, qualification policy and alternatives.
- `docs/m2/M2_PROPOSED_SOURCE_TREE.md` — proposed paths only; no source targets exist.
- `docs/m2/M2_OPEN_DECISIONS.md` — explicit approval questions.
- `docs/m2/PHASE_0_1_BASELINE_AND_STATUS.md` — baseline identity and status addendum.
- `docs/m2/CONFORMANCE_AUDIT.md` and `artifacts/m2/CONFORMANCE_AUDIT.json` — audit findings and integrity results.
- Proposed ADR-027 through ADR-030 under `docs/adr/`; all remain proposed and unaccepted.

## Git and dependency state

- Includes M1 import snapshot commit, pre-audit M2 proposal commit and a separate M2 conformance-review commit.
- The M1 annotated tag remains at the original accepted M1 commit.
- No Git remote is configured; all commits in this package are local.
- `dependencies/lock.json` remains `NOT_FROZEN`.
- M2 implementation remains unauthorized and has not begun.

## Excluded generated material

No build caches, object files, staging prefixes or fabricated runtime evidence were added by this planning review. The package retains the accepted M1 project's evidence plus M2 planning documents and the Git metadata needed to preserve the baseline and review history.
