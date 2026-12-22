# MEngine M1 — Final Verification and Acceptance Report

**Formal decision: `M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`**  
**Decision date:** 2026-12-21  
**Acceptance basis:** approved Phase 0.1 M1 vertical-slice criteria in `planning/adr/ADR-020-m1-vertical-slice.md`, the user-supplied Arch graphics-verification results for run `20261221T152430Z-74179`, and the user's subsequent manual Intel triangle/resize verification.

## 1. Evidence boundary and machine separation

This report keeps the two machines separate:

- **Development workspace:** Debian GNU/Linux 13 x86-64. Its evidence covers core-only CPU/ABI/policy builds and tests, core SDK packaging/consumers, and script/preset checks. It has no SDL3 development package, Vulkan headers, shader toolchain, Vulkan ICD or physical GPU, so it did not compile or run the graphics renderer.
- **Hardware verification host:** the user's physical Arch Linux x86-64 system. Its results are supplied by the user and are attributed to the exact run ID `20261221T152430Z-74179`; the subsequent standalone triangle/resize observations were also supplied by the user. The Debian workspace did not access that machine or execute its commands.

**Raw Arch run-directory availability:** the latest archive available in the Debian workspace did not contain the original `artifacts/m1/archlinux/20261221T152430Z-74179/` directory. It contained only earlier Debian host-guard records. The user supplied the run ID and detailed results in the current conversation. This archive therefore includes a clearly labelled reconciliation summary and manual-run transcription, not fabricated copies of the missing raw configure/build/CTest/Vulkan logs. Preserve the original directory on the Arch machine; copy it into this project later if a self-contained raw evidence archive is required.

The Arch results below are classified as **ARCH BUILD VERIFIED — USER-SUPPLIED RUN RESULTS** and **INTEL HARDWARE VERIFIED — USER-SUPPLIED MANUAL/RUNTIME RESULTS**. They are not represented as tests performed by the Debian workspace.

## 2. Formal M1 acceptance criteria

ADR-020 defines M1 as an SDL3/Vulkan vertical slice that opens a window, processes input, initializes Vulkan, renders a triangle, resizes/recreates presentation resources, logs diagnostics, cleans GPU resources without relevant validation errors, passes unit/integration tests, builds static/shared SDKs, and builds/runs independent external consumers using GCC and Clang. It also requires at least one real Linux Vulkan hardware acceptance run.

| Formal requirement | Result | Evidence basis |
|---|---|---|
| GCC Debug and Release graphics builds | **PASS** | Arch GCC 16.2.1 builds, user-supplied run `20261221T152430Z-74179` |
| Clang Debug and Release graphics builds | **PASS** | Arch Clang 23.1.7 builds, same run |
| Static and shared SDK variants in all four configurations | **PASS** | User reports both SDK variants built for all four graphics configurations |
| Four independent static/shared downstream consumers | **PASS — 4/4** | User reports GCC static/shared and Clang static/shared consumers built and ran |
| CPU, C ABI and synthetic GPU-selection tests | **PASS — 16/16** | User-supplied Arch run results |
| SDL3/Vulkan graphics core runtime tests | **PASS — 4/4** | User-supplied Arch run results |
| Shader compilation and Vulkan 1.1 SPIR-V validation | **PASS** | User-supplied Arch run results |
| SDL window, Vulkan instance/device/surface/swapchain initialization | **PASS** | User-supplied physical Intel runtime results |
| Actual triangle frame rendering and presentation on physical hardware | **PASS** | User's manual standalone Intel run and graphics runtime results |
| Resize and swapchain recreation | **PASS** | Automated graphics verification plus manual standalone resize; swapchain generations 1 through 11 observed |
| Frame synchronization and GPU teardown without relevant validation findings | **PASS** | Earlier automated runtime reports supplied as showing zero Vulkan validation warnings and zero errors; engine shutdown also observed manually |
| Real Linux Vulkan hardware qualification | **PASS** | Intel Tiger Lake-LP GT2 physical GPU, user-reported identity and successful presentation |

**Formal M1 result: ACCEPTED.** No formal ADR-020 acceptance requirement remains outstanding based on the supplied results.

## 3. Arch Linux graphics build and automated runtime results

Run ID: `20261221T152430Z-74179`  
Target: Arch Linux x86-64  

