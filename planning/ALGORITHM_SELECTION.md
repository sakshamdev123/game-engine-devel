# Algorithm Selection and Benchmark Policy (Phase 0.1)

## 1. Separate three decisions

MEngine must not mix three different decisions:

1. **Problem/workload classification:** what kind of input/distribution is present (uniform particles, sparse dynamic rigid bodies, coherent motion, static geometry, dense crowd, etc.).
2. **Algorithm family:** choose among algorithms that solve the same problem with the same required semantics.
3. **Quality/performance policy:** choose validated precision, tolerance, iteration, sample, memory and latency budgets within the selected family.

Workload-driven family selection is not a quality slider. For example, a spatial hash can be the right family for a uniform particle workload and a dynamic AABB tree for varied moving objects. Quality mode does not necessarily mean switching to a different family.

## 2. Modes

- `Quality`: improve accuracy/visual fidelity/stability through justified higher budgets or higher-order approximations.
- `Balanced`: default selected from measured trade-offs on representative workloads.
- `Performance`: reduce computational and memory cost while preserving invariants and documented tolerances.
- `Automatic`: workload/hardware/capability selection at stable initialization or reconfiguration boundaries; emit the selected policy and reason.

Expose a subsystem-specific `qualityPerformanceBias` only where monotonic tuning is meaningful. Some algorithms have discrete choices and no meaningful continuous slider. Never weaken file integrity, collision invariants, packet validation, resource lifetime or security checks.

## 3. Equivalent-problem comparison register

| Problem | Comparable alternatives | Workload selection factors | Quality/performance knobs | Complexity/memory/stability notes |
|---|---|---|---|---|
| Dynamic broadphase candidates | Dynamic AABB tree vs sweep-and-prune vs spatial hash | Object size variance, motion coherence, density, static/dynamic ratio | update budget, fat-AABB margin, grid cell size | Tree typically logarithmic queries; SAP sort/sweep often benefits coherence; hash expected near-linear for uniform cells but worst-case buckets degrade. Compare same broadphase output correctness |
| Convex collision detection | SAT vs GJK(+EPA) for supported convex shape domain | Shape type, dimensionality, degeneracy frequency | tolerances, support mapping iterations, fallback policy | SAT axes cost depends on features; GJK iterative and may need EPA/fallback; compare equivalent convex inputs and penetration/contact output |
| Rigid contact solver | Sequential impulse/PGS vs TGS/other Gauss-Seidel variants where equations match | Contact graph, stack depth, joint count, timestep/substeps | solver iterations, warm-starting, slop, substeps | Compare same constraints/scenes; report convergence, energy/penetration and time, not just FPS |
| Spatial nearest-neighbour query | Uniform grid/hash vs k-d tree vs BVH | Dimensionality, update frequency, point distribution, query radius | leaf size, cell size, rebuild cadence | k-d tree balanced query behavior but dynamic updates costly; grid strong on uniform data; BVH handles varied geometry |
| Navigation on grids | A* vs Dijkstra vs JPS (uniform-cost grid constraints) | Grid size, obstacle density, heuristic validity, query count | heuristic/tie-breaking, expansion budget | Dijkstra no heuristic; A* optimal with admissible heuristic; JPS pruning assumptions restrict applicability |
| Navigation with changing graphs | D* Lite vs rerun A*/incremental method | Frequency/locality of changes, route reuse | repair budget, consistency tolerance | Compare same graph update/query sequences; memory includes search state |
| Texture atlas packing | MaxRects vs Skyline vs Guillotine | Rectangle distribution, rotation allowed, online/offline packing | heuristic, candidate search budget | NP-hard exact packing; report area utilization, fragmentation and packing time on same corpus |
| Animation interpolation | Linear vs Hermite/Catmull-Rom for appropriate scalar/vector tracks | Track type, sample sparsity, continuity constraints | tangent limits, sampling rate | Not interchangeable where curve boundary/derivative requirements differ; quaternion paths use Slerp/Squad, not vector interpolation |
| Skeletal skinning | Linear blend vs dual quaternion | Deformation type, rig quality, scale/shear presence | precision and bone influence count | Dual quaternion handles rotation blending better but has restrictions; benchmark identical poses and deformation error |
| IK chain solving | CCD vs FABRIK vs damped least squares | Chain length, constraints, singularity and target update rate | iterations, damping, error tolerance | Compare same rig constraints; Jacobian methods solve broader constraints but cost more and require robust conditioning |
| Audio resampling | Linear vs cubic vs windowed sinc | Quality target, ratio variation, channels | filter length, oversampling, CPU budget | Evaluate passband/stopband error and latency; quality modes are meaningful here |
| Reverberation | Schroeder vs FDN vs convolution | Room model, impulse response availability, channel count | tap/filter count, IR length, partition size | Convolution fidelity depends on IR and cost; FDN/Schroeder are algorithmically different room models, not universally equivalent outputs |
| Fluid simulation | WCSPH vs PBF vs FLIP/APIC within stated fluid model | Particle/cell count, incompressibility target, scene scale | substeps, iterations, grid resolution | Different formulations and error properties; compare only same physical scenario and evaluation metrics |

