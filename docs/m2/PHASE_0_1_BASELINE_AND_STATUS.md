# Phase 0.1 Baseline and M2 Conformance Review Status Addendum

**Addendum date:** 2026-12-21
**Purpose:** Record the state of the original approved architecture and this M2 conformance review without editing any original Phase 0.1 document.

## 1. Original architecture source

The original 53-file Phase 0.1 planning package is preserved at `planning/` in the imported M1 baseline commit:

- M1 baseline commit: `707b95291fe1340bac8e4ec29f560ce520f46d46`
- Accepted annotated tag: `mengine-m1-accepted`
- Tag object: `80fd92add9a965e92a056cea89d72fbea1885925`
- Commit referenced by tag: `707b95291fe1340bac8e4ec29f560ce520f46d46`
- M2 proposal before this conformance correction: `6539dd491f74ec28e3f72c609d0e09275cec47d9`

The first commit is the imported accepted M1 snapshot containing the original Phase 0.1 planning package. It is not represented as earlier pre-import development history.

## 2. Integrity verification

The file `artifacts/m2/phase0_1-sha256-manifest.txt` was checked from the `planning/` directory using `sha256sum -c`: 53 files verified `OK`. The original Phase 0.1 planning documents were not edited by this review.

The accepted M1 archive was re-materialized from the preserved package and its SHA-256 was recomputed:

`be5927b242223422a99b90912afe9d53f4245fe8af5ec9572fe7da6c1ae3ef4e`

This matches the reported accepted archive digest. Its ZIP integrity test also passed. The original archive and the M1 baseline tag are retained.

## 3. Git state at start of review

- Working tree was clean before the review edits.
- `mengine-m1-accepted` was an annotated tag at the original M1 commit and was not moved or rewritten.
- Existing M2 planning commit `6539dd491f74ec28e3f72c609d0e09275cec47d9` was preserved as the parent of the audit correction commit.
- No Git remote is configured. Therefore no remote consistency check or push could be performed; this repository is local-only in the available workspace.

The final review commit is the `HEAD` commit in the included Git repository; resolve its exact ID with `git rev-parse HEAD`. The final package was checked for a clean working tree. The audit record is in `docs/m2/CONFORMANCE_AUDIT.md` and `artifacts/m2/CONFORMANCE_AUDIT.json`.

## 4. M2 proposal review status

The original Phase 0.1 package remains authoritative. The conformance matrix identifies the source section/ADR/roadmap and the exact M2 proposal/increment for each major subsystem. Ambiguities around portable command execution, queue topology, explicit swapchain presentation, graph version/hazard semantics, shader tooling, GPU capability reports, 2D/3D baseline detail, captures and benchmarks are clarified in the M2 documents.

The reviewed ADR-027 through ADR-030 remain `Proposed`; none has been marked Accepted. No approved ADR has been silently superseded or amended.

## 5. M1 acceptance and outstanding qualifications

M1 remains:

`M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`

The separate qualifications remain separate: programmatic Wayland minimize/restore; physical AMD GPU verification; physical NVIDIA GPU verification; and dependency-lock/license qualification. These do not reopen the M1 acceptance decision.

`dependencies/lock.json` remains `NOT_FROZEN`.

## 6. M2 implementation boundary

This audit changes planning documents only. It does not modify M1 source, CMake, tests, M1 acceptance evidence or original Phase 0.1 documents. M2 source implementation has not begun. Explicit user approval is still required for the corrected M2 scope, architecture, acceptance criteria and proposed ADRs.


## 6. Post-audit authorization and implementation status addendum

The text above records the baseline/audit state before M2 authorization. The user explicitly authorized implementation of the corrected M2 plan on 2026-12-22. Increment 1 (portable RHI contracts) has since been implemented and CPU-tested on Debian. The original 53 Phase 0.1 files and M1 acceptance baseline remain unchanged. Current progress and environment-separated evidence are recorded in `M2_IMPLEMENTATION_STATUS.md` and `artifacts/m2/increment-01/`.
