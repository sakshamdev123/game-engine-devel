# MEngine M1 Baseline + M2 Increment 2 Failure-Reconciled Development Archive

This source archive preserves the accepted M1 implementation/evidence, the frozen Phase 0.1 planning package, the approved/conformance-audited M2 planning package, Increment 1 portable RHI contracts and Increment 2 Vulkan adapter/capability-report source. M2 remains in progress and not accepted.

## M1 baseline preserved

- Accepted M1 direct Vulkan 1.1 triangle renderer, SDL3 window/input, EngineHost and public C/C++ API.
- Static/shared SDK, CMake package configuration, tests, examples and M1 acceptance record.
- Exact accepted archive at `artifacts/m1/frozen/MEngine-M1-ArchLinux.zip`, SHA-256 `be5927b242223422a99b90912afe9d53f4245fe8af5ec9572fe7da6c1ae3ef4e`.
- Original Phase 0.1 planning package: 53 files, all matching the per-file SHA-256 manifest.
- The direct M1 Vulkan context and triangle example were byte-compared against the embedded accepted M1 archive and are unchanged. `dependencies/lock.json` also matches the embedded M1 archive exactly and remains `NOT_FROZEN`.

## M2 Increment 1

- Portable common RHI headers under `include/mengine/rendering/`.
- Synthetic device-selection, request-evaluation, capability JSON and public-header isolation tests.
- Increment 1 Arch verification script and prior CPU verification evidence.

## M2 Increment 2 source

- Internal backend target `rhi_vulkan`.
- Vulkan 1.1 instance, physical-device, feature, extension, queue, memory, format, limit and surface capability discovery.
- Vendor-neutral GPU selection, Required-feature validation, logical-device and queue creation.
- SDL3 Vulkan surface-provider bridge.
- Runtime `mengine_gpu_report` CLI, schema-v1 JSON serializer and schema.
- Swapchain create/query/destroy smoke operation (no image acquisition, command submission or frame presentation).
- Corrected handling for the supplied `DeviceRejection::priority` compiler defect, JSON signedness warning, loader false-negative detector, blocked downstream reports, SDL skip status and CTest JUnit skipped-case accounting.
- No Increment 3 source is included.

## Supplied Arch failure evidence

The actual user-supplied run `20261222T114109Z-37334` is preserved under `artifacts/m2/archlinux/20261222T114109Z-37334/`. Original archive SHA-256: `8b64d16f0720bdc2e645dc0729baf3922a11c1c9d8993907efb2441c28d6710a`. It reported 15 PASS, 6 FAIL and 2 SKIPPED. The failure diagnosis and corrections are documented in `docs/m2/increments/INCREMENT_02_FAILURE_ANALYSIS.md` and the evidence directory's `RECONCILIATION.md/.json`. No CTest, consumer, MEngine GPU report, surface/swapchain, validation or cleanup logs existed in the supplied run because all four graphics builds stopped at the same compiler error.

## Debian development evidence

- Latest core-only GCC 14.2 and Clang 17 Debug/Release builds: 10/10 CTests each (40/40 total).
- Eight independent static/shared installed consumer configure/build/run combinations passed.
- CMake preset, shell syntax, public-header isolation and JSON/schema checks passed.
- Graphics-enabled configure was attempted but stopped because SDL3 development package metadata is unavailable. Vulkan development headers and `/dev/dri` are absent. No Vulkan/SDL translation unit was compiled on Debian and no GPU runtime result is claimed.
- Logs, CTest XML, SDK manifests and command ledger are under `artifacts/m2/failure-reconciliation/debian/20261222T115604Z/`.
- `artifacts/m2/archlinux/20261222T120909Z-3440/` is a Debian host-guard result only (expected exit code 2), not an Arch build.

## Dependencies and scope

- No new mandatory third-party dependency was introduced.
- `dependencies/lock.json` remains `NOT_FROZEN` and byte-for-byte unchanged.
- No Git commits, branches, remotes or GitHub operations were performed.
- Build caches, object files, SDK staging prefixes, consumer build trees and temporary binaries are excluded. Logs, CTest XML, manifests, raw supplied operation logs and report provenance are retained.