## 4. Problems where three alternatives must not be forced

- Semi-implicit Euler is the initial rigid-body integrator; RK4 is not a directly equivalent superior method for discontinuous collision impulses.
- BVH, octree and spatial hash may solve different spatial query/workload needs; they are benchmarked on identical supported query semantics, not declared universally substitutable.
- MSAA, FXAA and TAA solve different stages/sources of aliasing and have different temporal/history requirements; evaluate image quality/cost per scenario, not as identical algorithms.
- Shadow mapping variants differ in filtering and softness; compare same light/resolution/scene/quality target.
- AI FSM, behavior trees, utility AI and GOAP are decision models with distinct authoring semantics; select by use case, not speed-only ranking.
- Interpolation algorithms are track-type dependent; no forced three-mode API.

## 5. Benchmark protocol

1. Specify equivalent problem inputs, semantics, precision and correctness tolerances.
2. Use seeded deterministic data and realistic production-like corpus.
3. Warm up; report build type, compiler, CPU/GPU, driver, OS, dependency revisions and configuration.
4. Measure mean, median, standard deviation and P95/P99/worst when meaningful; include memory and allocation counts.
5. Record output error/quality, convergence, numerical drift or visual metric as applicable.
6. Test small, typical, large and adversarial cases; note asymptotic and pathological behavior.
7. Repeat across GCC and Clang and at least one additional hardware class for performance claims.
8. Store raw output and benchmark harness revision. Do not publish a winner from a single microbenchmark.
9. Defaults remain provisional until benchmark evidence reviewed and documented.

## 6. Complexity and limitations

The complexity of algorithms depends on data structure, distribution and implementation. A table's asymptotic label is not a performance guarantee. Memory includes index structures, caches, temporary buffers, history and GPU mirrors. Numerical stability must be assessed separately from computational speed.

## 7. Automatic selection policy

Automatic selection may use: capabilities, stable workload summary, object count, distribution variance, update rate, memory budget and prior measured timings. Hysteresis and minimum dwell time prevent oscillation. Automatic choices are logged with decision metadata. It must never select unsupported features or change simulation authority/replication semantics.

## 8. Full retained algorithm catalogue

The following catalogue retains the algorithm families requested in the original engine specification. Entries are candidates, not a claim that every method is already implemented or directly interchangeable. Complexity is expressed in terms of relevant input size and is only a guide; actual cost depends on scene distribution, hardware and implementation.

### 8.1 2D rendering and spatial workloads

