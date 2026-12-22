# MEngine M1 — Feature and Verification Status

## Milestone status

**`M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`**

Acceptance is based on the approved M1 criteria in `planning/adr/ADR-020-m1-vertical-slice.md`, the user's Arch Linux graphics verification run `20261221T152430Z-74179`, and the subsequent manual Intel triangle/resize run. The Debian development evidence is kept separate and is not used to claim Arch or GPU testing.

## Implemented features and results

| Feature | Implementation | Verification/status |
|---|---|---|
| C++20 EngineHost lifecycle and rollback | Implemented | Arch graphics test suite passed; Debian core GCC/Clang Debug/Release passed |
| Result/Error, logging and versioned C ABI | Implemented | Arch CPU/C ABI suite reported 16/16; Debian core suite 16/16 |
| Static and shared SDK products | Implemented | Arch four graphics configurations built both variants |
| Installable CMake SDK package | Implemented | Arch static/shared independent downstream consumers reported 4/4 |
| SDL3 initialization, resizable Vulkan window and event processing | Implemented | Arch graphics build/runtime reported passed |
| Keyboard/mouse input snapshots and event transitions | Implemented | CPU/synthetic tests and graphics core runtime tests reported passed |
| Vulkan 1.1 instance, validation, device and queue discovery | Implemented | Arch physical Intel initialization reported passed |
| Vendor-neutral integrated/discrete/UUID GPU selection | Implemented | Synthetic selection suite and Intel physical-device selection reported passed |
| SDL surface, swapchain and image views | Implemented | Physical Intel runtime reported passed |
| Vulkan 1.1 render pass, framebuffers and graphics pipeline | Implemented | Arch graphics builds and runtime triangle test reported passed |
| Shader compilation and SPIR-V validation | Implemented | Arch run reported both passed for Vulkan 1.1 target |
| Triangle frame rendering and presentation | Implemented | **Manually verified on Intel `[8086:9a78]`** |
| Frame synchronization and GPU resource teardown | Implemented | Earlier automated validation results reported zero warnings and zero errors; shutdown reported passed |
| Window resize and swapchain recreation | Implemented | **Automated test and manual Intel resize passed; generations 1→11 observed** |
| Programmatic minimize | Implemented | `CAPABILITY_LIMITED` under target Wayland compositor |
| Programmatic restore | Implemented | `PENDING`; automated minimize did not establish a minimized state |
| Window-manager-dependent CTest | Implemented | `SKIPPED` (return code 77); not counted as passed |
| AMD RADV physical GPU | Common Vulkan path implemented | `AMD HARDWARE UNVERIFIED` |
| NVIDIA proprietary/NVK physical GPU | Common Vulkan path implemented | `NVIDIA HARDWARE UNVERIFIED` |
| Dependency source identity/hash/license freeze | Lock framework implemented | `NOT_FROZEN`; qualification remains separate |

## Arch Linux evidence supplied by user

Target run: `artifacts/m1/archlinux/20261221T152430Z-74179/`.

- GCC 16.2.1 Debug/Release graphics builds: passed.
- Clang 23.1.7 Debug/Release graphics builds: passed.
- Static/shared SDK variants across all four configurations: passed.
- CPU/C ABI/synthetic GPU-selection tests: 16/16 passed.
- Independent downstream static/shared consumers: 4/4 passed.
- Graphics core runtime tests: 4/4 passed.
- Shader compilation and Vulkan 1.1 SPIR-V validation: passed.
- Physical Intel GPU selection, SDL surface/swapchain, triangle presentation and engine shutdown: passed.
- Earlier automated validation results: zero Vulkan validation warnings and zero errors.

The original raw run folder was not present in the archive available to the Debian workspace. The summary under `artifacts/m1/archlinux/20261221T152430Z-74179/` is labelled as user-supplied; it is not a reproduction of raw logs.

## Manual Intel hardware verification supplied by user

