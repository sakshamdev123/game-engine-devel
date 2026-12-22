# ADR-008: Custom MEngine physics APIs with staged 2D then 3D implementation

**Status:** Proposed — Phase 0.1 revision  
**Date:** 2026-12-21

## Context

The engine requires custom, coherent public APIs and both 2D/3D physics. Implementing all advanced physics before a usable game slice would delay the library and editor. External physics libraries can provide useful comparison baselines but must not define the MEngine public API.

## Decision

MEngine owns physics API, handles, shapes, body components, events, filters, queries, serialization and configuration. Implement 2D rigid-body physics first (M4), then 3D rigid-body physics (M6). Constraints and advanced character movement follow; cloth, soft bodies, fluids, vehicles, ragdolls, buoyancy and destruction are later extensions. Optional Box2D/Jolt adapters are isolated under a test/reference adapter module and disabled in shipping defaults.

## Consequences

A playable 2D game can ship before 3D physics or advanced simulation. Physics2D and Physics3D are independent feature statuses and solver pipelines. MEngine remains free to evolve its internals without exposing third-party ABI.