| Algorithm / strategy | Purpose and applicable workload | Cost and memory characteristics | Quality/stability and limitations | Parallel execution / benchmark |
|---|---|---|---|---|
| Painter/depth/order sorting | Preserve transparent and explicit layer order | Usually `O(N log N)` comparison sort; `O(N)` order buffer | Correctness depends on stable tie-breaking and blend order; transparent objects cannot be freely reordered | CPU sort; benchmark sprites/frame and sort churn |
| Texture/material batching | Reduce state changes/draw submissions | `O(N)` grouping after ordering; batch key and command memory `O(N)` worst-case | Only compatible blend, texture and shader state can merge; preserve ordering constraints | CPU preparation + GPU submission; measure draw calls, CPU submit time, overdraw |
| Instanced rendering | Many copies of same geometry/material | Per-instance upload `O(N)`; compact instance buffer | Limited when each object needs unique pipeline/material state | GPU vertex/instance execution; measure upload bytes and GPU time |
| MaxRects atlas packing | Offline texture atlas packing | Heuristic search commonly quadratic-ish or worse in rectangle count, depends on variant; stores free/used rectangles | Often strong area utilisation; more CPU and fragmentation bookkeeping | Host CPU; benchmark utilisation, waste, packing time and deterministic output |
| Skyline packing | Atlas packing with skyline frontier | Common heuristics roughly `O(N^2)` worst-case; frontier storage near `O(N)` | Fast and simple for many sprite sets; quality depends on sort/rotation heuristics | Host CPU; same corpus as MaxRects/Guillotine |
| Guillotine packing | Atlas packing by recursive rectangular splits | Heuristic candidate search depends on free-list size; free-rectangle memory can grow with splits | Simple; may fragment depending on split/merge policy | Host CPU; compare same rectangle corpus and rotations |
| Chunk-based tilemap culling | Avoid visiting off-camera tiles | `O(C_visible + T_visible)` with chunk index; memory for chunk metadata | Efficient for large mostly static tilemaps; chunk size controls false positives | CPU jobs per chunk; measure visible tile ratio and draw batches |
| Spatial hashing | 2D broad spatial lookup for uniform object distributions | Expected near-linear insert/query at good cell size; bucket memory proportional to occupancy | Degenerates with crowded cells or poor cell size; broadphase only, not exact collision | Parallel cell insertion needs deterministic conflict policy; benchmark skewed/uniform distributions |
| Quadtree | 2D point/AABB/visibility queries with clustered or sparse distributions | Typical logarithmic traversal under balanced distributions; node memory can exceed payload | Worst-case degeneration and update cost; not inherently better than a grid | Parallel read queries after build; benchmark update/query mix |
| Shadow polygon generation | Convert occluder edges into light-space shadow geometry | Cost depends on occluder edge count and clipping; geometry/edge buffers scale with scene edges | Requires robust degeneracy and winding handling; polygon count can explode | CPU geometry generation or GPU compute where supported; compare edge counts and pixel error |
| Visibility polygon | Compute visible angular region from a point among segments | Common sweep approaches `O((V+E) log E)`; output `O(V)` | Sensitive to coincident/degenerate segments and precision | CPU sweep; benchmark segment distribution and robustness |
| CPU particles | Update small/simple particle systems or CPU-only targets | `O(P)` per step; state memory `O(P)` | Easy CPU integration and deterministic testing; CPU cost grows linearly | SIMD/jobs; benchmark particle count and cache misses |
| GPU particles | Large independent particle populations | `O(P)` GPU work; state/indirect buffers on GPU | High throughput but readback and deterministic ordering are expensive; WebGL2 lacks compute shader path | Compute backend only; WebGL2 uses CPU/vertex alternatives; measure dispatch and bandwidth |

### 8.2 3D rendering, visibility and quality

