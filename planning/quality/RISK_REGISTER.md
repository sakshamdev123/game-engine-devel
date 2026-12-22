# MEngine Risk Register (Phase 0.1)

| ID | Risk | Severity | Mitigation / decision gate | Evidence required |
|---|---|---|---|---|
| R01 | Overall scope and long-term delivery | Critical | Preserve full traceability; stage vertical slices; publish working release increments | Milestone acceptance and feature status |
| R02 | RHI forced into lowest common denominator | Critical | Separate Vulkan/desktop GL/GLES/WebGL2/WebGPU backends; typed extension APIs | Backend conformance and feature parity report |
| R03 | Vulkan sync/resource lifetime bugs | Critical | Explicit ownership, fences/timeline retirement, validation layers, M1 cleanup tests | Zero relevant validation errors in acceptance scene |
| R04 | Shader translation changes semantics | High | Per-backend shader variants, SPIR-V validation, WGSL independent path, scene regression | Shader corpus and image tests per backend |
| R05 | Device/API version inferred from OS | High | Enumerate loader, API version, driver, extensions and feature structs at runtime | Capability reports from device matrix |
| R06 | Custom physics delays engine usefulness | Critical | 2D rigid body first, 3D later, advanced simulation later; APIs remain stable | Playable 2D game at M4; no advanced dependency in M1/M4 |
| R07 | Physics numerical instability | Critical | Fixed step, contact invariants, analytic fixtures, long-run regression, optional reference adapters | Stability suite and benchmark corpus |
| R08 | Incomparable algorithms falsely ranked | High | Equivalent-semantics benchmark protocol; workload family separate from QoS | Reviewed raw benchmarks and correctness measures |
| R09 | C++ ABI mismatch across compilers | Critical | No cross-toolchain C++ ABI promise; stable versioned C ABI | ABI compatibility docs and independent consumers |
| R10 | Static/shared build macro or symbol errors | High | Separate compile definitions, symbol allowlist, static/shared consumer CI | Installed consumer builds and symbol reports |
| R11 | Premature per-module SDK fragmentation | Medium | Monolithic static/shared product first; require ADR to split | Consumer requirement and dependency-closure analysis |
| R12 | Third-party drift/license/security | Critical | Immutable lock, hashes, SPDX, notices, security review, reproducible host images | Lock audit, license report, SBOM and provenance |
| R13 | Binding lifetime/GC/use-after-free | High | C ABI ownership contract, SafeHandle/Drop/finalizers, stale handle tests | Language-specific lifecycle tests |
| R14 | Embedded Lua bypasses ABI consistency | Medium | Treat Lua as internal engine-hosted bridge; only validated handles; external module via C ABI | Script isolation and reload tests |
| R15 | Scene/asset format migration corrupts projects | Critical | Versioned schemas, staging copy, migration registry, backups, transactional commit | Old-version fixture migration and rollback |
| R16 | Plugin unload with active callbacks/resources | Critical | Quiescence/refcount protocol, reject unload while in use | Stress test with asynchronous callbacks/resources |
| R17 | Android ABI/device fragmentation | High | ARM64 primary, x86_64 secondary, device capability reports and real device tests | API/driver/device matrix |
| R18 | Android signing secrets leak | Critical | CI secret store, release signing separation, key rotation policy | Secret scan and signed package verification |
| R19 | Browser threading fails due missing isolation headers | High | Single-threaded baseline; separate pthread package with COOP/COEP and detection | Real-hosting browser automation |
| R20 | WebGL2 feature gaps | High | Explicit backend parity; CPU/fragment fallbacks or export blockers | Feature requirement validation per project |
| R21 | Host tools accidentally cross-built | High | Independent host and target build trees/presets | CI verifies host executable architecture |
| R22 | Cross-compilation mistaken for runtime support | High | Separate compile/link/package/runtime status fields | Native runner/device/browser smoke tests |
| R23 | Asset/shader/network parser attack surface | Critical | Fuzzing, bounded parsing, sandboxed import process, dependency updates | Fuzz corpus and sanitizer runs |
| R24 | Audio real-time callback stalls | High | Preallocated queues, no blocking/alloc/log; latency stress | Callback timing and allocation instrumentation |
| R25 | Editor scope overwhelms runtime delivery | High | Editor is a later client; panel command API and staged specialized editors | M5 core editor workflow E2E |
| R26 | Reproducible build is invalidated by signing | Medium | Deterministic unsigned package first; signing separate and provenance recorded | Rebuild hash comparison and signature report |
| R27 | Test coverage metric hides untested behavior | Medium | Per-subsystem targets plus invariants, fuzz, E2E and GPU tests | Quality dashboard with exclusions documented |