GPU: Intel Tiger Lake-LP GT2 UHD Graphics G4, vendor `0x8086`, device `0x9a78`, UUID `8680789a010000000002000000000000`; Intel Mesa Vulkan driver `26.3.1`, kernel driver `i915`, physical-device API `1.4.363`. The Vulkan loader and Khronos validation layer were reported as `1.4.370`.

The user ran `./artifacts/m1/archlinux/20261221T152430Z-74179/build/gcc-debug-graphics/mengine_triangle --gpu integrated`, observed the actual triangle, manually resized the window, and observed swapchain generations 1 through 11. Reported extents included 319×364, 307×357, 631×357, 638×364 and 1366×768. The console reported `[INFO] [core] Engine shut down`.

This manual-run record is a transcription of user-supplied facts, not an independently captured terminal log. No screenshot was supplied.

## Debian development evidence — not Arch evidence

Debian GNU/Linux 13 x86-64, GCC 14.2.0 and Clang 17.0.0: core-only Debug/Release static/shared builds passed; four CTests per configuration (16 total) passed; four separate core-only static/shared consumers passed. Graphics compilation and GPU execution did not occur on Debian because SDL3 development metadata, Vulkan headers/tooling and a Vulkan device were unavailable.

## Qualifications that remain separate from M1 acceptance

- `CAPABILITY_LIMITED` minimize and `PENDING` restore under the user's Wayland compositor; automated window-manager CTest correctly skipped with code 77. Resize is independently verified and passed.
- Physical AMD RADV and NVIDIA proprietary/NVK testing is unverified. Vendor-neutral source and synthetic selection behavior are implemented; no corresponding physical devices were tested.
- `dependencies/lock.json` remains `NOT_FROZEN` pending immutable source identity, checksums and license qualification.
- No screenshot artifact was supplied.
- Original Arch raw run directory was referenced by the user but not present in the latest archive mounted in the Debian workspace; only a clearly labelled summary is included.

## Final acceptance

**`M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`**

The formal criteria from ADR-020 are met based on the supplied Arch graphics matrix/runtime results and manual Intel physical-hardware verification. The qualifications above do not add new M1 gates and do not negate acceptance.

## Baseline freeze

- M1 accepted source snapshot: Git tag `mengine-m1-accepted`.
- Tagged commit: `707b95291fe1340bac8e4ec29f560ce520f46d46`.
- Accepted archive SHA-256: `be5927b242223422a99b90912afe9d53f4245fe8af5ec9572fe7da6c1ae3ef4e` (recomputed and matched in the workspace).
- The imported archive contained no previous Git history. The repository starts with a single imported M1 snapshot commit; no earlier history was reconstructed.
- Full freeze record: `artifacts/m1/M1_BASELINE_FREEZE.md` and `.json`.

## M2 implementation status

**`M2 IN PROGRESS — INCREMENT 1 COMPLETE; INCREMENT 2 SOURCE IMPLEMENTED; M2 NOT ACCEPTED`**

| Increment | Status | Evidence boundary |
|---:|---|---|
| 1 — Portable RHI contracts | Complete | Debian GCC/Clang Debug/Release CPU-only matrix; 9/9 CTests in each configuration in the current combined suite |
| 2 — Vulkan adapter and runtime capability report | Source implemented; CPU serializer and policy tested | Vulkan/SDL translation units not compiled on Debian because SDL3/Vulkan development dependencies are absent. Runtime discovery/surface/device JSON is pending Arch execution. |
| 3 — Resource registry and ownership | Pending | Not implemented |
| 4 — Vulkan resource allocation | Pending | Not implemented |
| 5 — Command execution and synchronization | Pending | Not implemented |
| 6 — Shader tool | Pending | Not implemented |
| 7 — Pipeline/render-pass backend | Pending | Not implemented |
| 8 — CPU render-graph builder/compiler | Pending | Not implemented |
| 9 — Vulkan graph executor | Pending | Not implemented |
| 10 — Graph-backed triangle and M1 regression gate | Pending | Not implemented; M1 direct renderer retained |
| 11 — Minimum 2D renderer | Pending | Not implemented |
| 12 — Minimal forward 3D renderer | Pending | Not implemented |
| 13 — Benchmarks, captures and backend conformance | Pending | Not implemented |

