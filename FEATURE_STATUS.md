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

## M2 status

**`IMPLEMENTATION IN PROGRESS — INCREMENT 1 COMPLETE; M2 NOT ACCEPTED`**

The user authorized M2 implementation on 2026-12-22. Increment 1 (portable RHI contracts) is implemented in `include/mengine/rendering/` and CPU-tested on Debian. It adds distinct backend identities, feature/capability records, device/queue/command/presentation contracts, resource identity and descriptor types, structured errors, logical binding/pipeline/render-pass descriptors and typed optional extensions. The RHI contracts are native-header-free; individual public headers compile independently.

GCC 14.2 Debug/Release and Clang 17 Debug/Release core-only builds pass. Each configuration passes 6/6 CTests. GCC and Clang installed static/shared SDK consumers build and run (4/4). This does not compile SDL3/Vulkan translation units or verify GPU behavior.

The non-privileged `scripts/archlinux_m2_increment01_verify.sh` script is included for a fresh CPU-only Increment 1 verification on the target Arch machine; it was syntax/host-guard tested only on Debian. Increment 2 (Vulkan adapter and runtime capability report) is next and has not started. Increment 3–13 remain pending. See `docs/m2/M2_IMPLEMENTATION_STATUS.md` and `docs/m2/increments/INCREMENT_01_PORTABLE_RHI_CONTRACTS.md`. `dependencies/lock.json` remains `NOT_FROZEN`. The original Phase 0.1 files, M1 direct renderer and M1 acceptance evidence are preserved unchanged.
