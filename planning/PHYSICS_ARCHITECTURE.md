# Physics Architecture (Phase 0.1)

## 1. API ownership

MEngine owns the public physics API, components, shape descriptors, body handles, filters, queries, events, simulation lifecycle and serialization format. Physics adapters are optional implementation/test integrations; game code does not depend on Box2D or Jolt types.

Separate modules:

- `mengine::physics2d`: 2D transforms, bodies, circle/box/capsule/polygon shapes, contacts, triggers, queries and 2D solver.
- `mengine::physics3d`: 3D rigid bodies, convex/primitive/mesh collision, contact manifolds, constraints and 3D solver.
- `physics_extensions`: cloth, soft bodies, fluids, vehicles, ragdolls, buoyancy, destruction and GPU-assisted simulation.

Share only stable common contracts: handles, materials metadata where meaningful, collision event format, debug draw interface, profiling, serialization patterns and math primitives. Do not force 2D and 3D algorithms into a shared abstraction when their mathematics or solver semantics differ.

## 2. Implementation order

| Stage | Deliverable | Explicit scope boundary |
|---|---|---|
| P0 / M1 | No gameplay physics required; SDL/Vulkan triangle slice | Physics interfaces not falsely reported as implemented |
| P1 / M4 | Custom 2D rigid body MVP | Static/dynamic/kinematic bodies, circle/box/capsule/polygon as staged, gravity, forces, contacts, friction/restitution, triggers, raycasts, filtering, fixed-step and stable solver |
| P2 / M6 | Custom 3D rigid-body MVP | Primitive/convex contacts, broadphase, GJK/EPA where needed, manifolds, sequential impulse solver, queries, sleep/wake, debug draw |
| P3 / M6-M8 | Constraints and advanced character motion | Joints, constraints, CCD, character controller, terrain/static mesh handling, ragdoll |
| P4 / M11+ | Advanced simulation | XPBD cloth/soft bodies, SPH/PBF/FLIP/APIC fluid research and implementation, vehicles, buoyancy, destruction, GPU simulation |

Advanced features remain requirements. Their implementation does not block delivery of the initial SDK or 2D engine.

## 3. Physics data and stepping

Physics worlds own stable generational body/shape handles. ECS components are proxies/authoritative descriptors, not direct ownership of solver memory. Commands (create/destroy/force/teleport/filter) are staged and committed at fixed-step boundaries. A physics step snapshots inputs, updates broadphase, generates contacts, solves, integrates, updates sleep state and emits deterministic-order events where practical.

Fixed timestep is required for the normal rigid-body path. Substeps and catch-up limits are configurable. Rendering interpolates snapshots and never mutates authoritative physics transforms. Determinism is scoped and documented: same build/platform/config may support repeatability; bitwise cross-architecture deterministic simulation is not assumed without a dedicated deterministic math/solver profile.

## 4. Collision architecture

### 2D

Analytical circle-circle, circle-polygon and polygon SAT tests where appropriate; AABB broadphase; spatial hash or dynamic tree selection based on workload. Contact manifold generation uses stable feature IDs and warm-start data. Continuous collision is staged for fast bodies.

### 3D

Analytical sphere/box/capsule paths, SAT for suitable polyhedra, GJK distance/intersection for convex pairs, EPA or a robust fallback for penetration, BVH acceleration for static triangle meshes, and broadphase candidate generation. Triangle meshes are static/kinematic only in the first supported policy unless a later dynamic concave solver is explicitly added.

## 5. Solvers and integration

Initial 2D and 3D rigid body solver: sequential impulse / projected Gauss-Seidel with warm starting and configurable iteration count. Compare TGS/other nonlinear formulations only for equivalent constraint models and identical scenario definitions. Semi-implicit Euler is the initial general rigid-body integrator. Runge-Kutta methods are not automatically better for discontinuous contact impulses; they are considered for smooth auxiliary simulations only when appropriate.

Constraint solver choice must be based on stack stability, penetration correction, energy behavior, iteration cost, and worst-case scenario results. XPBD is the first candidate for cloth/soft-body extensions, not a replacement for the rigid-body solver.

## 6. Optional reference adapters

- Box2D adapter: optional 2D conformance/reference path.
- Jolt adapter: optional 3D conformance/reference path.

Adapters live under `engine/physics/adapters/`, are disabled by default in shipping SDK builds, and are compiled only when the exact dependency revision/license/platform allow it. MEngine shapes/body IDs/results are translated through adapter-owned conversion code. Test cases compare scenario-level invariants and tolerances; they do not compare internal solver data structures.

## 7. Public configuration

```cpp
enum class PhysicsQualityMode { Quality, Balanced, Performance, Automatic };

struct Physics2DSettings {
    PhysicsQualityMode mode = PhysicsQualityMode::Balanced;
    float fixedStepSeconds = 1.0f / 60.0f;
    uint32_t velocityIterations = 8;
    uint32_t positionIterations = 3;
    uint32_t maxSubsteps = 4;
    float contactTolerance = 0.005f;
    uint64_t memoryBudgetBytes = 0; // 0 means engine-managed
};
```

3D settings are separate and add broadphase selection, solver policy, CCD and mesh acceleration settings. Quality mode modifies iteration/substep/tolerance budgets only within validated ranges. `Automatic` chooses broadphase by object distribution/count and solver budget by measured constraint/workload characteristics at world creation or controlled adaptation points; it cannot silently change simulation semantics during a contact island.

## 8. Correctness and performance tests

- Analytic pairwise collision fixtures and randomized property tests.
- Contact normal, separation and penetration invariants.
- Resting stack, high-speed impact, friction ramp, restitution, rotating body, sleep/wake and constraint stress scenarios.
- Long-run drift/energy and timestep sensitivity tests.
- Fuzz shape parsing and serialized physics material/body descriptors.
- Differential optional Box2D/Jolt adapters.
- Benchmarks by body count, shape mix, density, moving/static ratio, contact count, joint count and scene distribution; report avg/P95/P99, memory and correctness error.
- Run ASan/UBSan/TSan where meaningful.

## 9. Completion policy

Physics2D and Physics3D receive separate feature statuses. A completed 2D MVP does not imply 3D support. Advanced simulation subfeatures are individually tracked. Public API stability does not imply all algorithms are already implemented.
