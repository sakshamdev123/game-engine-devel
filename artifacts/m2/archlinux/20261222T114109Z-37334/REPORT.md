# MEngine M2 Increment 2 — Verification Report

- Run ID: 20261222T114109Z-37334
- Host: Arch Linux (x86_64)
- Arch host guard: PASS
- PASS operations: 15
- FAIL operations: 6
- SKIPPED/PENDING operations: 2
- Overall: FAIL
- Script exit code: 1

| Status | Operation | Detail |
|---|---|---|
| PASS | host | Arch Linux x86_64 detected |
| PASS | toolchain | GCC, Clang, CMake, Ninja and Python are available |
| PASS | sdl3 | SDL3 3.4.22 |
| PASS | vulkan | Vulkan 1.4.370 |
| PASS | vulkan-headers | Vulkan headers present |
| FAIL | vulkan-loader | Vulkan loader shared library not found by ldconfig |
| PASS | shader-tool | Shader compiler available |
| PASS | spirv-val | SPIR-V validator available |
| PASS | vulkaninfo | vulkaninfo --summary completed |
| PASS | icd-manifests | ICD manifests found; contents preserved |
| PASS | validation-layer | Khronos validation layer manifest found |
| PASS | drm | DRM nodes listed; see drm-permissions.txt |
| PASS | gcc-debug-configure | Fresh graphics-enabled CMake configuration; compiler cache captured |
| FAIL | gcc-debug-build | See gcc-debug-build-verbose.log |
| PASS | gcc-release-configure | Fresh graphics-enabled CMake configuration; compiler cache captured |
| FAIL | gcc-release-build | See gcc-release-build-verbose.log |
| PASS | clang-debug-configure | Fresh graphics-enabled CMake configuration; compiler cache captured |
| FAIL | clang-debug-build | See clang-debug-build-verbose.log |
| PASS | clang-release-configure | Fresh graphics-enabled CMake configuration; compiler cache captured |
| FAIL | clang-release-build | See clang-release-build-verbose.log |
| FAIL | gpu-report-headless | GPU report executable missing from GCC Debug build |
| SKIPPED | gpu-report-surface | No display variables or GPU report executable |
| SKIPPED | m1-direct-triangle | Set MENGINE_RUN_M1_TRIANGLE=1 in a graphical session to run the interactive M1 regression |

Individual command logs and CTest XML are retained in this run directory.
Skipped operations are not passes. A run with skips is INCOMPLETE and exits 3 when there are no failures.
A headless report does not establish presentation compatibility. A physical-device result requires actual loader/ICD enumeration.
