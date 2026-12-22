# Debian M2 Increment 2 Failure-Reconciliation Verification

**Environment:** Debian GNU/Linux 13 x86-64; kernel `6.18.64`; GCC/G++ 14.2.0; Clang/Clang++ 17.0.0; CMake 3.31.6; Ninja 1.12.1.  
**Graphics:** disabled (`MENGINE_BUILD_GRAPHICS=OFF`) because SDL3 development metadata/headers and Vulkan headers are unavailable. No Vulkan translation unit was compiled.

| Compiler | Configuration | Static/shared build | CTest | Installed consumers |
|---|---|---|---:|---|
| GCC 14.2.0 | Debug | Pass | 9/9 | Static and shared pass |
| GCC 14.2.0 | Release | Pass | 9/9 | Static and shared pass |
| Clang 17.0.0 | Debug | Pass | 9/9 | Static and shared pass |
| Clang 17.0.0 | Release | Pass | 9/9 | Static and shared pass |

**Totals:** 36/36 CTests; 8/8 independently installed downstream consumer configure/build/run combinations.

Exact configure/build/CTest/install/consumer logs, compiler cache selections, CTest XML and environment record are retained alongside this summary. This is Debian CPU-only verification, not Arch graphics verification.
