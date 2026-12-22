# ADR-019: Versioned export manifest, migration and signing separation

**Status:** Proposed — Phase 0.1  
**Date:** 2026-12-21

## Decision

Every export carries runtime/API/plugin/asset/scene/shader/project schema versions, target/backend requirements, relative dependency manifest, hashes and third-party notices. Migrations operate transactionally on staged copies. Plugin compatibility is validated before runtime startup. Android release signing uses protected CI/service keys; APK uses apksigner, AAB is signed through Gradle/jarsigner workflow. Browser pthread builds are separate and require COOP/COEP cross-origin isolation.

## Consequences

Compile success alone is not export acceptance. The export report distinguishes compilation, packaging, signature validation and actual target runtime smoke test.