| Algorithm / strategy | Purpose | Cost and memory characteristics | Quality/stability and limitations | Parallel execution / benchmark |
|---|---|---|---|---|
| Forward rendering | Shade geometry and lights in forward passes | Fragment work grows with visible fragments and lights affecting them | Simple MSAA/transparency path; many lights can be expensive | GPU raster/fragment; measure overdraw, lights/pixel and GPU time |
| Deferred rendering | Store material/geometry attributes then light visible pixels | G-buffer memory scales with resolution and attachment formats; lighting work per pixel/light | Efficient for many opaque lights; transparency/MSAA and bandwidth are harder | GPU; compare same light/material scene and G-buffer bandwidth |
| Forward+ | Tile/screen-space light culling before forward shading | Light-list build + per-pixel/fragment local lights; tile/list memory | Preserves forward advantages, complexity in culling and overflow handling | Compute where available; fallback CPU/fragment path by backend |
| Clustered rendering | Assign lights to 3D frustum clusters | Cluster list memory scales with cluster count and light overlaps | Better depth separation for complex scenes; tuning and overflow needed | GPU compute; not WebGL2 baseline; measure list lengths and shading cost |
| Cook-Torrance BRDF | Physically based microfacet shading | Per-light BRDF evaluation cost; material parameter storage | Quality depends on energy-conserving implementation and parameter calibration | GPU fragment/compute; validate reference material spheres and energy behavior |
| GGX distribution | Microfacet normal distribution | Constant per-fragment math | Widely useful roughness response; numerical care at extreme roughness | GPU; compare reference plots and temporal stability |
| Smith masking-shadowing | Microfacet masking/shadowing | Constant per-fragment math | Correlated/uncorrelated variants differ visually; must pair with chosen BRDF | GPU; compare BRDF reference integration |
| Schlick Fresnel | Approximate angular reflectance | Constant per-fragment math | Approximation, especially material/index-dependent; expose principled material inputs | GPU; compare exact Fresnel reference over supported materials |
| BVH | Accelerate ray, mesh and spatial queries | Build typically `O(N log N)`; traversal workload-dependent; node memory `O(N)` | Build/update strategy affects quality; refit can degrade over time | CPU/GPU build/query; measure build cost, traversal nodes and memory |
| Octree | Partition 3D space for spatial queries/streaming | Node count depends on occupancy/depth; `O(N)` worst memory | Useful for spatially bounded data; duplicates/large objects complicate insertion | Parallel read queries; benchmark sparse/dense worlds |
| Frustum culling | Reject off-camera bounds | `O(N)` without hierarchy; hierarchical traversal prunes groups | Conservative bounds avoid false negatives; false positives cost draws | CPU jobs or GPU; measure tested/rejected objects |
| Hi-Z occlusion culling | Use hierarchical depth to reject occluded objects | Depth pyramid memory proportional to resolution; build + query cost | Temporal stability and conservative bounds matter; can incorrectly pop if stale | GPU compute/queries where supported; compare false cull rate and saved shading |
| GPU occlusion queries | Ask GPU visibility for object bounds | Query objects and synchronization/readback cost | Blocking readback defeats purpose; use delayed results and conservative policy | GPU asynchronous query; benchmark stalls and query latency |
| Shadow mapping | Render depth from light view | One or more depth maps; cost scales with shadow casters and map resolution | Aliasing/bias artifacts; baseline dynamic shadow technique | GPU; compare shadow error, map memory and passes |
| Cascaded shadow maps | Partition directional-light depth range | Multiple depth maps and split/cull work | Better near-camera resolution; split instability and transition seams | GPU; measure cascade utilization and shimmer |
| PCF | Filter shadow compare samples | Cost grows with sample count | Softens aliasing but blurs and may band | GPU; compare sample counts and penumbra approximation |
| PCSS | Estimate blocker and variable penumbra | More samples and blocker search | Approximate soft shadows; noisy/expensive at wide kernels | GPU; compare reference soft-shadow scenes |
| VSM | Store depth moments and filter | Extra moment textures; filterable | Light bleeding and precision issues | GPU; compare bleeding and blur bandwidth |
| SSAO | Screen-space ambient occlusion | Sample count × pixel count; sample/kernel resources | Approximate, screen-space only; noise/banding possible | GPU; compare contact shading and temporal noise |
| GTAO | Higher-quality horizon-based ambient occlusion | More complex per-pixel sampling/integration | Better directional/contact approximation; still screen-space | GPU; compare reference occlusion, temporal stability and GPU ms |
| SSR | Screen-space ray/reflection tracing | Per-pixel march cost and history/buffer memory | Cannot reflect off-screen/hidden geometry; disocclusion artifacts | GPU; compare hit rate, quality and ray steps |
| Light probes | Baked/probe-based indirect lighting | Probe storage/update/interpolation | Stable and broadly portable; limited dynamic GI fidelity | CPU bake + GPU sample; measure probe count and interpolation error |
| Baked GI | Precompute indirect light/lightmaps | Bake-time CPU/GPU and lightmap memory | Efficient runtime but static lighting/update limitations | Offline parallel bake; measure bake time, lightmap quality and memory |
| Voxel Cone Tracing | Approximate GI via voxelized scene | Voxel memory grows rapidly with resolution/levels | Approximate, memory-heavy, voxel leakage/aliasing | GPU compute/raster; optional high-end path only |
| DDGI | Dynamic diffuse GI probe volumes | Probe irradiance/distance data and update cost | Higher dynamic quality; ray tracing/probe update requirements | GPU ray query/tracing where supported; fallback to probes/baked GI |
| Quadric Error Metrics (QEM) | Mesh simplification | Heap/edge-collapse work often superlinear; mesh/heap memory `O(V+E)` | Error metric approximation; preserve boundaries/material seams with constraints | Host CPU; GPU parallel research only; compare geometric error and silhouette |
| Screen-space geometric error | Select LOD by projected error | Per-instance projected metric; hierarchy metadata | Camera-dependent and requires calibrated thresholds | CPU/GPU culling; measure pop rate and triangle count |
| MSAA | Coverage anti-aliasing | Multisample color/depth memory and resolve bandwidth | Strong geometry-edge quality; not all shader/texture aliasing | GPU hardware; compare image quality and memory |
| FXAA | Post-process edge smoothing | Low additional buffer/sample cost | Fast but may blur fine detail | GPU post-process; compare edge metric and blur |
| TAA | Temporal accumulation/reprojection | History buffers and motion-vector dependency | High quality when stable; ghosting/shimmer if vectors/reprojection fail | GPU; compare temporal artifact scenes and history memory |