| Configuration | Compiler | Build type | Graphics SDK and test result |
|---|---|---|---|
| GCC Debug | GCC 16.2.1 | Debug | **PASS** — static/shared SDK, SDL3 integration, Vulkan renderer, triangle example and graphics tests |
| GCC Release | GCC 16.2.1 | Release | **PASS** — static/shared SDK, SDL3 integration, Vulkan renderer, triangle example and graphics tests |
| Clang Debug | Clang 23.1.7 | Debug | **PASS** — static/shared SDK, SDL3 integration, Vulkan renderer, triangle example and graphics tests |
| Clang Release | Clang 23.1.7 | Release | **PASS** — static/shared SDK, SDL3 integration, Vulkan renderer, triangle example and graphics tests |

Additional results reported from that run:

- CPU, C ABI and synthetic GPU-selection tests: **16/16 passed**.
- Independent static/shared SDK consumers: **4/4 passed**.
- Graphics core runtime tests: **4/4 passed**.
- GLSL shader compilation: **passed**.
- SPIR-V validation against the Vulkan 1.1 target: **passed**.
- Intel physical device selection, SDL surface, swapchain creation, triangle frame rendering/presentation and EngineHost shutdown: **passed**.
- The earlier complete automated validation test output reported **zero Vulkan validation warnings and zero validation errors**. This validation claim is based on those earlier automated test results, not on the later standalone console summary.

### Intel physical device identity supplied by the user

| Field | Reported value |
|---|---|
| GPU | Intel Tiger Lake-LP GT2 UHD Graphics G4 / Intel UHD Graphics (TGL GT2) |
| Vendor ID | `0x8086` |
| Device ID | `0x9a78` |
| Driver | Intel open-source Mesa Vulkan driver, version `26.3.1` |
| Kernel driver | `i915` |
| Physical-device Vulkan API | `1.4.363` |
| Vulkan loader API | `1.4.370` |
| Khronos validation layer | `1.4.370` |
| Device UUID | `8680789a010000000002000000000000` |
| Graphics queue family | `0` |
| Presentation queue family | `0` |
| Selection policy | Integrated GPU preference honored |

The renderer uses its Vulkan 1.1 render-pass baseline. The reported device API version being 1.4 does not change the engine's M1 baseline to Vulkan 1.3/1.4.

## 4. Subsequent manual standalone triangle and resize verification

The user subsequently ran this command from the extracted project directory:

```bash
./artifacts/m1/archlinux/20261221T152430Z-74179/build/gcc-debug-graphics/mengine_triangle --gpu integrated
```

The user reports that the application initialized, selected the Intel integrated GPU, displayed the MEngine triangle and shut down normally.

### Manual resize result

**`INTEL GPU RESIZE: MANUALLY VERIFIED`**  
**`SWAPCHAIN RECREATION: MANUALLY VERIFIED`**

The running window was manually resized under the user's desktop session. It resized correctly, and the console reported swapchain generations:

`1 → 2 → 3 → 4 → 5 → 6 → 7 → 8 → 9 → 10 → 11`

Observed drawable/window extents reported by the user:

- `319 × 364`
- `307 × 357`
- `631 × 357`
- `638 × 364`
- `1366 × 768`

The user confirmed that the triangle remained functional while the swapchain was repeatedly recreated. No assumption is made that the requested window size was the final compositor-selected size.

### Manual shutdown result

The user reported the following console line after closing the application:

```text
[INFO] [core] Engine shut down
```

**`ENGINE SHUTDOWN: MANUALLY VERIFIED`**

### Console evidence fidelity

The command, device fields, generation sequence, extents and shutdown line above are transcribed from the user's message. The full raw standalone stdout/stderr capture was not attached to the Debian workspace. The summary is therefore explicitly a **user-supplied manual-run record**, not an independently captured terminal log. No screenshot was supplied or generated.

## 5. Window-manager-dependent minimize/restore

This remains separate from resize and renderer acceptance:

| Subtest | Result | Interpretation |
|---|---|---|
| Programmatic minimize | `CAPABILITY_LIMITED` | Wayland compositor did not expose the expected minimized state for the automated request |
| Programmatic restore | `PENDING` | Restore was not meaningfully exercised because minimize state was not observed |
| Window-manager CTest | `SKIPPED` (return code `77`) | Correct skip semantics; it is not a pass and not a rendering failure |
| Resize and swapchain recreation | **PASS** | Independently passed automated verification and manual physical Intel resize |

The minimize/restore limitation is compositor/window-manager-dependent. It is **not** a Vulkan triangle, presentation, synchronization or resize failure. Neither ADR-020 nor the M1 vertical-slice decision makes programmatic Wayland minimize/restore a separate acceptance gate. It remains a documented platform qualification, not a reason to revoke M1 acceptance.