### Increment 2 Arch failure reconciliation

The user reports the Arch run `20261222T101917Z-30908` as `PASS=15 FAIL=6 SKIPPED/PENDING=2`. The raw run directory and individual logs were not included in the supplied project archive or available file library. The six failures and two skipped operations remain unclassified and are not represented as Debian results. See `docs/m2/increments/INCREMENT_02_FAILURE_ANALYSIS.md`.

Static review flagged that SDL initialization/window creation failure in `mengine_gpu_report` currently returns skip code `77`, potentially hiding a genuine runtime failure. This remains open pending correlation with the raw Arch logs; no speculative graphics-source change was made. The verifier now labels skipped runs `INCOMPLETE_SKIPPED_OR_PENDING` and returns exit `3` if there are skips and no failures.

Debian verification remains core-only: GCC Debug/Release and Clang Debug/Release each pass 9/9 CTests, with 8/8 installed static/shared downstream consumers. Graphics compilation/runtime remain pending actual Arch logs.

### Increment 2 implementation scope

Implemented source includes the internal `rhi_vulkan` CMake object target, actual Vulkan 1.1 instance and physical-device discovery, identity/UUID/driver/queue/format/memory/limit/feature/extension/surface capability queries, vendor-neutral selection, request-feature validation before device ranking, logical-device and queue creation, an SDL3 surface provider bridge, optional validation/debug messaging and the `mengine_gpu_report` command-line tool with versioned JSON output and schema. A synthetic report fixture and serializer/JSON tests are included. The common public RHI headers do not include Vulkan, SDL, GL, GLES, WebGPU or browser SDK headers.

### Debian results (not Arch results)

Debian GNU/Linux 13 x86-64; GCC 14.2.0, Clang 17.0.0, CMake 3.31.6 and Ninja 1.12.1. The fresh core-only GCC Debug/Release and Clang Debug/Release builds each passed 9/9 CTests (36/36 total). Eight separate installed static/shared downstream consumers built and ran across the four compiler/configuration combinations. Capability JSON serializer tests, Python structural validation, JSON Schema validation of the synthetic fixture, CMake preset parsing, public-header isolation and shell syntax passed. The Arch verifier's host guard correctly rejected Debian with exit code 2 and recorded `host_os_id=debian`.

A fresh graphics-enabled CMake configuration was attempted and failed at SDL3 package discovery (`SDL3Config.cmake` not installed). `/usr/include/SDL3/SDL.h`, `/usr/include/vulkan/vulkan.h` and `/dev/dri` are absent. Therefore no SDL3/Vulkan translation unit has been compiled on Debian, and no Vulkan runtime device or physical report has been generated here. No Arch result is claimed. The capability example is synthetic and explicitly labelled.

### Arch verification

Run:

```bash
chmod +x scripts/archlinux_m2_increment02_verify.sh
./scripts/archlinux_m2_increment02_verify.sh
```

Evidence will be written to `artifacts/m2/archlinux/<UTC-run-id>/`. The script runs fresh GCC/Clang Debug/Release graphics builds, CTest/XML, SDK installs/consumers and runtime headless/surface GPU-report commands. The surface report does not render a triangle. It creates, inspects and destroys a short-lived swapchain smoke-test object; it does not acquire images or present. For the accepted M1 direct renderer regression, use the optional interactive `MENGINE_RUN_M1_TRIANGLE=1` mode or manually launch the triangle from the generated GCC Debug build. M1 source and acceptance evidence remain the accepted baseline; `Sdl3Window` has only gained the private Vulkan surface-provider bridge needed for adapter integration. AMD/NVIDIA physical verification is still unperformed. `dependencies/lock.json` remains `NOT_FROZEN`.
