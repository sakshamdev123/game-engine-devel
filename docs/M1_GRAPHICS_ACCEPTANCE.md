# M1 graphics runtime acceptance — final result

## Formal acceptance decision

**`M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`**

The criteria are taken from `planning/adr/ADR-020-m1-vertical-slice.md`: SDL3 window and input integration, Vulkan initialization, triangle rendering, resize/swapchain recreation, diagnostic logging, validation-clean GPU cleanup, unit/integration tests, static/shared SDKs, and independent GCC/Clang external consumers, with at least one real Linux Vulkan hardware acceptance run.

The user reports that all formal requirements passed on the physical Arch Linux machine in run `20261221T152430Z-74179`, followed by a standalone manual Intel triangle and resize run. Results are recorded in `artifacts/m1/M1_VERIFICATION_REPORT.md`.

## Target-host automated results (user supplied)

- GCC 16.2.1 Debug and Release graphics builds: pass.
- Clang 23.1.7 Debug and Release graphics builds: pass.
- Static/shared SDK variants across all four configurations: pass.
- CPU/C ABI/synthetic GPU policy: 16/16 passed.
- Independent static/shared downstream consumers: 4/4 passed.
- Graphics core runtime tests: 4/4 passed.
- Shader compilation and SPIR-V validation for Vulkan 1.1: passed.
- Earlier automated Vulkan validation output: zero warnings and zero errors.
- Physical Intel GPU selected; SDL surface/swapchain initialized; triangle rendered/presented; EngineHost shutdown completed.

## Intel hardware identity (user supplied)

- Intel Tiger Lake-LP GT2 UHD Graphics G4.
- PCI vendor/device IDs: `0x8086:0x9a78`.
- UUID: `8680789a010000000002000000000000`.
- Intel Mesa Vulkan driver `26.3.1`, kernel driver `i915`.
- Physical-device Vulkan API `1.4.363`; loader and Khronos validation layer `1.4.370`.
- Integrated preference honored; graphics and presentation queue family `0`.

## Manual triangle and resize result (user supplied)

Command:

```bash
./artifacts/m1/archlinux/20261221T152430Z-74179/build/gcc-debug-graphics/mengine_triangle --gpu integrated
```

The user confirmed an actual visible MEngine triangle. Manual resize worked. Swapchain generations advanced from `1` through `11`. Observed extents included `319 × 364`, `307 × 357`, `631 × 357`, `638 × 364` and `1366 × 768`. The application closed with:

```text
[INFO] [core] Engine shut down
```

This entry is a structured transcription of the user's report, not raw captured stdout/stderr. No screenshot was supplied. The zero-validation-warning/error result belongs to the earlier automated run, not the manual standalone summary.

## Compositor-dependent minimize/restore result

- Minimize: `CAPABILITY_LIMITED` under the Wayland compositor.
- Restore: `PENDING`; no minimized state was observed first.
- Window-manager CTest: `SKIPPED` (return code 77).

This does not invalidate the verified resize and swapchain path. ADR-020 does not specify programmatic minimize/restore as an M1 acceptance condition.

## Evidence availability

The user identified the full Arch evidence path as `artifacts/m1/archlinux/20261221T152430Z-74179/`. The raw directory was not present in the latest archive mounted in the Debian workspace. The matching folder in this archive contains only `USER_SUPPLIED_RESULTS.md`, `manual-standalone-run-summary.md` and `RAW_EVIDENCE_AVAILABILITY.md`, which clearly distinguish supplied summaries from raw tool logs. Preserve the original target-machine logs; do not treat the summary files as their replacements.

## Separate qualifications

- Physical AMD RADV: unverified.
- Physical NVIDIA proprietary/NVK: unverified.
- Programmatic Wayland minimize/restore: capability-limited/pending as above.
- `dependencies/lock.json`: `NOT_FROZEN` until immutable source identity, checksums and license qualification are complete.
- Screenshot: not supplied.

These are separate platform/vendor/supply-chain evidence items. They do not create additional M1 gates beyond ADR-020.
