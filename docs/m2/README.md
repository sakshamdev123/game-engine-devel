# M2 Planning Package

**Status:** Implementation authorized; Increment 1 complete and CPU-tested on Debian. M2 as a milestone remains in progress and is not accepted.
**Predecessor:** M1 accepted and frozen at `mengine-m1-accepted`.

## Review documents

- [M2_SCOPE.md](M2_SCOPE.md) — complete M2 scope and later milestone boundaries.
- [M2_ARCHITECTURE.md](M2_ARCHITECTURE.md) — RHI, backend capability, lifetime, graph, shader tool, capability report, 2D/3D renderer and diagnostics architecture.
- [PHASE_0_1_CONFORMANCE_MATRIX.md](PHASE_0_1_CONFORMANCE_MATRIX.md) — feature and implementation-increment traceability to original requirements/ADRs.
- [M2_IMPLEMENTATION_PLAN.md](M2_IMPLEMENTATION_PLAN.md) — 13 independently testable increments and acceptance evidence.
- [M2_ACCEPTANCE_CRITERIA.md](M2_ACCEPTANCE_CRITERIA.md) — formal M2 acceptance gates, captures and benchmark evidence.
- [M2_REGRESSION_STRATEGY.md](M2_REGRESSION_STRATEGY.md) — retained M1 regression strategy.
- [M2_RISKS.md](M2_RISKS.md) — technical risks and verification mitigations.
- [M2_DEPENDENCY_IMPACT.md](M2_DEPENDENCY_IMPACT.md) — dependency reuse, qualification policy and alternatives.
- [M2_PROPOSED_SOURCE_TREE.md](M2_PROPOSED_SOURCE_TREE.md) — proposed paths only; no M2 source targets exist.
- [M2_OPEN_DECISIONS.md](M2_OPEN_DECISIONS.md) — explicit approval questions.
- [PHASE_0_1_BASELINE_AND_STATUS.md](PHASE_0_1_BASELINE_AND_STATUS.md) — baseline identity, preservation and status addendum.
- [CONFORMANCE_AUDIT.md](CONFORMANCE_AUDIT.md) — final audit conclusion, Git provenance and integrity results.

## Proposed ADRs

- ADR-027 — common RHI contracts and capability extensions.
- ADR-028 — versioned render-graph resources and deterministic compilation.
- ADR-029 — GPU resource retirement and completion tickets.
- ADR-030 — Vulkan 1.1 render-graph execution profile.

All four ADRs are proposed and remain subject to approval. They do not supersede the Phase 0.1 ADRs or accepted M1 ADRs.

## Implementation progress

- [M2_IMPLEMENTATION_STATUS.md](M2_IMPLEMENTATION_STATUS.md) — current 13-increment status and environment-separated evidence.
- [M2_FILE_CHANGE_REPORT.md](M2_FILE_CHANGE_REPORT.md) — source/document changes for the current delivery.
- [Increment 1 report](increments/INCREMENT_01_PORTABLE_RHI_CONTRACTS.md) — portable public RHI contracts and Debian CPU verification.
- `scripts/archlinux_m2_increment01_verify.sh` — non-privileged target-Arch CPU-only Increment 1 verification script.

Explicit user authorization to begin M2 implementation was received on 2026-12-22. Increment 1 is complete and CPU-tested. Increment 2 source is implemented with the namespace correction from the two supplied Arch runs, but the corrected graphics matrix and Vulkan runtime operations still require a fresh user-executed Arch verification. `dependencies/lock.json` remains `NOT_FROZEN`; M1 direct-renderer source remains the regression baseline. No new Arch or physical GPU result is claimed by this Debian workspace.
