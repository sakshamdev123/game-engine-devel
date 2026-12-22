# ADR-012: Monolithic static/shared SDK products with modular internal targets

**Status:** Proposed — Phase 0.1 revision  
**Date:** 2026-12-21

## Context

Publishing every engine subsystem as a separate static/shared binary from the first release would create a large versioned dependency matrix before there are real independent consumers. The architecture still requires source/CMake modularity and both link modes.

## Decision

Initially produce `mengine_static` and `mengine_shared`, each representing the supported full runtime SDK. Internally retain module-level component/object targets with strict DAG dependencies. Install public headers and imported targets `MEngine::Static` and `MEngine::Shared`. Do not install module-specific binary products at first.

A later split requires a new ADR demonstrating an independent consumer need, stable API boundary, dependency closure, ABI/version policy and measured benefit.

## Consequences

The initial SDK has fewer binary combinations while internal components remain testable and replaceable. Full monolithic library may increase package size for some consumers; optional link-time dead stripping and later product partitioning can address this only after measurements.
