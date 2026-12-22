# ADR-028: Versioned render-graph resources and deterministic dependency compilation

**Status:** Proposed — conformance-audited M2 planning; not accepted for implementation
**Date:** 2026-12-21
**Supersedes:** None. Applies Phase 0.1 Master Architecture §5 and `MODULE_DEPENDENCIES.md` rendergraph ownership.

## Context

The rendering foundation needs explicit pass ordering, resource dependencies, state transitions and transient lifetime analysis. Inferring resource use from arbitrary callbacks is unreliable. Pure insertion-order execution misses hazards, while mutable unversioned resources hide writers and read-before-write defects.

## Decision proposed

1. A graph declares named passes, imported/transient resources, initial/final states, access intents, subresource ranges, queue intent and execution callbacks.
2. Each graph resource has immutable logical versions. Every write names exactly one predecessor version and produces exactly one new version. A writer cannot silently target a version with another writer.
3. Multiple readers may consume the same version. All consumers are tracked; a later destructive write to reused physical storage must not overtake those readers.
4. `Load` preserves/reads fully initialized predecessor contents for the declared range and creates a RAW dependency. `Clear` initializes the new version over its declared range without reading predecessor content. `DontCare` discards predecessor contents for the declared range and the pass must fully define that range before a later read.
5. A transient resource begins undefined; initialization is tracked at normalized subresource/byte-range granularity. A partial write initializes only its declared range, and a read is invalid unless every requested portion is initialized. An imported resource starts at its explicitly declared external initial state and initialized ranges.
6. `Store` makes the produced version consumable. `StoreOp::DontCare` makes the version undefined after the pass; later reads/presentation are rejected.
7. Build RAW edges from producer to all consumers, WAR edges from all prior-version consumers to a later destructive writer when physical storage is reused, and WAW edges between ordered overlapping writes. Explicit edges express external side-effect/presentation order not inferable from resources.
8. Normalize range declarations by texture aspect/mip/layer or buffer byte interval. Disjoint ranges do not generate false hazards. Partial overlapping ranges that cannot be normalized safely are conservatively rejected in the first compiler. Conflicting read/write use within one pass is rejected unless explicitly defined by a tested backend contract.
9. Two writers for one output version, ambiguous lineage, unordered overlapping writes or conflicting access are compile errors. A later write must be explicitly chained to the intended predecessor.
10. External side-effect passes are declared non-cullable and can declare dependencies. Presentation is an explicit terminal consumer of a particular imported swapchain image/version and requires the final `Present` state.
11. Deterministic topological sorting uses declaration index only as a tie-breaker among otherwise independent nodes. It may not conceal missing dependency edges. Cycles emit named pass/resource/version paths.
12. Compute first/last graph uses after ordering. Transient allocation reuse may pool compatible non-overlapping lifetimes. Physical memory aliasing remains disabled by default; enabling it requires proof of memory size, alignment, memory type, format/tiling, usage, sample count, create flags and lifetime non-overlap. Imported/persistent resources are never aliased.
13. The compiled graph records pass order, resource versions, state/barrier transitions, allocation/lifetime records, queue dependencies and deterministic diagnostics. DOT and JSON exports are normative debug artifacts.
14. Graph callbacks receive an RHI command context. Native backend commands require the separately scoped native interop extension and explicit state/synchronization revalidation.

## Affected Phase 0.1 requirements and decisions

- Master Architecture §5.2 and §14.
- Requirements inventory row “RHI” and rendering rows “Rendering 2D”/“Rendering 3D”.
- `MODULE_DEPENDENCIES.md` `rendering/rendergraph` row and RHI → graph → renderer DAG.
- ADR-003 (backend-specific state mapping), ADR-007 (resource ownership) and ADR-015 (thread ownership).

## Alternatives considered

- Infer dependencies from callbacks: rejected because arbitrary C++ callbacks do not provide inspectable resource read/write declarations.
- Insertion order only: rejected because hazards, invalid access and transient lifetimes cannot be validated.
- Mutable resources without logical versions: rejected because multiple writers/read-before-write ambiguity is hidden.
- Full compiler SSA/reflection framework in the first graph compiler: deferred as disproportionate; explicit resource versions and subresource ranges are sufficient for M2.
- Mandatory physical aliasing on first use: rejected because backend allocation requirements and lifetime proof differ.
- Speculative async multi-queue schedule in first executor: rejected; single graphics queue first, optional transfer only after complete capability and synchronization proof.

## Compatibility consequences

- CPU-only graph compilation is possible without Vulkan headers or GPU runtime.
- Graph API remains backend-neutral; Vulkan layouts/stages/access masks remain backend-private.
- First Vulkan executor is single graphics queue and maps graph state to Vulkan 1.1 barriers/render passes.
- Future backends may reject unsupported resource-state/access combinations instead of emulating them incorrectly.
- M1 direct renderer remains independent until graph-backed rendering reaches parity.

## Test and migration implications

- CPU tests/property tests cover version lineage, multiple readers, chained writes, RAW/WAR/WAW, read-before-write including partial-range initialization, clear/load/discard, imported validity, buffer/image range overlap, side effects, present dependencies, cycles, deterministic order and lifetimes.
- CPU tests verify conservative aliasing decisions; physical aliasing stays off by default.
- Vulkan tests validate transitions/barriers for upload→vertex/index, transfer→sample, color/depth write→read, write-after-write and present.
- Graph-backed triangle, 2D and 3D tests are run on software Vulkan separately from physical Intel acceptance.

## M2 constraints

Initial graph execution is deterministic on one graphics queue. No async transfer schedule is required for first acceptance. Vulkan 1.1 `vkCmdPipelineBarrier` is normative; synchronization2 and dynamic rendering are not required. This ADR remains a proposal and authorizes no source implementation.
