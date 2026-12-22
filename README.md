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

**M2 is IN PROGRESS / NOT ACCEPTED.** Increment 1 (portable RHI contracts) remains complete and CPU-tested. Increment 2 source is now implemented: an internal `rhi_vulkan` backend target, real Vulkan 1.1 instance/physical-device inspection and selection, required-feature validation, logical-device/queue creation, SDL3 Vulkan surface bridging, surface-format/present-mode/capability queries, and the `mengine_gpu_report` JSON tool. The common public RHI headers remain free of Vulkan and SDL types. The accepted M1 direct renderer source remains present and unchanged; `Sdl3Window` now additionally implements the private surface-provider bridge used by the adapter.

### Increment 2 Arch run reconciliation (user-supplied result)

The user reports that Arch run `20261222T101917Z-30908` produced `PASS=15 FAIL=6 SKIPPED/PENDING=2`. The raw directory `/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T101917Z-30908` was not present in the supplied archive or the available file library. The six operation names, exact commands, exit codes and logs—and the identities/reasons for the two skips—are therefore unavailable. They are not diagnosed or counted as Debian results. See `docs/m2/increments/INCREMENT_02_FAILURE_ANALYSIS.md`; the existing run directory must be attached before those failures can be mapped to root causes.

Static review found that the GPU report tool currently returns CTest's skip code `77` for any SDL initialization/window creation error. That could hide a genuine runtime failure as a skip when a display session is present. This C++ issue is recorded but was not changed without the requested operation-level Arch failure evidence; it is not attributed to any of the six unknown failures. The Arch script's final JSON/Markdown reports include each operation and label any run with skips `INCOMPLETE_SKIPPED_OR_PENDING` (exit `3` if there are no failures).

### Increment 2 verification boundary

Development environment: Debian GNU/Linux 13 x86-64, GCC/G++ 14.2.0, Clang/Clang++ 17.0.0, CMake 3.31.6, Ninja 1.12.1, Python 3.13.5. Fresh core-only Debug/Release builds passed under both compilers (9/9 CTests each; 36/36 total). Eight independent downstream consumer builds/runs passed across static/shared SDKs and both compilers/configurations. The capability JSON serializer and example fixture passed the Python validator and JSON Schema draft 2020-12 validation. Public RHI header boundaries passed.

**Graphics compilation and runtime are not verified in Debian.** This workspace has neither SDL3 development metadata/headers nor Vulkan development headers, and has no `/dev/dri`. A fresh graphics-enabled CMake configure was attempted and stopped at `find_package(SDL3 3.2 CONFIG REQUIRED)`. The Vulkan backend and SDL3 surface-provider translation units therefore have not been compiled here. No actual Vulkan instance, physical device, SDL surface, logical device or device-generated capability JSON was produced on this machine. The example report is synthetic and marked accordingly.

Run the non-privileged target workflow on Arch Linux:

```bash
chmod +x scripts/archlinux_m2_increment02_verify.sh
./scripts/archlinux_m2_increment02_verify.sh
```

The script checks the toolchain, SDL3/Vulkan headers/loader, ICD and validation layer, runs the four fresh graphics build configurations, all CTests, installs SDK variants, compiles/runs independent consumers, executes headless and SDL-surface capability-report modes, and preserves CTest XML and logs under `artifacts/m2/archlinux/<UTC-run-id>/`. It does not install packages, use sudo or change system configuration. A headless report does not prove presentation compatibility. M1's direct triangle regression is optional and interactive; set `MENGINE_RUN_M1_TRIANGLE=1` when launching the verifier in a graphical session, or run the resulting `mengine_triangle --gpu integrated` manually from the run's GCC Debug build directory.

Useful post-build commands (replace `<UTC-run-id>` with the directory created by the verification script):

```bash
REPORT_BUILD="artifacts/m2/archlinux/<UTC-run-id>/build/gcc-debug"
"$REPORT_BUILD/mengine_gpu_report" --headless --gpu integrated --output gpu-capabilities-headless.json
"$REPORT_BUILD/mengine_gpu_report" --gpu integrated --output gpu-capabilities-surface.json
"$REPORT_BUILD/mengine_gpu_report" --validation required --output gpu-capabilities-validated.json
```

The surface-backed report creates a hidden SDL3 Vulkan window, queries actual surface support/capabilities/formats/present modes, creates a logical device, then performs a short-lived `VkSwapchainKHR` create/query/destroy smoke test. It does not acquire images, submit drawing commands or present; persistent swapchain ownership and frame execution are deferred to later increments. The accepted M1 direct renderer remains the only established rendering/presentation path. The JSON sample at `examples/gpu_report/example-report.json` is a synthetic CPU serializer fixture, not hardware evidence. `dependencies/lock.json` remains `NOT_FROZEN`.

### Increment status

| Increment | Status |
|---:|---|
| 1 — Portable RHI contracts | `COMPLETED — CPU TESTED (DEBIAN)` |
| 2 — Vulkan backend adapter and capability report | `SOURCE IMPLEMENTED — CPU TESTED; GRAPHICS BUILD/RUNTIME PENDING ARCH` |
| 3–13 | `PENDING` |

See `docs/m2/M2_IMPLEMENTATION_STATUS.md`, `docs/m2/increments/INCREMENT_02_VULKAN_RHI_ADAPTER.md` and `docs/m2/M2_FILE_CHANGE_REPORT.md`. M1 remains accepted; M2 has not been accepted. The complete original Phase 0.1 files and the dependency lock are preserved.
