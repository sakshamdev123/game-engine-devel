# MEngine M1 Baseline + M2 Increment 2 Development Archive Contents

This archive preserves the accepted M1 source/evidence, the complete frozen Phase 0.1 package, the approved/conformance-audited M2 planning package, Increment 1 portable RHI contracts and Increment 2 Vulkan adapter/capability-report source. M2 remains in progress and not accepted.

## M1 baseline preserved

- Accepted M1 direct Vulkan 1.1 triangle renderer, SDL3 window/input, EngineHost and public C/C++ API.
- Static/shared SDK, CMake package configuration, tests, examples and accepted M1 acceptance record.
- Exact accepted archive under `artifacts/m1/frozen/` with SHA-256 `be5927b242223422a99b90912afe9d53f4245fe8af5ec9572fe7da6c1ae3ef4e`.
- Original Phase 0.1 architecture package: 53 files, verified against the per-file manifest, unchanged.

The M1 direct renderer source `src/graphics/vulkan/vulkan_context.cpp` remains unchanged. The existing SDL3 platform class gains a private Vulkan surface-provider implementation used by the RHI adapter; the direct M1 renderer continues to use the same platform window/input path.

## M2 planning and Increment 1

- Corrected M2 scope, RHI/render-graph architecture, implementation plan, acceptance criteria, regression strategy, risk/dependency assessment, conformance matrix and ADR-027 through ADR-030.
- Increment 1 public RHI contracts under `include/mengine/rendering/`, synthetic tests and previous build evidence.

## M2 Increment 2 source

- Internal backend target `rhi_vulkan`.
- Vulkan 1.1 instance, physical-device/queue/format/memory/feature/extension/surface capability discovery.
- Vendor-neutral GPU selection and required-feature evaluation; split graphics/presentation queue families.
- Logical-device and actual queue creation, typed queue topology/presentation-capability extensions.
- SDL3 Vulkan extension/surface provider bridge.
- Runtime `mengine_gpu_report` CLI and schema-v1 JSON serializer/schema.
- Synthetic JSON fixture and CPU serializer/validation tests.
- Non-privileged Arch Increment 2 graphics build, SDK consumer, GPU report and runtime verification script.

The Increment 2 report command is source-implemented. The Debian environment used for this package lacks SDL3 and Vulkan development headers, so the new Vulkan/SDL translation units have not been compiled here. The checked-in JSON example is synthetic, not a physical GPU report. No actual Arch build or physical GPU run is claimed by this archive.

## New verification evidence

`artifacts/m2/increment-02/` contains Debian 13 environment/toolchain information, GCC 14.2 and Clang 17 Debug/Release core-only configure/build logs, CTest text/XML, install logs/manifests, eight external static/shared consumer configure/build/run logs, JSON fixture and schema validation, graphics configure dependency blocker, CMake/compiler identities, and the Arch script syntax/host-guard evidence. The Arch guard report correctly identifies Debian and returns the expected non-Arch exit code.

`scripts/archlinux_m2_increment02_verify.sh` writes future actual target results to `artifacts/m2/archlinux/<UTC-run-id>/`. That directory does not contain an Arch runtime result from this workspace.

## Dependencies and scope

- Existing system dependencies only; no mandatory third-party dependency was added.
- `dependencies/lock.json` remains `NOT_FROZEN` and unchanged.
- No Increment 3–13 implementation is included.
- No Git/GitHub operations were performed; Git history is not needed for this source-only handoff.
- Build caches, object files, staging prefixes and temporary binaries are excluded.


## Increment 2 failure reconciliation

- `docs/m2/increments/INCREMENT_02_FAILURE_ANALYSIS.md` records the user-reported Arch 15/6/2 summary and the missing per-operation evidence.
- `artifacts/m2/failure-reconciliation/debian/` contains fresh Debian-only core test and downstream consumer evidence.
- No raw Arch run `20261222T101917Z-30908` is included because it was not supplied to this workspace.
