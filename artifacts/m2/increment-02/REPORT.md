# MEngine M2 Increment 2 — Development Workspace Verification

**Implementation state:** source implemented; CPU/policy/serializer tests passed; graphics build and runtime pending target Arch execution. **M2 is not accepted.**

## Environment

- Host: Debian GNU/Linux 13 (trixie), x86-64.
- GCC/G++: 14.2.0 (`/usr/bin/gcc`, `/usr/bin/g++`).
- Clang/Clang++: 17.0.0 (`/usr/local/swift/usr/bin/clang`, `/usr/local/swift/usr/bin/clang++`).
- CMake: 3.31.6; Ninja: 1.12.1; Python: 3.13.5.
- SDL3 headers and CMake/pkg-config development metadata: unavailable.
- Vulkan headers and development pkg-config metadata: unavailable.
- `/dev/dri`: unavailable.

## Implemented Increment 2 source

- Internal `rhi_vulkan` CMake object target, linked into the existing static/shared SDKs only for graphics builds. The object target uses hidden visibility; `MENGINE_BUILD_IDENTITY` records configured engine version/build configuration, not a Git revision.
- Real Vulkan 1.1 loader/instance initialization, optional Khronos validation/debug-utils, SDL-required instance-extension validation, surface creation, all-device physical discovery, UUID/driver/device properties, queue-family support and presentation compatibility.
- Vendor-neutral selection reuses the existing GPU selection policy: automatic/integrated/discrete/software preferences, UUID selection, Vulkan 1.1/API/graphics/surface checks, and required/preferred/optional feature evaluation before device selection.
- Logical-device and queue creation supports split graphics/presentation families. Native Vulkan queue-family indices stay in backend-private report data; portable logical queue IDs exist only after queue creation.
- Private SDL3 surface bridge; no SDL or Vulkan native types in common public RHI headers.
- Runtime `mengine_gpu_report` source and versioned JSON schema. It reports instance/device/driver/UUID/API/extensions/layers, queue families, format feature masks and usages, memory types/heaps, limits, feature supported/requested/enabled status, selection decisions and optional surface capabilities.
- For surface-backed reports, one-shot Vulkan swapchain create/query/destroy smoke. It does not acquire an image, submit commands, render or present. The M1 direct renderer remains the only established render/present path.
- Synthetic fixture hardened: reserved/unassigned `0xFFFF` IDs, explicitly non-enumerated device, not-queried loader/API values, no surface and `not_requested` swapchain smoke. It is not physical hardware evidence.
- A compute-capable queue may be `supported=true` while `compute_commands.enabled=false`; command execution/dispatch is deferred to Increment 5.

## Debian build/test results

The final four fresh **core-only** configurations explicitly selected their compilers and built both static/shared SDK variants. Each full CTest suite passed 9/9 (36/36 overall):

| Build | Compiler | Graphics | CTest | Result |
|---|---|---:|---:|---|
| GCC Debug | GNU 14.2.0 | OFF | 9/9 | PASS |
| GCC Release | GNU 14.2.0 | OFF | 9/9 | PASS |
| Clang Debug | Clang 17.0.0 | OFF | 9/9 | PASS |
| Clang Release | Clang 17.0.0 | OFF | 9/9 | PASS |

The nine tests cover core lifecycle/input, synthetic GPU selection, synthetic queue-family selection, JSON serializer, JSON structural validation, RHI contracts, public-header native-type boundary and static/shared C ABI.

Eight clean-prefix downstream consumers configured, built and ran: static/shared for GCC and Clang in Debug and Release. Install manifests record both libraries and 26 installed SDK files per configuration. Consumer and install logs are preserved in this directory.

The synthetic example passed the Python structural validator and JSON Schema Draft 2020-12 validation. CMake presets parsed, the Arch script passed `bash -n`, and the script host guard executed on Debian and correctly exited 2. That host-guard result is not Arch evidence.

## Graphics limitation — not compiled on Debian

A fresh graphics-enabled CMake configuration was attempted with `MENGINE_BUILD_GRAPHICS=ON`, tests and graphics runtime tests enabled. Configuration stopped at `find_package(SDL3 3.2 CONFIG REQUIRED)` because `SDL3Config.cmake`/`sdl3-config.cmake` is unavailable. `/usr/include/SDL3/SDL.h` and `/usr/include/vulkan/vulkan.h` are absent as well. The graphics-enabled configure log is `graphics-configure-debian-blocked.log`.

Therefore the following are **not verified in this workspace**:

- Compilation/linking of `rhi_vulkan`, SDL3 surface bridge, `mengine_gpu_report` and graphics runtime targets.
- Vulkan instance/physical-device enumeration or device selection at runtime.
- Actual device capability JSON from a loader/ICD.
- SDL Vulkan surface creation, surface query, logical device or swapchain smoke.
- Validation-layer runtime output.
- M1 interactive renderer regression after the platform bridge change.
- Intel, AMD or NVIDIA physical GPU operation.

No fake headers/libraries or synthetic physical-device results were used. The checked-in JSON is only a CPU serialization fixture.

## Preservation checks

- Original Phase 0.1 planning manifest: 53/53 files match.
- Frozen M1 archive SHA-256 matches `be5927b242223422a99b90912afe9d53f4245fe8af5ec9572fe7da6c1ae3ef4e`.
- M1 direct renderer `src/graphics/vulkan/vulkan_context.cpp`, M1 core source and M1 acceptance report are unchanged from Increment 1.
- The SDL3 window class gained only the private Vulkan surface-provider bridge needed by Increment 2; its existing M1 window/input implementation remains.
- `dependencies/lock.json` remains byte-identical to Increment 1 and `lock_state` is `NOT_FROZEN`.
- No Git/GitHub management operation was performed; no commit was created.

## Target Arch Linux verification

Run from the extracted source root on the user's Arch Linux x86-64 machine:

```bash
chmod +x scripts/archlinux_m2_increment02_verify.sh
./scripts/archlinux_m2_increment02_verify.sh
```

The script writes per-run reports, compiler/build logs, CTest XML, installed SDK consumers, headless and surface capability JSON, validation status and the swapchain smoke result under `artifacts/m2/archlinux/<UTC-run-id>/`. It performs no `sudo`, package installation, driver changes or system configuration writes.

For manual report commands after the script build, use:

```bash
REPORT_BUILD="artifacts/m2/archlinux/<UTC-run-id>/build/gcc-debug"
"$REPORT_BUILD/mengine_gpu_report" --headless --gpu integrated --output gpu-capabilities-headless.json
"$REPORT_BUILD/mengine_gpu_report" --gpu integrated --output gpu-capabilities-surface.json
"$REPORT_BUILD/mengine_gpu_report" --validation required --output gpu-capabilities-validated.json
```

The surface report's `created_and_destroyed` status proves only a swapchain could be created, enumerated and destroyed. It does not prove image acquisition, command submission, frame presentation or rendering; M1 remains the regression path for those behaviors.
