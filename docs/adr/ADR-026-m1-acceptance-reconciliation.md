# ADR-026: M1 acceptance — Intel Linux Vulkan vertical slice

**Status:** Accepted  
**Date:** 2026-12-21  
**Scope:** M1 only; no M2 authorization.

## Context

ADR-020 defines M1 as a proven SDL3/Vulkan vertical slice and requires at least one real Linux Vulkan hardware acceptance run. The final target-host and follow-up manual hardware results were supplied after the Debian development archive had been created.

## Evidence considered

The user reports that Arch Linux run `20261221T152430Z-74179` passed:

- GCC 16.2.1 Debug and Release graphics builds.
- Clang 23.1.7 Debug and Release graphics builds.
- Static/shared SDK outputs in all four configurations.
- CPU/C ABI/synthetic GPU-selection tests 16/16.
- Independent downstream static/shared consumers 4/4.
- Graphics core runtime tests 4/4.
- Shader compilation and Vulkan 1.1 SPIR-V validation.
- Physical Intel GPU selection, SDL surface and swapchain initialization, triangle frame rendering/presentation and EngineHost shutdown.
- Earlier automated validation results with zero Vulkan validation warnings and zero errors.

The user then manually launched the standalone integrated-GPU triangle application on the physical Intel Tiger Lake-LP GT2 (`8086:9a78`, UUID `8680789a010000000002000000000000`). They report that the triangle displayed, manual resizing worked, swapchain generations advanced 1 through 11, and the application shut down with `[INFO] [core] Engine shut down`.

The complete raw run folder was not present in the ZIP available to the Debian workspace. The evidence summaries in `artifacts/m1/archlinux/20261221T152430Z-74179/` are labelled as user-supplied and are not misrepresented as raw logs. The full target-host log directory remains on the user's Arch machine.

## Decision

**`M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`.**

The supplied results satisfy the formal requirements in ADR-020: GCC/Clang Debug/Release graphics builds, static/shared SDKs, independent downstream consumers, SDL3/Vulkan runtime integration, actual physical-hardware triangle presentation, resize/swapchain recreation, tests, validation-clean automated teardown and a real Linux Vulkan hardware run.

## Qualifications not elevated into M1 gates

1. Programmatic Wayland minimize was `CAPABILITY_LIMITED`; restore remains `PENDING`; the window-manager CTest was `SKIPPED` with return code 77. Resize and swapchain recreation independently passed automated and manual testing. ADR-020 does not require programmatic minimize/restore.
2. Physical AMD RADV and NVIDIA proprietary/NVK testing remain unverified. ADR-020 requires one real Linux Vulkan hardware run, met by the Intel system; multi-vendor physical testing remains additional qualification.
3. `dependencies/lock.json` remains `NOT_FROZEN` pending immutable source identities, checksums and license inspection. This is an independent supply-chain qualification.
4. No screenshot was supplied. The formal ADR-020 acceptance criteria do not make a screenshot a separate blocker.
5. The full original Arch logs were not available to the Debian workspace at packaging time; the run ID and user-supplied result summaries are preserved with explicit provenance.

## Consequences

M1 is accepted for the Intel Linux Vulkan vertical slice. The project may treat M1's formal vertical-slice scope as complete. Remaining qualifications are tracked separately; they do not authorize implementation of M2 by themselves.
