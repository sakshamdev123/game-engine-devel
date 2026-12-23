# MEngine — M1 baseline and M2 RHI implementation

MEngine is a C++20 engine runtime with an `EngineHost`, an SDL3 platform boundary, a Vulkan 1.1 rendering backend and monolithic static/shared SDK products. The accepted M1 direct renderer remains the regression baseline while M2 incrementally adds portable RHI contracts, the Vulkan device adapter and later the render graph.

## Milestone decision

# M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE

The formal M1 acceptance criteria in `planning/adr/ADR-020-m1-vertical-slice.md` are supported by the user's successful Arch Linux graphics build matrix, automated graphics tests and physical Intel Vulkan triangle/resize verification. See `artifacts/m1/M1_VERIFICATION_REPORT.md` for the evidence boundary, per-requirement assessment and outstanding qualifications.

## What is implemented

- **Core/API:** C++20 `EngineHost` lifecycle and rollback, `Result`/`Error`, synchronized logging, versioned C ABI, public C++ APIs and SDL-independent input snapshots.
- **SDL3:** subsystem lifetime, resizable high-DPI Vulkan-capable window, close/event handling, keyboard and mouse state, focus-loss release handling, resize/minimize/restore notifications and drawable-pixel size queries. SDL3 headers remain private to implementation files.
- **Vulkan 1.1:** SDL-provided instance extensions, validation/debug-utils integration, SDL surface, all-device enumeration, device/queue/surface compatibility checks, logical device, swapchain and views, Vulkan 1.1 render pass/framebuffers, shader modules, graphics pipeline, triangle vertex buffer, command recording and presentation.
- **Frame lifetime:** image-available semaphores and in-flight fences per frame slot; render-finished semaphores and in-flight ownership per swapchain image; ordered cleanup. Device-idle waits are limited to documented safe points such as swapchain retirement and shutdown.
- **GPU policy:** automatic, integrated/discrete preference and exact Vulkan UUID selection; vendor-neutral ranking; separate graphics/present queue families; no hardcoded vendor, model, ICD filename or device index in the common renderer.
- **Shaders:** checked-in GLSL, compiled for the Vulkan 1.1 target using `glslc` or `glslangValidator`; optional `spirv-val` validation.
- **Tests:** core lifecycle/input, C ABI and synthetic GPU policy tests; SDL/Vulkan graphics runtime tests for real initialization, frame submissions, resize/recreation, event handling and teardown; separate compositor-dependent window-manager test.
- **SDK:** installable static/shared targets, C ABI, dependency-aware graphics package config and external SDK consumer examples.

## Verification summary

### Arch Linux hardware/build verification — results supplied by user

Run ID: `20261221T152430Z-74179`.

| Configuration | Result |
|---|---|
| GCC 16.2.1 Debug graphics | **PASS** — static/shared SDK, renderer, SDL3, triangle and graphics tests |
| GCC 16.2.1 Release graphics | **PASS** — static/shared SDK, renderer, SDL3, triangle and graphics tests |
| Clang 23.1.7 Debug graphics | **PASS** — static/shared SDK, renderer, SDL3, triangle and graphics tests |
| Clang 23.1.7 Release graphics | **PASS** — static/shared SDK, renderer, SDL3, triangle and graphics tests |

The user reports CPU/C ABI/synthetic GPU policy tests 16/16, downstream static/shared consumers 4/4, graphics core runtime tests 4/4, shader compilation and Vulkan 1.1 SPIR-V validation passed. The earlier automated validation output reported zero Vulkan validation warnings and zero errors.

**Physical Intel target:** Intel Tiger Lake-LP GT2 UHD Graphics G4, `8086:9a78`, UUID `8680789a010000000002000000000000`; Intel Mesa Vulkan driver `26.3.1`, i915 kernel driver, physical-device API `1.4.363`. The Vulkan loader and Khronos validation layer were reported at `1.4.370`.

The user manually launched:

```bash
./artifacts/m1/archlinux/20261221T152430Z-74179/build/gcc-debug-graphics/mengine_triangle --gpu integrated
```

The triangle was displayed. Manual resize worked, with swapchain generations `1 → 2 → 3 → 4 → 5 → 6 → 7 → 8 → 9 → 10 → 11` and observed extents including 319×364, 307×357, 631×357, 638×364 and 1366×768. Shutdown was reported as:

```text
[INFO] [core] Engine shut down
```

The manual record is transcribed from user-supplied facts. The original Arch run directory was not present in the archive mounted in the Debian workspace; the archive includes a clearly labelled evidence summary, not fabricated raw logs.

