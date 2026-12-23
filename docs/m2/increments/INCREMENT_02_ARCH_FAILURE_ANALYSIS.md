# Increment 2 — Arch Failure Analysis and Run Comparison

## Evidence basis

This analysis uses the user-supplied `MEngine-M2-Increment02-Arch-Evidence.tar.gz`, SHA-256 `463d9add83057d6d0326d0ddca2ad08a22c965c7bee9925862decbfd89b90a77`. The archive contains the two runs `20261222T123640Z-45602` and `20261222T123802Z-46330`. See [the evidence inventory](INCREMENT_02_ARCH_EVIDENCE_INVENTORY.md) for file-by-file scope and missing artifacts.

The report summary, JSON operation table, TSV operation table, and per-operation logs were cross-checked. Each report lists 39 operations and agrees on **16 PASS, 4 FAIL, 18 PENDING, 1 SKIPPED** (19 non-passing operations). Both scripts exited 1.

## All four failed operations, in both runs

These are eight failed build invocations across the two runs. They share one source-level root cause, demonstrated by all eight compiler diagnostics; they are not eight independent defects.

| Failure identifier | Run | Test/operation | Environment/compiler | Exact command | Exit | Evidence path and diagnostic | Root cause | Classification | Correction | Regression test | Status |
|---|---|---|---|---|---:|---|---|---|---|---|---|
| `Run 1-gcc-debug` | Run 1 | `gcc-debug-build` | Arch x86-64 / GCC 16.2.1 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123640Z-45602/build/gcc-debug --verbose -j2` | 1 | `artifacts/m2/archlinux/20261222T123640Z-45602/gcc-debug-build-verbose.log` — GCC: `Sdl3Window` was not declared; compiler suggests `mengine::platform::Sdl3Window`. | Unqualified `Sdl3Window` used outside namespace `mengine::platform`; declaration is in `src/platform/sdl3_window.hpp`. | Source | Use `mengine::platform::Sdl3Window`. | Fresh graphics-enabled build in the corresponding compiler/configuration; ensure report and triangle examples link. | FIXED IN SOURCE — ARCH REBUILD PENDING |
| `Run 1-gcc-release` | Run 1 | `gcc-release-build` | Arch x86-64 / GCC 16.2.1 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123640Z-45602/build/gcc-release --verbose -j2` | 1 | `artifacts/m2/archlinux/20261222T123640Z-45602/gcc-release-build-verbose.log` — GCC: `Sdl3Window` was not declared; compiler suggests `mengine::platform::Sdl3Window`. | Unqualified `Sdl3Window` used outside namespace `mengine::platform`; declaration is in `src/platform/sdl3_window.hpp`. | Source | Use `mengine::platform::Sdl3Window`. | Fresh graphics-enabled build in the corresponding compiler/configuration; ensure report and triangle examples link. | FIXED IN SOURCE — ARCH REBUILD PENDING |
| `Run 1-clang-debug` | Run 1 | `clang-debug-build` | Arch x86-64 / Clang 23.1.7 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123640Z-45602/build/clang-debug --verbose -j2` | 1 | `artifacts/m2/archlinux/20261222T123640Z-45602/clang-debug-build-verbose.log` — Clang: `unknown type name 'Sdl3Window'`; compiler suggests `mengine::platform::Sdl3Window`. | Unqualified `Sdl3Window` used outside namespace `mengine::platform`; declaration is in `src/platform/sdl3_window.hpp`. | Source | Use `mengine::platform::Sdl3Window`. | Fresh graphics-enabled build in the corresponding compiler/configuration; ensure report and triangle examples link. | FIXED IN SOURCE — ARCH REBUILD PENDING |
| `Run 1-clang-release` | Run 1 | `clang-release-build` | Arch x86-64 / Clang 23.1.7 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123640Z-45602/build/clang-release --verbose -j2` | 1 | `artifacts/m2/archlinux/20261222T123640Z-45602/clang-release-build-verbose.log` — Clang: `unknown type name 'Sdl3Window'`; compiler suggests `mengine::platform::Sdl3Window`. | Unqualified `Sdl3Window` used outside namespace `mengine::platform`; declaration is in `src/platform/sdl3_window.hpp`. | Source | Use `mengine::platform::Sdl3Window`. | Fresh graphics-enabled build in the corresponding compiler/configuration; ensure report and triangle examples link. | FIXED IN SOURCE — ARCH REBUILD PENDING |
| `Run 2-gcc-debug` | Run 2 | `gcc-debug-build` | Arch x86-64 / GCC 16.2.1 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/gcc-debug --verbose -j2` | 1 | `artifacts/m2/archlinux/20261222T123802Z-46330/gcc-debug-build-verbose.log` — GCC: `Sdl3Window` was not declared; compiler suggests `mengine::platform::Sdl3Window`. | Unqualified `Sdl3Window` used outside namespace `mengine::platform`; declaration is in `src/platform/sdl3_window.hpp`. | Source | Use `mengine::platform::Sdl3Window`. | Fresh graphics-enabled build in the corresponding compiler/configuration; ensure report and triangle examples link. | FIXED IN SOURCE — ARCH REBUILD PENDING |
| `Run 2-gcc-release` | Run 2 | `gcc-release-build` | Arch x86-64 / GCC 16.2.1 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/gcc-release --verbose -j2` | 1 | `artifacts/m2/archlinux/20261222T123802Z-46330/gcc-release-build-verbose.log` — GCC: `Sdl3Window` was not declared; compiler suggests `mengine::platform::Sdl3Window`. | Unqualified `Sdl3Window` used outside namespace `mengine::platform`; declaration is in `src/platform/sdl3_window.hpp`. | Source | Use `mengine::platform::Sdl3Window`. | Fresh graphics-enabled build in the corresponding compiler/configuration; ensure report and triangle examples link. | FIXED IN SOURCE — ARCH REBUILD PENDING |
| `Run 2-clang-debug` | Run 2 | `clang-debug-build` | Arch x86-64 / Clang 23.1.7 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/clang-debug --verbose -j2` | 1 | `artifacts/m2/archlinux/20261222T123802Z-46330/clang-debug-build-verbose.log` — Clang: `unknown type name 'Sdl3Window'`; compiler suggests `mengine::platform::Sdl3Window`. | Unqualified `Sdl3Window` used outside namespace `mengine::platform`; declaration is in `src/platform/sdl3_window.hpp`. | Source | Use `mengine::platform::Sdl3Window`. | Fresh graphics-enabled build in the corresponding compiler/configuration; ensure report and triangle examples link. | FIXED IN SOURCE — ARCH REBUILD PENDING |
| `Run 2-clang-release` | Run 2 | `clang-release-build` | Arch x86-64 / Clang 23.1.7 | `cmake --build /home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T123802Z-46330/build/clang-release --verbose -j2` | 1 | `artifacts/m2/archlinux/20261222T123802Z-46330/clang-release-build-verbose.log` — Clang: `unknown type name 'Sdl3Window'`; compiler suggests `mengine::platform::Sdl3Window`. | Unqualified `Sdl3Window` used outside namespace `mengine::platform`; declaration is in `src/platform/sdl3_window.hpp`. | Source | Use `mengine::platform::Sdl3Window`. | Fresh graphics-enabled build in the corresponding compiler/configuration; ensure report and triangle examples link. | FIXED IN SOURCE — ARCH REBUILD PENDING |

The diagnostic is at `examples/gpu_report/main.cpp:158`. GCC emits a secondary `window was not declared` diagnostic after the first name-resolution failure; that is cascading, not a second defect. Clang reports the namespace-qualified suggestion explicitly. The `rhi_vulkan` adapter, M1 Vulkan context and SDL3 window translation-unit object files were emitted in all eight partial build directories, but the complete build stopped at the GPU report example. Neither `mengine_gpu_report` nor `mengine_triangle` executable exists in any of the eight captured directories. Thus configure passed but the complete build/link did not.

## All 19 PENDING/SKIPPED operations per run

| Operation(s) | Count | Raw status | Exact evidence-supported reason | Classification / interpretation |
|---|---:|---|---|---|
| `gcc-debug-ctest`, `gcc-release-ctest`, `clang-debug-ctest`, `clang-release-ctest` | 4 | PENDING | Each corresponding build failed; `results.tsv` records `NOT_RUN`, no CTest child process or CTest XML/log exists. | BLOCKED by build prerequisite; no test result. |
| `gcc-debug-install`, `gcc-release-install`, `clang-debug-install`, `clang-release-install` | 4 | PENDING | The respective builds failed; install commands were not launched (`NOT_RUN`). | BLOCKED by build prerequisite; no install result. |
| `gcc-debug-consumer-static`, `gcc-release-consumer-static`, `clang-debug-consumer-static`, `clang-release-consumer-static` | 4 | PENDING | SDK install was not reached; consumer configure commands were not launched (`NOT_RUN`). | BLOCKED downstream; not independent consumer failures. |
| `gcc-debug-consumer-shared`, `gcc-release-consumer-shared`, `clang-debug-consumer-shared`, `clang-release-consumer-shared` | 4 | PENDING | SDK install was not reached; consumer configure commands were not launched (`NOT_RUN`). | BLOCKED downstream; not independent consumer failures. |
| `gpu-report-headless` | 1 | PENDING | GCC Debug did not link `mengine_gpu_report`; no report process was launched (`NOT_RUN`). | BLOCKED by build prerequisite; no headless runtime result. |
| `gpu-report-surface` | 1 | PENDING | Both `WAYLAND_DISPLAY=wayland-1` and `DISPLAY=:0` were present, but the report executable was absent; no process was launched (`NOT_RUN`). | BLOCKED by build prerequisite; not a Wayland capability limitation. |
| `m1-direct-triangle` | 1 | SKIPPED in both raw reports | Report contains a command template with `<mengine_triangle>`, `exit_code=NOT_RUN`, and no `m1-direct-triangle-interactive.log`; the executable is absent from all partial build directories. | Run 1: reported optional skip (environment file does not record the flag, so exact requested state is not independently recorded). Run 2: user states the opt-in was set; because executable was absent, it should be BLOCKED/NOT_LAUNCHED, not SKIPPED. No M1 child ran in either run. |

The first 16 rows above are 4 CTest + 4 installs + 8 consumers. Adding the two GPU report modes and one M1 regression yields 19 non-passing operations. These are consequences of the build stopping before linking, not nineteen independent defects.

## Run 1 versus Run 2

| Comparison | Run 1 | Run 2 | Finding |
|---|---|---|---|
| Run ID | `20261222T123640Z-45602` | `20261222T123802Z-46330` | Two separate Arch attempts. |
| Overall | 16 PASS / 4 FAIL / 18 PENDING / 1 SKIPPED | 16 PASS / 4 FAIL / 18 PENDING / 1 SKIPPED | Identical counts and overall failure. |
| Operation names/statuses/details/exit results | 39 operations | 39 operations | Identical after excluding run-specific absolute paths. |
| Compiler builds | Four fail at `Sdl3Window` name lookup | Same four fail at same line | Same single source defect. |
| Vulkan backend objects | Both Vulkan backend `.o` files present in each config | Same | Backend translation units compiled, but the full targets did not link. |
| GPU report executable | Absent | Absent | No headless or surface command launched. |
| M1 triangle regression | Report says skipped; command not launched | User says `MENGINE_RUN_M1_TRIANGLE=1`; raw report still says skipped and no child launched | Flag value was not recorded; the archived results cannot prove the old script read it. The absent executable independently proves it could not launch. |

### Was `MENGINE_RUN_M1_TRIANGLE=1` read in Run 2?

The user's run description says the variable was set for Run 2. However, `environment.txt` in both runs does not contain `MENGINE_RUN_M1_TRIANGLE`; the run archive does not include a copy of the verifier source used at that time. The raw result still reports the operation as `SKIPPED` and writes a command template, not a launched command. Therefore the evidence cannot prove whether the old script read the variable. It **does** prove the triangle process did not launch: the executable is absent, the recorded exit is `NOT_RUN`, and the interactive log is absent. The correction is to capture the variable in environment metadata and classify a requested-but-unbuilt executable as `BLOCKED / NOT_LAUNCHED`.

## Evidence-backed correction

1. `examples/gpu_report/main.cpp:158`: qualify `Sdl3Window` as `mengine::platform::Sdl3Window`. This exact namespace matches the declaration in `src/platform/sdl3_window.hpp` and the compiler diagnostics.
2. `scripts/archlinux_m2_increment02_verify.sh`: capture `MENGINE_RUN_M1_TRIANGLE`; branch the requested regression into `SKIPPED` only when unset, `BLOCKED` when requested but the binary is absent, `CAPABILITY_LIMITED` when requested/built but no display is configured, and actual timed execution only when requested, built and display-configured.
3. Preserve `NOT_LAUNCHED` separately from a numeric child-process exit code, and keep the original command, exit and log for launched operations.
4. The gate is covered by `tests/scripts/test_m1_triangle_gate.sh` for all four states.

## What remains unverified

No CTest, SDK install/consumer, headless GPU report, SDL surface, swapchain, validation, cleanup, or M1 interactive logs exist in either supplied run because the build failed first. The source correction is present in this package but cannot be graphics-compiled in the Debian development workspace (SDL3 CMake/pkg-config metadata and Vulkan development headers are absent). It must be verified by a new Arch run.


## Final verifier classification rules

The verifier's final refinement keeps the status categories distinct:

- `SKIPPED`: only an optional operation deliberately not requested, such as the M1 direct-triangle regression when `MENGINE_RUN_M1_TRIANGLE=0`.
- `BLOCKED`: a required executable/tool or prior build/install prerequisite is missing; the child is recorded `NOT_LAUNCHED`.
- `CAPABILITY_LIMITED`: only when observed environment evidence shows an unavailable display, validation layer or physical DRM node.
- `NOT_APPLICABLE`: an optional Increment 2-external check, such as `spirv-val` availability when the shader-tool increment is not in scope; it remains visible but does not count as skipped/pending.
- `FAIL`: a required launched command fails, a configured display fails SDL/Vulkan initialization, or a validation/swapchain operation returns an error.

A new verifier run is still required on Arch after the namespace fix. These classification refinements have only been exercised with shell/gate tests and the Debian host guard, not a full Arch run.
