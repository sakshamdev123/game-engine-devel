# ADR-016: Separate workload algorithm selection from quality/performance policy

**Status:** Proposed — Phase 0.1 revision  
**Date:** 2026-12-21

## Context

Algorithm families may address different workload assumptions or even different semantics. A three-column Quality/Balanced/Performance table can misleadingly compare unlike algorithms. A quality slider should not dictate a broadphase family independently of workload.

## Decision

Use separate stages: classify workload and capabilities; select a semantically compatible algorithm family; apply `Quality`, `Balanced`, `Performance` or `Automatic` budgets/parameters within the selected family. Compare only alternatives with equivalent problem definitions and correctness requirements. Do not force alternatives where none are meaningful.

`Automatic` acts at initialization/reconfiguration boundaries with hysteresis and diagnostic reason codes. Security, serialization integrity, packet validation, collision invariants and resource lifetime are never weakened by quality settings.

## Consequences

Benchmarks record workload and correctness/quality metrics in addition to time and memory. Defaults remain provisional until evidence is reviewed. Some subsystems expose discrete choices rather than a continuous bias.