### Debian development evidence — core only

The Debian 13 workspace ran GCC 14.2 and Clang 17 core-only Debug/Release builds with static/shared SDKs. Each configuration passed 4/4 CPU/C ABI/policy tests (16 total); four core-only external SDK consumers passed. This is separate from the Arch graphics/hardware results.

The Debian workspace lacked SDL3 development metadata, Vulkan headers, shader tools and a Vulkan device. It did **not** compile the SDL3/Vulkan translation units or run a triangle. No Debian result is represented as Arch or GPU verification.

## Remaining qualifications (not M1 acceptance blockers)

- Programmatic Wayland minimize: `CAPABILITY_LIMITED`; restore: `PENDING`. The window-manager CTest was `SKIPPED` (return code 77) because the compositor did not expose a minimized state. This is separate from the successful resize/recreation result and is not required by ADR-020.
- Physical AMD RADV and NVIDIA proprietary/NVK hardware: unverified. The common renderer and synthetic policy are vendor-neutral; no AMD/NVIDIA physical device was tested.
- `dependencies/lock.json` remains `NOT_FROZEN` pending immutable source identity, hashes and license qualification.
- No screenshot was supplied.
- The original Arch run folder is referenced by the supplied run ID but its raw contents were not available in the Debian workspace at packaging time.

## Arch Linux reproducibility commands

These commands are for future re-verification or after source/dependency changes; they do not need to be rerun merely to accept the already reported run:

```bash
vulkaninfo --summary
```

```bash
vkcube
```

```bash
chmod +x scripts/archlinux_m1_verify.sh
./scripts/archlinux_m1_verify.sh
```

The non-privileged script records diagnostics, fresh graphics builds, CTest/XML, staged installs and independent consumers under `artifacts/m1/archlinux/<UTC-run-id>/`. It does not install packages or modify system configuration. Wayland/XWayland and software Vulkan results remain distinctly labelled.

Manual Wayland resize directions and focused troubleshooting are in `docs/ARCH_LINUX_M1.md`. The compositor-limited minimize/restore status must not be relabelled as passed.

## Project structure

```text
MEngine-M1/
├── CMakeLists.txt, CMakePresets.json
├── include/mengine/                     # public C++ / C ABI / input / GPU policy
├── src/core/                             # EngineHost, logging and C API
├── src/platform/                         # SDL3 window/event adapter
├── src/graphics/vulkan/                  # Vulkan 1.1 renderer
├── shaders/                              # triangle GLSL
├── examples/triangle/                    # Vulkan triangle application
├── examples/consumer-static/             # external static SDK consumer
├── examples/consumer-shared/             # external shared SDK consumer
├── tests/                                # CPU, policy, ABI and graphics runtime tests
├── scripts/archlinux_m1_verify.sh        # M1 regression workflow
├── scripts/archlinux_m2_increment01_verify.sh
├── scripts/archlinux_m2_increment02_verify.sh # Increment 2 graphics/adapter workflow
├── cmake/                                # SDK package/export configuration
├── dependencies/                         # dependency manifest and unfrozen lock
├── docs/                                 # Arch guide, acceptance and ADRs
├── planning/                             # approved Phase 0.1 package
└── artifacts/m1/                         # Debian evidence and Arch result reconciliation
```

## Licensing

MEngine-authored source is MIT licensed; see `LICENSE`. Third-party dependencies are system-provided and not bundled. Their exact immutable source identities, hashes and license qualification remain pending independently of M1 renderer acceptance.

## Accepted baseline freeze

The accepted M1 source snapshot is frozen at Git tag `mengine-m1-accepted` (tagged commit `707b95291fe1340bac8e4ec29f560ce520f46d46`). Its source archive SHA-256 is `be5927b242223422a99b90912afe9d53f4245fe8af5ec9572fe7da6c1ae3ef4e`. See `artifacts/m1/M1_BASELINE_FREEZE.md` and `artifacts/m1/M1_BASELINE_FREEZE.json`. The archive did not provide earlier Git history; the tag was created on a single imported snapshot, not on reconstructed history.

## M2 implementation status

**M2 is IN PROGRESS / NOT ACCEPTED.** Increment 1 (portable RHI contracts) is complete and CPU-tested. Increment 2 source is implemented, including the internal `rhi_vulkan` backend, Vulkan 1.1 device discovery/selection and logical-device creation, SDL3 surface bridge, surface and swapchain smoke query, and `mengine_gpu_report`. The accepted M1 direct renderer remains available and unchanged. The current correction in `examples/gpu_report/main.cpp` qualifies `Sdl3Window` as `mengine::platform::Sdl3Window`, matching the actual declaration.

