# MEngine Feature Status (Phase 0.1 Baseline)

**Status:** Planning only. No engine implementation has started. All requirements remain retained.

Allowed implementation states: `Not started`, `Planned`, `In development`, `Implemented`, `Tested`, `Benchmarked`, `Documented`. Keep separate columns for evidence; a state never substitutes for evidence. Platform states: `not built`, `compiled`, `linked`, `packaged`, `runtime-tested`, `hardware-tested`.

| Feature ID / area | Owner module(s) | Planned milestone | Initial status | Required completion evidence |
|---|---|---:|---|---|
| CORE lifecycle, loop, fixed/variable timestep, pause, timers | core/runtime | M1 | Planned | lifecycle unit/integration tests |
| CORE error/result/config/CLI | core | M1 | Planned | propagation and failure tests |
| DIAG structured logging, sinks, rotation, crash reports | diagnostics | M1+ | Planned | concurrent/sink failure tests and logs |
| PLATFORM SDL3 window/display/input lifecycle | platform | M1 | Planned | real window/event runtime evidence |
| RHI Vulkan 1.1 baseline and triangle | rendering/rhi/backend_vulkan | M1 | Planned | validation log, screenshot and cleanup tests |
| SDK monolithic static/shared | build/sdk | M1 | Planned | installed external consumers both link/run |
| RHI desktop GL 4.6 | rendering/backend_opengl | M8 | Planned | GL device runtime and parity tests |
| RHI GLES 3.x | rendering/backend_gles | M9 | Planned | Android runtime/device tests |
| RHI WebGL2 | rendering/backend_webgl2 | M9 | Planned | browser automation and visual test |
| RHI optional WebGPU | rendering/backend_webgpu | M11 | Planned | independent backend/browser tests |
| Shader compile/reflect/cache/hot reload | tools/shaderc/rendering | M2+ | Planned | per-target shader corpus |
| Rendering 2D sprites/tilemaps/lights/particles/text | renderer2d | M2/M4 | Planned | rendered scenes and regressions |
| Rendering 3D meshes/PBR/lights/shadows/culling | renderer3d | M2/M6 | Planned | PBR and performance scenes |
| Physics2D rigid bodies/collision/queries/solver | physics2d | M4 | Planned | analytic/property/stability tests |
| Physics3D rigid bodies/collision/queries/solver | physics3d | M6 | Planned | collision and long-run tests |
| Physics advanced constraints/cloth/soft/fluid/vehicle/ragdoll | physics_extensions | M6/M11 | Planned | individual scenario suites |
| ECS sparse set/GameObject/pools/queries | ecs/objects | M4 | Planned | correctness/scaling tests |
| Scene hierarchy/prefabs/streaming/migrations | scene/serialization | M4+ | Planned | roundtrip/migration/fuzz tests |
| Assets import/registry/hash/cook/stream/hot reload | assets/tools | M4/M7 | Planned | deterministic cook and fuzz tests |
| Animation clips/skeleton/blends/IK/morph/retarget | animation | M6+ | Planned | pose/IK/skin tests |
| Audio playback/mix/spatial/effects/streaming | audio | M4+ | Planned | DSP/latency/device tests |
| Input actions/rebind/gamepad/touch/replay | input/platform | M1/M4+ | Planned | state/action/device tests |
| Game UI retained mode/accessibility/localization | ui_runtime | M4+ | Planned | layout/focus/localization tests |
| Editor docking/project/scene/inspector/assets/undo/play | editor | M5+ | Planned | editor E2E workflows |
| Scripting Lua/C#/etc. lifecycle/debug/reload | scripting/bindings | M10+ | Planned | independent script and lifetime tests |
| AI FSM/BT/Utility/GOAP/perception | ai | M6/M11 | Planned | deterministic scenario tests |
| Navigation grid/navmesh/path/crowd | navigation | M6/M11 | Planned | path quality/perf/regression |
| Networking TCP/UDP/replication/prediction/rollback | networking | M11 | Planned | packet fuzz and network simulation |
| Plugins runtime/editor extensions/versioning/unload | plugins/editor | M5/M11 | Planned | compatibility and unload safety tests |
| Profiling/debug/CPU/GPU/memory/network | profiling/diagnostics | M5/M11 | Planned | overhead and trace correctness |
| CLI/player/headless/project export/package | runtime/applications/tools | M7 | Planned | clean target package launch |
| Linux/Windows/Android/Web targets | platform/build/export | M7-M9 | Planned | separate compile/link/package/runtime evidence |
| C++ and C ABI | api | M1/M3 | Planned | external consumers/ABI tests |
| Python/Rust/C#/Lua/Java/Kotlin/JS/TS bindings | bindings | M10+ | Planned | per-language sample and CI |
| Unit/integration/regression/fuzz/graphics/physics/ABI/export tests | tests/ci | M1+ | Planned | CI reports and coverage |

**Feature traceability:** the preserved full request inventory is `REQUIREMENTS_TRACEABILITY.md` and `requirements/REQUIREMENTS.md`. This status file groups features for project tracking; it does not narrow the requirements.
