# Increment 2 Arch Evidence Inventory

## Source archive and integrity

- Uploaded archive: `MEngine-M2-Increment02-Arch-Evidence.tar.gz`
- SHA-256: `463d9add83057d6d0326d0ddca2ad08a22c965c7bee9925862decbfd89b90a77`
- TAR integrity: successfully opened and all members enumerated with Python `tarfile`. The gzip stream also passed `gzip -t` with exit code 0.
- Members: 858 total; 366 regular files; 476 directories; 16 symbolic links.
- Uncompressed regular-file bytes: 105,421,965.
- Runs: `20261222T123640Z-45602` and `20261222T123802Z-46330`.

The full TAR contained partial CMake/Ninja build directories and object files. To preserve source evidence without distributing unnecessary build caches, the project archive retains the reports, operation tables, environment/device records, all four configure logs, all four verbose build logs and compiler-cache snapshots for both runs. Each retained run directory has a `SHA256SUMS` file; all entries in both manifests were rechecked successfully.

The original member list and archive digest are recorded at:

- `artifacts/m2/archlinux/ORIGINAL-UPLOADED-TAR-MEMBERS.txt`
- `artifacts/m2/archlinux/ORIGINAL-UPLOADED-TAR-SHA256.txt`

## Run summaries

| Run | Host | Pass | Fail | Pending | Skipped | Overall | Exit |
|---|---|---:|---:|---:|---:|---|---:|
| `20261222T123640Z-45602` | Arch Linux x86_64 | 16 | 4 | 18 | 1 | FAIL | 1 |
| `20261222T123802Z-46330` | Arch Linux x86_64 | 16 | 4 | 18 | 1 | FAIL | 1 |

Both runs have 39 operations. Their `REPORT.json`, `REPORT.md` and `results.tsv` counts agree: 16 PASS, 4 FAIL, 18 PENDING and 1 SKIPPED. Both report exit code 1.

The operation names and status/detail/exit outcomes are identical between runs. Differences are the run-specific absolute paths and run IDs. No additional graphics/runtime evidence was produced in Run 2.

## Evidence files inspected

For **each** run directory, the following were directly inspected:

- `REPORT.md` — human-readable totals and operation table.
- `REPORT.json` — machine-readable operations, commands, statuses, exit codes and log pointers.
- `results.tsv` — tab-separated operation record, including `NOT_RUN` for children never launched.
- `environment.txt` — OS/kernel, GCC/G++, Clang/Clang++, CMake/Ninja, SDL3/Vulkan package versions, display variables, DRM nodes and installed package records.
- `vulkaninfo-summary.log` — actual Vulkan loader/device summary.
- `icd-manifests.txt` — detected Vulkan ICD manifest paths.
- `validation-layer-manifests.txt` — validation-layer manifest paths.
- `drm-permissions.txt` — DRM node permissions.
- `gcc-debug-configure.log`, `gcc-release-configure.log`, `clang-debug-configure.log`, `clang-release-configure.log` — fresh graphics configure results.
- `gcc-debug-build-verbose.log`, `gcc-release-build-verbose.log`, `clang-debug-build-verbose.log`, `clang-release-build-verbose.log` — actual compiler invocations and errors.
- `gcc-debug-compiler-cache.txt`, `gcc-release-compiler-cache.txt`, `clang-debug-compiler-cache.txt`, `clang-release-compiler-cache.txt` — CMake compiler identity cache entries.

### Compiler and dependency facts recorded by the Arch machine

- Arch Linux x86-64, kernel `7.3.8-arch1-1`.
- GCC/G++ 16.2.1 at `/usr/bin/gcc` and `/usr/bin/g++`.
- Clang/Clang++ 23.1.7 at `/usr/bin/clang` and `/usr/bin/clang++`.
- CMake 4.5.2, Ninja 1.13.2.
- SDL3 3.4.22, Vulkan pkg-config 1.4.370, Vulkan headers and loader.
- `glslc` 2026.5, SPIR-V Tools 2026.5, Khronos validation-layer manifest present.
- Intel ICD manifests present, DRM nodes `card1` and `renderD128` present.
- `vulkaninfo --summary` completed and enumerated Intel UHD Graphics (TGL GT2), vendor `0x8086`, device `0x9a78`, API 1.4.363, driver 26.3.1, UUID `8680789a-0100-0000-0002-000000000000` (UUID byte presentation follows the user's supplied device identity; the raw `vulkaninfo` file is authoritative).
- Both `WAYLAND_DISPLAY=wayland-1` and `DISPLAY=:0` were set in both runs.

### Partial build outputs

Each of the eight build directories (four per run) contains these compiled graphics/platform object files:

- `CMakeFiles/rhi_vulkan.dir/src/graphics/vulkan/vulkan_backend.cpp.o`
- `CMakeFiles/rhi_vulkan.dir/src/graphics/vulkan/vulkan_capability_report.cpp.o`
- `CMakeFiles/mengine_static.dir/src/graphics/vulkan/vulkan_context.cpp.o`
- `CMakeFiles/mengine_shared.dir/src/graphics/vulkan/vulkan_context.cpp.o`
- `CMakeFiles/mengine_static.dir/src/platform/sdl3_window.cpp.o`
- `CMakeFiles/mengine_shared.dir/src/platform/sdl3_window.cpp.o`

Thus the Vulkan adapter, M1 Vulkan context and SDL3 window translation units were compiled with the actual Arch dependencies in these partial builds. The `mengine_gpu_report` and `mengine_triangle` executables are absent in all eight partial build directories. Each build was stopped while compiling `examples/gpu_report/main.cpp`; a complete SDK link or executable link did not occur.

### Evidence not present in the supplied TAR

The archive does **not** contain:

- CTest XML or CTest logs.
- SDK installation logs or installed manifests.
- Static/shared downstream consumer logs.
- `mengine_gpu_report` headless JSON or runtime logs.
- SDL surface/swapchain runtime output.
- Vulkan validation runtime logs.
- GPU cleanup logs.
- `m1-direct-triangle-interactive.log`.

These stages were not reached in either run because all four builds failed before executables were linked. Their absence is not treated as a pass or as an independent source failure.

## Run comparison and M1 regression flag

Both reports list the same 39 operation names and the same status/outcome values; the two runs did not produce distinct GPU/runtime results.

The task description states that Run 2 was invoked with `MENGINE_RUN_M1_TRIANGLE=1`. However, neither archived `environment.txt` records this variable, so the archive alone does not independently prove the environment value was observed by the script. More importantly, both reports show `m1-direct-triangle` as `SKIPPED`, `exit_code=NOT_RUN`, and a command template containing `<mengine_triangle>` rather than an executed binary path. Neither run contains `m1-direct-triangle-interactive.log`, and `mengine_triangle` is absent from all partial build directories. Therefore the M1 triangle child process did **not** launch in either run. For Run 2, given the user-supplied flag setting, the correct interpretation is “requested but blocked by missing executable”, not “optional skip”.

The corrected verifier now records `MENGINE_RUN_M1_TRIANGLE` in `environment.txt`, labels a requested-but-unbuilt executable `BLOCKED / NOT_LAUNCHED`, and only labels the regression `SKIPPED` when it was not requested. A requested regression with an executable but no display is `CAPABILITY_LIMITED`.