### Latest Arch failure evidence — two actual runs

The user supplied `MEngine-M2-Increment02-Arch-Evidence.tar.gz`, SHA-256 `463d9add83057d6d0326d0ddca2ad08a22c965c7bee9925862decbfd89b90a77`, containing runs `20261222T123640Z-45602` and `20261222T123802Z-46330`. Each raw report agrees on 16 PASS, 4 FAIL, 18 PENDING and 1 SKIPPED. All four graphics builds in both runs failed on the same source error: an unqualified `Sdl3Window` at `examples/gpu_report/main.cpp:158`. The two Vulkan backend translation units compiled in all eight partial configurations, but the final example did not compile and neither report nor triangle executable was linked.

The 18 pending operations were downstream-blocked CTest, install and static/shared consumer stages plus headless/surface report runs for the missing executable. The surface operation had configured Wayland and DISPLAY variables; it was not a compositor limitation. The M1 triangle was reported SKIPPED in both runs. Run 2 was described by the user as requested with `MENGINE_RUN_M1_TRIANGLE=1`, but the old environment report did not capture the variable, the result had `exit_code=NOT_RUN`, the command was a placeholder and the executable/log were absent. Thus it did not launch; the correct status for requested-but-unbuilt is BLOCKED. The verifier now captures the opt-in value and distinguishes SKIPPED, BLOCKED, CAPABILITY_LIMITED and RUN.

Detailed evidence and per-operation diagnoses:

- `docs/m2/increments/INCREMENT_02_ARCH_EVIDENCE_INVENTORY.md`
- `docs/m2/increments/INCREMENT_02_ARCH_FAILURE_ANALYSIS.md`
- `artifacts/m2/archlinux/20261222T123640Z-45602/`
- `artifacts/m2/archlinux/20261222T123802Z-46330/`

The older `INCREMENT_02_FAILURE_ANALYSIS.md` remains as historical analysis of the earlier `20261222T114109Z-37334` run and is marked accordingly.

### Debian verification boundary

Development environment: Debian GNU/Linux 13 x86-64; GCC/G++ 14.2.0, Clang/Clang++ 17.0.0, CMake 3.31.6, Ninja 1.12.1, Python 3.13.5. Fresh core-only GCC Debug/Release and Clang Debug/Release builds each passed **10/10 CTests** (40/40). Eight independent installed static/shared SDK consumers configured, built and ran. The M1 regression gate unit test passed all four states; JSON fixture schema, CMake preset and shell syntax checks passed.

**Graphics compilation/runtime are not verified on Debian.** SDL3 development metadata and Vulkan development headers are absent, and `/dev/dri` is absent. A genuine graphics-enabled CMake configure was attempted and stopped at SDL3 package discovery. The corrected GPU-report example and Vulkan/SDL translation units have not been compiled here; no physical GPU data or runtime results are claimed.

Debian evidence is under `artifacts/m2/failure-reconciliation/debian/20261222T174500Z-debian-final/`. The separate Debian-only host-guard run is under `artifacts/m2/script-host-guard/debian/20261222T130447Z-2747/` and is not Arch evidence.

### Next Arch verification

Run on the target Arch machine:

```bash
chmod +x scripts/archlinux_m2_increment02_verify.sh
./scripts/archlinux_m2_increment02_verify.sh
```

To request the interactive M1 direct-renderer regression:

```bash
MENGINE_RUN_M1_TRIANGLE=1 ./scripts/archlinux_m2_increment02_verify.sh
```

The script writes the opt-in value to `environment.txt`, uses fresh GCC/Clang Debug/Release graphics build directories, records operation commands/statuses/exit codes/logs, and creates a final JSON/Markdown report even when prerequisites fail. A requested M1 regression with no built executable is BLOCKED/NOT_LAUNCHED, not skipped. Evidence is written to `artifacts/m2/archlinux/<UTC-run-id>/`. Exit codes: 0 complete with no pending/skipped operations; 1 one or more failures; 2 unsupported host/architecture; 3 no failures but blocked/skipped/capability-limited/not-applicable operations remain. No sudo or system changes are used.

Increment 2 is **NOT COMPLETE** until a new Arch run verifies all four graphics builds, SDK consumers, actual Vulkan device/logical-device creation, queue topology, headless report, SDL surface, swapchain create/query/destroy, validation/cleanup and the requested M1 regression. The smoke swapchain does not acquire images or present frames; the M1 direct renderer remains the established frame-rendering path. `dependencies/lock.json` remains `NOT_FROZEN`. Increment 3 has not started.
