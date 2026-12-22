# MEngine — Phase 0.1 Planning Package

**Status:** Planning only; engine implementation has not started.  
**Revision date:** 2026-12-21  
**Approval:** Required before M1 implementation.

## Start here

- `PHASE_0.1_REVIEW_SUMMARY.md` — architectural changes, unresolved decisions, revised milestones and M1 acceptance.
- `MASTER_ARCHITECTURE.md` — authoritative architecture and revised decisions.
- `IMPLEMENTATION_ROADMAP.md` — revised milestones and M1 acceptance criteria/proof commands.
- `REQUIREMENTS_TRACEABILITY.md` — full preserved requirements matrix.
- `FEATURE_STATUS.md` — current planning-only status register.

## Required architecture documents

- `MODULE_DEPENDENCIES.md`
- `GRAPHICS_BACKENDS.md`
- `PHYSICS_ARCHITECTURE.md`
- `ALGORITHM_SELECTION.md`
- `BUILD_MATRIX.md`
- `TEST_MATRIX.md`
- `LANGUAGE_BINDINGS.md`
- `EXPORT_GUIDE.md`
- `DEPENDENCY_MANIFEST.md` — policy and inventory. Machine-readable inventory/lock are under `dependencies/`.
- `RISK_REGISTER.md`

## ADRs

See `adr/`. Updated decisions cover backend separation, physics sequencing, API/ABI, monolithic SDK packaging, dependency pinning, algorithm policy and export/migration/signing.

## Planning boundary

No engine source or implementation stubs are included. Third-party candidate revisions are not represented as tested until an actual build/test qualification is performed. The lock policy is defined; exact immutable revision/hash entries must be frozen and validated before source integration in M1.