### 8.3 Physics algorithms

| Family | Alternatives retained | Cost, memory and numerical considerations | Applicability and limits | Benchmark evidence |
|---|---|---|---|---|
| Broadphase | Dynamic AABB tree; Sweep and Prune; Uniform Spatial Hash | Tree node memory and rotations; SAP sorted lists; hash bucket/cell memory and collision density | Select by object distribution, size variance and temporal coherence; same candidate-pair semantics required | Candidate-pair recall, update/query time, worst bucket/list, memory |
| Narrowphase primitives | Analytical circle/sphere/box/capsule tests | Constant work for fixed primitives, low memory | Exact specialized tests; shape-domain restricted | Analytic truth fixtures, degenerate cases, throughput |
| Convex collision | SAT; GJK; EPA after GJK | SAT axes depend on features; GJK/EPA iterative scratch storage; degeneracy handling | Compare on same convex shape pairs; EPA is not a general standalone collision detector | Separation/penetration/contact normal error, convergence and time |
| Triangle mesh | BVH hierarchy + triangle tests | Build/refit cost and node memory; query depends on traversal | Suitable for static/kinematic meshes; dynamic concave bodies need a dedicated approach | Ray/contact correctness, traversal counts and memory |
| Rigid solver | Sequential Impulse; Projected Gauss-Seidel; Temporal Gauss-Seidel; Nonlinear Gauss-Seidel | Iteration cost `O(iterations × constraints)` plus island setup; warm-start cache memory; convergence and bias stability matter | Compare formulations only for same constraint equations/scenarios; TGS changes temporal treatment, not merely a faster switch | Penetration, stack drift, energy, convergence, runtime P95 |
| Integration | Explicit Euler; Semi-Implicit Euler; Velocity Verlet; Runge-Kutta methods | Usually `O(bodies)` per step; method-dependent force evaluations/state | Semi-implicit is initial rigid-body choice; RK is not automatically valid for discontinuous contact impulses | Energy/drift/timestep convergence on smooth-force tests and collision scenarios |
| CCD | Swept shapes/time-of-impact; speculative contacts | Extra candidate/TOI work and iteration budget | Needed for fast bodies; false positives/performance cost possible | Fast thin-wall scenarios, misses and false positives |
| Cloth/soft body | Mass-Spring; PBD; XPBD; FEM | Particle/element count; graph/solver storage; stiffness and conditioning | PBD robust and art-directable; XPBD adds compliance treatment; FEM more physically expressive/costly | Stretch/bend error, stability, energy, iterations and memory |
| Fluids | WCSPH; PBF; FLIP; APIC | Particle neighbor queries or grid memory; substeps/pressure iterations | Distinct formulations; do not compare as equivalent without matching compressibility/viscosity/volume metrics | Density error, divergence, mass conservation, surface quality, time/memory |
| Buoyancy | Analytic volume/submerged-surface approximation; sampled buoyancy | Sampling cost vs geometric calculation | Accuracy depends on shape and fluid surface model | Force/torque error against analytic objects |
| Vehicles | Constraint-based wheel/suspension model and validated tire-force models | Per-wheel contact/suspension/force cost | Must specify tire model and terrain interaction; no universal one-size algorithm | Lap stability, traction, suspension response and CPU cost |

### 8.4 Animation algorithms

| Algorithm | Use | Cost/memory/quality/limitation | Benchmark |
|---|---|---|---|
| Linear interpolation (Lerp) | Basic scalar/vector key tracks | Constant work; simplest; velocity discontinuity at keys | Error against authored curve and pose evaluation cost |
| Hermite interpolation | Curves with supplied tangents | Constant work; tangent quality controls overshoot | Continuity and overshoot tests |
| Catmull-Rom | Smooth path/track through samples | Constant work; may overshoot and requires neighboring keys | Path deviation, endpoint behavior |
| Slerp | Quaternion shortest-path interpolation | Trigonometric cost; stable for unit quaternions with edge handling | Angular error and performance vs normalized lerp |
| Matrix skinning | Linear blend skinning | Per-vertex weighted matrix transforms; common GPU path | Pose throughput and deformation artefacts |
| Dual Quaternion skinning | Rotation/translation-preserving blend | More per-vertex math/normalization; scale/shear need special handling | Twist-collapse comparison, cost and supported transform limits |
| CCD IK | Iterative bone rotations | Roughly iterations × chain length; simple but may converge slowly/local minima | Target error, limits, iterations and jitter |
| FABRIK | Position-based chain solving | Iterations × bones; fast convergence on many chains; constraints need handling | Error, constraint violations and runtime |
| Jacobian IK / Damped Least Squares | Solve constrained end-effector motion | Matrix solve grows with DOF; numerical conditioning and damping matter | Singularity behavior, error, stability and CPU cost |

