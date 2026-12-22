# Arch Linux — MEngine M1 build, runtime verification and accepted result

This guide records the target workflow and the result supplied by the user for the physical Arch Linux machine. The verification script remains non-privileged: it does not install/remove packages, invoke `sudo`, change drivers, alter Vulkan ICD configuration or write system configuration. It writes evidence only beneath `artifacts/m1/archlinux/` in the project directory.

## Completed target-host run (user-supplied)

Run ID: `20261221T152430Z-74179`  
Environment: Arch Linux x86-64  

The user reports successful graphics builds in all four configurations:

- GCC 16.2.1 Debug — static/shared SDK, SDL3, Vulkan renderer, triangle and graphics tests passed.
- GCC 16.2.1 Release — same targets passed.
- Clang 23.1.7 Debug — same targets passed.
- Clang 23.1.7 Release — same targets passed.

Reported test results: CPU/C ABI/synthetic GPU policy 16/16; independent static/shared downstream consumers 4/4; graphics core runtime tests 4/4; shader compilation passed; Vulkan 1.1 SPIR-V validation passed. The earlier complete automated validation results were reported with zero Vulkan validation warnings and zero errors.

The original raw run folder was referenced by the user but was not present in the latest ZIP mounted in the Debian workspace. The folder `artifacts/m1/archlinux/20261221T152430Z-74179/` in this archive contains a labelled summary and manual-run transcription only; it does not pretend to contain the missing raw logs. Keep the original run directory on the Arch host unchanged, and copy its raw evidence into the project if a self-contained raw evidence archive is needed.

## Physical Intel GPU result

The user reports the following physical device and driver:

- Intel Tiger Lake-LP GT2 UHD Graphics G4 (`0x8086:0x9a78`).
- Device UUID: `8680789a010000000002000000000000`.
- Intel open-source Mesa Vulkan driver `26.3.1`; kernel driver `i915`.
- Physical-device Vulkan API `1.4.363`; Vulkan loader `1.4.370`; Khronos validation layer `1.4.370`.
- Integrated GPU preference was honored; graphics and presentation queue family were both `0`.

The user manually ran:

```bash
./artifacts/m1/archlinux/20261221T152430Z-74179/build/gcc-debug-graphics/mengine_triangle --gpu integrated
```

The actual triangle was displayed. The user manually resized the window, confirming correct behavior and swapchain recreations through generations `1` to `11`. Reported observed extents included `319 × 364`, `307 × 357`, `631 × 357`, `638 × 364` and `1366 × 768`. The application shut down with the reported console line:

```text
[INFO] [core] Engine shut down
```

This is a user-supplied manual-run summary, not a raw console capture. No screenshot was supplied. The automated validation result (zero warnings/errors) comes from the earlier runtime tests, not from the standalone console summary.

## System diagnostics and optional re-verification

The following system-level diagnostics were used/recommended for Arch. They are useful for future environment changes but do not replace the MEngine test:

```bash
vulkaninfo --summary
```

```bash
vkcube
```

`vkcube` is a loader/driver/display smoke diagnostic, not an MEngine acceptance test.

The full workflow can be rerun after source or dependency changes, or when reproducing the original run:

```bash
chmod +x scripts/archlinux_m1_verify.sh
./scripts/archlinux_m1_verify.sh
```

The script checks Arch Linux/x86-64, compilers and versions, relevant package records, SDL3/Vulkan CMake package discovery, `glslc`/`glslangValidator`/`spirv-val`, Vulkan loader, ICD and validation-layer manifests/libraries, `vulkaninfo`, DRM permissions and Wayland/X11 environment. It creates fresh GCC/Clang Debug/Release graphics build directories, checks compiler identity, builds static/shared SDKs, runs CTest with XML, installs clean SDK prefixes and tests independent static/shared consumers. Graphics runtime tests use a bounded outer timeout and preserve logs on failure/timeout.

The four presets are:

```bash
cmake --preset arch-gcc-debug-graphics
cmake --build --preset arch-gcc-debug-graphics
ctest --test-dir build/archlinux/gcc-debug-graphics --output-on-failure

cmake --preset arch-gcc-release-graphics
cmake --build --preset arch-gcc-release-graphics
ctest --test-dir build/archlinux/gcc-release-graphics --output-on-failure

cmake --preset arch-clang-debug-graphics
cmake --build --preset arch-clang-debug-graphics
ctest --test-dir build/archlinux/clang-debug-graphics --output-on-failure

cmake --preset arch-clang-release-graphics
cmake --build --preset arch-clang-release-graphics
ctest --test-dir build/archlinux/clang-release-graphics --output-on-failure
```

An optional X11/XWayland diagnostic is distinct from Wayland:

```bash
MENGINE_TEST_X11=1 ./scripts/archlinux_m1_verify.sh
```

The verifier exits `2` when the host is not Arch Linux x86-64, `1` when an executed operation fails, and `0` when no executed command fails. Zero does not erase skipped operations or turn them into passes.

## Resize, swapchain and minimize/restore interpretation

**Resize and swapchain recreation are verified.** The user's automated graphics test results and manual Intel run both report success. The manual run observed swapchain generations `1 → 2 → 3 → 4 → 5 → 6 → 7 → 8 → 9 → 10 → 11` while the user resized the visible window.

Programmatic minimize and restore are a separate compositor-dependent qualification:

- Minimize: `CAPABILITY_LIMITED` because the Wayland compositor did not expose the expected minimized state after the automated request.
- Restore: `PENDING` because a minimized state was not established first.
- Window-manager CTest: `SKIPPED` with return code `77`, not passed.

This does not change the successful resize result and is not a formal M1 acceptance requirement in ADR-020. Manual minimize/restore is not being requested again as a condition of M1 acceptance.

## Troubleshooting reference

| Symptom | Inspect | Focused action |
|---|---|---|
| CMake cannot find SDL3 | `pacman -Ql sdl3 \| grep -E 'SDL3Config.cmake|sdl3-config.cmake'`; verifier's SDL3 package probe | Confirm the installed CMake config path; use `SDL3_DIR` or `CMAKE_PREFIX_PATH` only if needed. Do not add a duplicate vendored SDL3. |
| `vulkaninfo --summary` finds no device | `VK_LOADER_DEBUG=all vulkaninfo --summary`; ICD library audit | Check the detected ICD manifest and its declared shared-library path; check for unintended loader environment overrides. |
| Khronos validation layer not found | `vulkaninfo --summary`; layer library audit | Inspect manifest/library discovery and `VK_LAYER_PATH`; no blanket reinstall is prescribed. |
| DRM render node inaccessible | `stat -c '%A %U:%G %n' /dev/dri/renderD128`; `id` | Review local node permissions/group membership using normal system policy; the script does not change them. |
| Wayland-only display failure | `WAYLAND_DISPLAY`, `XDG_RUNTIME_DIR`, Wayland runtime log | Treat it as Wayland-specific. An X11/XWayland run is a separate diagnostic, never a Wayland pass. |
| Shader compilation failure | `tool-paths.tsv`, build log | Ensure either `glslc` or `glslangValidator` is available; `spirv-val` is optional but was reported successful in the accepted run. |

## Other vendor and dependency qualifications

The common renderer and selection policy are vendor-neutral and were exercised with synthetic capability tests. Physical AMD RADV, proprietary NVIDIA and NVK hardware tests remain unverified; these are additional vendor qualifications, not requirements for this Intel M1 acceptance.

`dependencies/lock.json` deliberately remains `NOT_FROZEN`. Successful rendering does not complete immutable source identity, checksum and license qualification. This supply-chain qualification is independent of the M1 renderer acceptance decision.
