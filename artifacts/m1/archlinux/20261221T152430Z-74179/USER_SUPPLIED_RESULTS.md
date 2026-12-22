# User-supplied Arch Linux M1 run results

**Run ID:** `20261221T152430Z-74179`  
**Host:** user's physical Arch Linux x86-64 system  
**Provenance:** facts/results supplied directly by the user; not executed or independently queried by the Debian workspace.

## Graphics build matrix

| Compiler | Configuration | Result |
|---|---|---|
| GCC 16.2.1 | Debug | PASS — graphics-enabled static/shared SDK, SDL3, Vulkan renderer, triangle and graphics tests |
| GCC 16.2.1 | Release | PASS — graphics-enabled static/shared SDK, SDL3, Vulkan renderer, triangle and graphics tests |
| Clang 23.1.7 | Debug | PASS — graphics-enabled static/shared SDK, SDL3, Vulkan renderer, triangle and graphics tests |
| Clang 23.1.7 | Release | PASS — graphics-enabled static/shared SDK, SDL3, Vulkan renderer, triangle and graphics tests |

Other results supplied:

- CPU/C ABI/synthetic GPU-selection: 16/16 passed.
- Independent static/shared downstream SDK consumers: 4/4 passed.
- Graphics core runtime tests: 4/4 passed.
- Shader compilation: passed.
- SPIR-V validation for Vulkan 1.1: passed.
- Actual Intel physical GPU selection, SDL surface/swapchain setup, triangle frame rendering/presentation and engine shutdown: passed.
- Earlier full automated validation results: zero warnings and zero errors.

## Physical device

- Intel Tiger Lake-LP GT2 UHD Graphics G4 / Intel UHD Graphics (TGL GT2).
- Vendor `0x8086`, device `0x9a78`.
- UUID `8680789a010000000002000000000000`.
- Intel Mesa Vulkan driver `26.3.1`; kernel driver `i915`.
- Physical-device API `1.4.363`; loader API `1.4.370`; Khronos validation layer `1.4.370`.
- Graphics queue family `0`; presentation queue family `0`.
- Integrated preference honoured.

## Provenance limitation

The original target-host directory named by the user was not included in the latest ZIP mounted in the Debian workspace. This file records the results as supplied; it is not a substitute for the original raw configure/build/CTest/Vulkan logs. No log contents, screenshots or measurements have been fabricated.
