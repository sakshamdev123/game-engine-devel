# M1 Accepted Baseline Freeze Record

**Frozen label:** `M1 ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`  
**Source version:** `0.1.0`  
**Freeze tag:** `mengine-m1-accepted`  
**Baseline import commit:** `707b95291fe1340bac8e4ec29f560ce520f46d46`  
**Original accepted archive:** `MEngine-M1-ArchLinux.zip`  
**Original accepted archive SHA-256:** `be5927b242223422a99b90912afe9d53f4245fe8af5ec9572fe7da6c1ae3ef4e`

## 1. Baseline integrity

The accepted archive was present in the workspace and its actual SHA-256 was recomputed. It matched the previously recorded digest exactly. The archive passed `unzip -t` before extraction. The extracted `MEngine-M1/` project was used as the content of a new Git repository because the accepted archive did not contain a `.git` directory or earlier Git history.

The repository's first commit is an import snapshot, not a reconstructed development history. The annotated tag `mengine-m1-accepted` points to that import commit. M2 planning files are added after that tag; no M1 implementation file is changed by the M2 planning commit.

Tag object: `80fd92add9a965e92a056cea89d72fbea1885925`  
Tagged commit: `707b95291fe1340bac8e4ec29f560ce520f46d46`

To verify in the repository:

```bash
git show --no-patch --format=fuller mengine-m1-accepted
git rev-parse mengine-m1-accepted^{commit}
git status --short
sha256sum /path/to/MEngine-M1-ArchLinux.zip
```

## 2. Acceptance sources retained

- Formal criteria: `planning/adr/ADR-020-m1-vertical-slice.md`.
- Final reconciliation: `docs/adr/ADR-026-m1-acceptance-reconciliation.md`.
- Full M1 report: `artifacts/m1/M1_VERIFICATION_REPORT.md`.
- Machine-readable acceptance record: `artifacts/m1/M1_ACCEPTANCE.json`.
- Feature summary: `FEATURE_STATUS.md`.
- Arch guide and evidence provenance: `docs/ARCH_LINUX_M1.md`, `artifacts/m1/archlinux/20261221T152430Z-74179/`.
- Debian-only development records: `artifacts/m1/workspace-core-final/`, `artifacts/m1/workspace-resume-final/`, and `artifacts/m1/workspace-final-runtime-robustness/`.
- Historical Arch-script host-guard records remain labelled as Debian executions, not Arch test runs.

The original raw Arch run directory was not included in the accepted archive mounted in the Debian workspace. The user-supplied run ID and test summaries are preserved with provenance labels. No raw logs, screenshot or direct terminal capture have been fabricated.

## 3. Verified matrix retained

### Arch Linux target-host results supplied by the user

| Configuration | Reported outcome |
|---|---|
| GCC 16.2.1 Debug, graphics | Passed; static/shared SDK and graphics targets |
| GCC 16.2.1 Release, graphics | Passed; static/shared SDK and graphics targets |
| Clang 23.1.7 Debug, graphics | Passed; static/shared SDK and graphics targets |
| Clang 23.1.7 Release, graphics | Passed; static/shared SDK and graphics targets |
| CPU/C ABI/synthetic GPU policy | 16/16 passed |
| Independent static/shared downstream consumers | 4/4 passed |
| Graphics core runtime | 4/4 passed |
| Shader compilation and Vulkan 1.1 SPIR-V validation | Passed |

### Intel physical-device result supplied by the user

- Device: Intel Tiger Lake-LP GT2 UHD Graphics G4.
- PCI vendor/device IDs: `0x8086:0x9a78`.
- Device UUID: `8680789a010000000002000000000000`.
- Driver: Intel Mesa Vulkan `26.3.1`; kernel driver `i915`.
- Physical-device Vulkan API: `1.4.363`; loader and Khronos validation layer reported `1.4.370`.
- Graphics and presentation queues: family `0` / family `0`.
- Triangle presentation: manually verified.
- Manual resize: verified; swapchain generations advanced from `1` through `11`.
- Engine shutdown: manually verified.
- Earlier automated validation output: zero warnings and zero errors.

### Debian development results, kept separate

Debian 13 x86-64 with GCC 14.2 and Clang 17: core-only Debug/Release builds, static/shared SDKs, CPU/C ABI/synthetic-policy tests and four separate downstream consumers passed. The Debian workspace did not perform the Arch graphics matrix or physical GPU tests.

## 4. Qualifications intentionally outside accepted M1 scope

- Wayland programmatic minimize: `CAPABILITY_LIMITED`.
- Wayland restore: `PENDING`; the automated window-manager test was `SKIPPED (77)`.
- Physical AMD RADV GPU: unverified.
- Physical NVIDIA proprietary/NVK GPU: unverified.
- `dependencies/lock.json`: `NOT_FROZEN`; immutable source identity, digests and licence qualification remain outstanding.
- A triangle screenshot was not supplied.
- The original raw Arch run directory is not present in this source snapshot; the user-provided summaries are retained with explicit provenance.

These qualifications are not retroactive M1 acceptance gates under ADR-020. The accepted M1 baseline remains accepted.

## 5. Dependency lock state

`dependencies/lock.json` remains exactly `NOT_FROZEN`. The M1 acceptance and M2 planning work do not infer immutable revisions, package hashes, source archive digests or licence approvals from successful builds or reported package versions.

## 6. Freeze scope

The Git tag freezes the full source snapshot and documentation contained in the accepted archive. Subsequent M2 architecture proposals are documentation-only and are not part of the tagged M1 commit. No M2 implementation is authorized by this freeze record.

The exact accepted archive is also preserved inside the M2 planning package at `artifacts/m1/frozen/MEngine-M1-ArchLinux.zip`, with its adjacent `.sha256` file. Recomputing the nested archive digest yields the same value recorded above.