### 8.5 Navigation algorithms

| Algorithm | Appropriate workload | Cost/memory/quality/limitations | Benchmark |
|---|---|---|---|
| A* | General weighted graph/grid with admissible heuristic | Usually expands subset; worst case comparable to Dijkstra; stores frontier/visited | Optimality, nodes expanded, memory, path cost |
| Dijkstra | Nonnegative weighted graph without useful heuristic or all-distance queries | `O((V+E) log V)` with heap; `O(V+E)` graph/search memory | Path correctness and expansion count |
| Jump Point Search | Uniform-cost grid with supported movement rules | Prunes symmetric expansions; assumptions restrict graph/cost model | Compare only equivalent grid topology; optimality and expansions |
| HPA* | Large mostly static grid maps | Preprocessing/cluster graph memory; query reduces search | Preprocess cost, path stretch and query latency |
| D* Lite | Repeated planning under local graph changes | Incremental state memory; update cost depends on change propagation | Replan latency and path optimality under same change stream |
| Funnel algorithm | Smooth path through navmesh portals | Linear in portal sequence length | Path length, corner behavior and degenerate portal tests |
| Dynamic navmesh updates | Moving/destroyed geometry | Rebuild/refit work depends on affected tiles/polygons; temporary memory needed | Update latency, topology validity and path continuity |
| RVO / ORCA | Local crowd velocity selection | Per-agent neighbor search plus linear constraints; crowd density dominates | Collision rate, speed deviation, throughput and neighbor count |

### 8.6 Audio algorithms

| Algorithm | Purpose | Cost/memory/quality | Limitations and benchmark |
|---|---|---|---|
| Linear interpolation | Low-cost sample-rate conversion | Very low CPU, weak high-frequency response | Measure passband/aliasing and latency |
| Cubic interpolation | Higher-quality resampling | More taps/math than linear | Compare frequency response and CPU per channel |
| Sinc/windowed-sinc | High-quality resampling | Tap count × channels; filter history memory | Best spectral quality among these candidates, higher latency/cost; measure passband/stopband |
| Schroeder reverb | Algorithmic reverberation | Comb/all-pass delay memory; low/moderate cost | Can sound metallic/non-diffuse; compare decay/density metrics |
| Feedback Delay Network (FDN) | More diffuse algorithmic reverb | Delay-line memory and matrix mixing cost | Stability/energy preservation depend on matrix/filter design; benchmark CPU and RT60 response |
| Convolution reverb | Apply measured/selected impulse response | Cost scales with IR length/channels; partitioned convolution/history memory | High fidelity to IR; higher memory/CPU/latency; compare impulse output and callback deadline |

### 8.7 AI and networking strategies

| Domain | Retained algorithms/approaches | Correct comparison boundary | Metrics |
|---|---|---|---|
| AI decision model | FSM, Behaviour Trees, Utility AI, GOAP | Compare suitability/authoring semantics on same task, not raw speed as if identical | Decision quality, determinism, authoring complexity, memory and execution time |
| AI spatial query | Uniform grid/hash, k-d tree, BVH | Same query semantics and object distributions | Query latency, update cost, memory, exactness |
| Replication | Snapshot interpolation, dead reckoning, delta encoding | Same network state, bandwidth and latency profile | Bandwidth, visual error, CPU and memory |
| Prediction | Client-side prediction + server reconciliation | Same authoritative simulation/input delay/loss profile | Correction magnitude, convergence, latency and cheating surface |
| Reliability | Sequence/acknowledgements, selective ACK, retransmission | Same loss/reorder model and reliability requirement | Delivery probability, overhead, head-of-line blocking and latency |
| Rollback/lockstep | Input buffering, rollback replay, deterministic lockstep where possible | Same game determinism and player latency model | Rollback depth, correction rate, CPU, bandwidth and desync rate |

## 9. Defaults and approval status

All initial defaults are provisional. M1 does not benchmark all of these algorithms. Each family becomes eligible for default selection only after the milestone that implements it supplies correctness tests and representative benchmark evidence. The final default table must link to raw benchmark artifacts and hardware/compiler details. The balanced default is not automatically the middle row of an alternatives table.