## 6. Debian development evidence — separate from Arch

The Debian 13 development workspace previously executed the **core-only** matrix (`MENGINE_BUILD_GRAPHICS=OFF`):

| Compiler | Configuration | Static/shared core SDK | CPU/ABI/policy tests |
|---|---|---|---:|
| GCC 14.2.0 | Debug | Built | 4/4 passed |
| GCC 14.2.0 | Release | Built | 4/4 passed |
| Clang 17.0.0 | Debug | Built | 4/4 passed |
| Clang 17.0.0 | Release | Built | 4/4 passed |

Total: **16/16 CPU, C ABI and synthetic GPU-selection test executions**. Four independent Debian core-only downstream consumers (GCC static/shared and Clang static/shared) configured, linked and ran.

The Debian host did not have SDL3 development package metadata, Vulkan headers, shader tools, Vulkan diagnostic tools, an ICD or `/dev/dri`. Its graphics-enabled CMake configure stopped at SDL3 package discovery. Thus:

- No SDL3 or Vulkan renderer translation unit was compiled on Debian.
- No graphics-enabled shader build or renderer execution occurred on Debian.
- No Debian physical-GPU test occurred.

The earlier Debian host-guard records under `artifacts/m1/archlinux/20261221T134131Z-4733/` and later timestamped folders are retained as historical host-guard evidence only. They are not Arch build evidence and are not overwritten by this reconciliation.

## 7. Outstanding qualifications — outside formal M1 acceptance

| Qualification | Status | M1 impact |
|---|---|---|
| Programmatic Wayland minimize/restore | `CAPABILITY_LIMITED` / `PENDING`; automated WM CTest skipped | Not an ADR-020 acceptance criterion; resize/recreation passed independently |
| Physical AMD RADV testing | `AMD HARDWARE UNVERIFIED` | Additional vendor qualification; not needed for the Intel Linux M1 vertical slice |
| Physical NVIDIA proprietary/NVK testing | `NVIDIA HARDWARE UNVERIFIED` | Additional vendor qualification; not needed for the Intel Linux M1 vertical slice |
| Dependency source identity, immutable revisions, hashes and license audit | `dependencies/lock.json` remains `NOT_FROZEN` | Independent supply-chain qualification; does not negate demonstrated M1 runtime acceptance |
| Actual screenshot artifact | `NOT SUPPLIED` | Not specified as a formal ADR-020 gate; actual presentation is supported by user's manual report and automated runtime results |
| Original raw Arch run folder in this archive | `NOT AVAILABLE IN DEBIAN WORKSPACE` | Does not alter reported target-host outcome; limits independent re-audit from this ZIP alone |

`dependencies/lock.json` is intentionally left unchanged at `NOT_FROZEN`. No dependency revisions, checksums, license approvals or source identities have been invented.

## 8. Evidence index and archival notes

- Debian core-only builds/tests/consumers: `artifacts/m1/workspace-resume-final/` and `artifacts/m1/workspace-final-runtime-robustness/`.
- Previous Debian host-guard records (historical, not Arch runs): `artifacts/m1/archlinux/20261221T134131Z-4733/` and sibling timestamped guard folders.
- User-supplied Arch run result summary and manual standalone run transcription: `artifacts/m1/archlinux/20261221T152430Z-74179/`.
- Formal acceptance rationale: `docs/adr/ADR-026-m1-acceptance-reconciliation.md`.
- Approved baseline: `planning/adr/ADR-020-m1-vertical-slice.md`.

The full original target-host run directory was not present in the latest archive available in this workspace. Its supplied ID is preserved exactly. The user should retain the raw directory on the Arch machine; if it is later copied into the project, keep the raw logs unchanged and place them alongside the reconciliation summary.

## 9. Final decision

# `M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`

The formal M1 requirements in ADR-020 are supported by the user-supplied Arch GCC/Clang graphics build matrix, SDK/consumer tests, automated Vulkan runtime/validation results, physical Intel GPU identification and subsequent manual triangle presentation, resize/swapchain recreation through generation 11, and clean EngineHost shutdown.

This acceptance is for the demonstrated Intel Linux Vulkan vertical slice. It does not imply physical AMD/NVIDIA testing, successful programmatic Wayland minimize/restore, a frozen dependency lock, or the presence of an actual screenshot in this archive.
