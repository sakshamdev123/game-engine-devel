# ADR-005: Sparse-set ECS first

**Status:** Proposed  
**Decision:** Begin with a project-owned sparse-set ECS, stable generational entity handles, deferred structural mutation, and a GameObject façade. Benchmark EnTT and Flecs; add chunk/archetype storage only if MEngine workloads demonstrate a clear need.

**Alternatives:** Adopt EnTT (mature sparse set, reduced implementation effort); adopt Flecs (archetype/table query strengths); custom archetype from day one (higher complexity and migration risk).

**Consequences:** MEngine owns ECS correctness, query semantics and tooling integration. Benchmarks must cover single-component iteration, multi-component joins, create/destroy, component churn, serialization and memory.
