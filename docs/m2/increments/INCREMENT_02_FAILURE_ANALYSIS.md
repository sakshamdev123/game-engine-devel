# M2 Increment 2 — Arch Failure Analysis and Evidence Reconciliation

**Status:** `OPEN — RAW ARCH RUN EVIDENCE REQUIRED`  
**Reported run ID:** `20261222T101917Z-30908`  
**Reported target directory:** `/home/peel/Music/MEngine/artifacts/m2/archlinux/20261222T101917Z-30908`  
**Reported aggregate:** `PASS=15 FAIL=6 SKIPPED/PENDING=2` (user-supplied summary; not independently inspected)

## 1. Evidence boundary

The exact run directory above is not present in the Debian development workspace or in the supplied `MEngine-M2-Development.zip`. The available archive contains earlier `artifacts/m2/archlinux/` records whose environment metadata identifies Debian and whose operation result is the expected Arch host-guard rejection. Those records are not the user's Arch run and cannot explain its six failures or two skipped/pending operations.

A search of the available file library also found the task description but no raw run archive, `REPORT.md`, `REPORT.json`, `results.tsv`, individual failed-operation logs, or CTest XML for run `20261222T101917Z-30908`.

Only the top-level command is known from the user's message:

```bash
chmod +x scripts/archlinux_m2_increment02_verify.sh
./scripts/archlinux_m2_increment02_verify.sh
```

The per-operation commands, exit codes, stderr/stdout, test names, and skip identities are not present. The script's aggregate exit code was not supplied. It is therefore not possible to state the exact root cause or classification of any individual Arch failure. No source change is attributed to any of those six unknown failures.

## 2. Six reported failures

Each row below is an explicit unresolved evidence slot, not an inferred failure name. The run summary does not identify the operation names.

| Failure ID | Environment | Exact command | Exit code | Error | Root cause | Classification | Correction | Regression test | Status |
|---|---|---|---|---|---|---|---|---|---|
| Unknown Arch failure 1 of 6 | Arch target, per user; raw host metadata unavailable | Only the top-level script command above is known; failed operation command unavailable | Unknown | Raw log unavailable | Cannot determine from aggregate count | Unclassified | Await operation name, `results.tsv` row, and its log before changing the corresponding code | Repeat only the identified operation after an evidence-supported correction, then its relevant compiler/runtime regression subset | `OPEN — RAW EVIDENCE REQUIRED` |
| Unknown Arch failure 2 of 6 | Arch target, per user; raw host metadata unavailable | Same limitation | Unknown | Raw log unavailable | Cannot determine from aggregate count | Unclassified | Same | Same | `OPEN — RAW EVIDENCE REQUIRED` |
| Unknown Arch failure 3 of 6 | Arch target, per user; raw host metadata unavailable | Same limitation | Unknown | Raw log unavailable | Cannot determine from aggregate count | Unclassified | Same | Same | `OPEN — RAW EVIDENCE REQUIRED` |
| Unknown Arch failure 4 of 6 | Arch target, per user; raw host metadata unavailable | Same limitation | Unknown | Raw log unavailable | Cannot determine from aggregate count | Unclassified | Same | Same | `OPEN — RAW EVIDENCE REQUIRED` |
| Unknown Arch failure 5 of 6 | Arch target, per user; raw host metadata unavailable | Same limitation | Unknown | Raw log unavailable | Cannot determine from aggregate count | Unclassified | Same | Same | `OPEN — RAW EVIDENCE REQUIRED` |
| Unknown Arch failure 6 of 6 | Arch target, per user; raw host metadata unavailable | Same limitation | Unknown | Raw log unavailable | Cannot determine from aggregate count | Unclassified | Same | Same | `OPEN — RAW EVIDENCE REQUIRED` |

## 3. Two reported skipped/pending operations

The identities of the two skipped/pending operations are also absent. It is not possible to decide whether either was expected, capability-limited, or an unmet requirement.

| Skip ID | Environment | Exact command / operation | Exit code | Output / reason | Classification | Required action | Status |
|---|---|---|---|---|---|---|---|
| Unknown skip 1 of 2 | Arch target, per user; raw host metadata unavailable | Unknown | Unknown | Raw log unavailable | Unclassified; not a pass | Identify operation and reason from `results.tsv` and its log, then compare with the acceptance criteria | `OPEN — RAW EVIDENCE REQUIRED` |
| Unknown skip 2 of 2 | Arch target, per user; raw host metadata unavailable | Unknown | Unknown | Raw log unavailable | Unclassified; not a pass | Same | `OPEN — RAW EVIDENCE REQUIRED` |

## 4. Independent static-review finding (not mapped to the six failures)

Static inspection of `examples/gpu_report/main.cpp` found that any failure from `Sdl3Window::initialize()` returns exit code `77`. CTest and the verification script reserve `77` as a skip code. This could therefore misclassify a genuine SDL subsystem/window-creation/runtime error as a capability skip when a display session is present.

No C++ correction was applied in this reconciliation because the requested Arch operation-level failure evidence is missing, and the user explicitly asked to diagnose the six failures before changing source. The proposed narrow correction is to distinguish an absent Linux Wayland/X11 session (which may legitimately skip before SDL initialization) from an SDL initialization/window-creation error after a display session is advertised (which must return a failure code, not `77`). This finding is **not asserted to be one of the user's six Arch failures**. It remains `OPEN — STATIC SOURCE FINDING; TARGET LOG CORRELATION REQUIRED`.

The separate verifier-script reporting improvement remains in place: it reports skipped operations as incomplete and does not return a successful exit code when skips remain.

## 5. Verification-script reporting correction

The Arch script's report writer was reviewed and now places each recorded operation (`status`, `name`, `detail`) in both `REPORT.json` and the Markdown operation table. It records report/log filenames and an explicit exit code. Its exit contract is:

- `0`: Arch host accepted; no failed or skipped/pending operations.
- `1`: one or more operations failed.
- `2`: host/architecture guard rejected the machine (including non-Arch).
- `3`: no failures, but at least one operation was skipped/pending; this is not a full pass.

The final report is still written after the operation loop, including partial logs. The script was checked with `bash -n`; its Debian host-guard behavior was exercised on Debian and returned `2` as designed. This is a script self-check, not an Arch run.

## 6. Debian development verification (separate machine)

Environment: Debian GNU/Linux 13 x86-64, kernel `6.18.64`, GCC/G++ 14.2.0, Clang/Clang++ 17.0.0, CMake 3.31.6, Ninja 1.12.1.

Fresh core-only configurations, with graphics disabled and tests enabled:

| Compiler | Configuration | Actual compiler selected | Static/shared SDK build | CTest |
|---|---|---|---|---:|
| GCC 14.2.0 | Debug | `/usr/bin/gcc`, `/usr/bin/g++` | Passed | 9/9 |
| GCC 14.2.0 | Release | `/usr/bin/gcc`, `/usr/bin/g++` | Passed | 9/9 |
| Clang 17.0.0 | Debug | `/usr/local/swift/usr/bin/clang`, `/usr/local/swift/usr/bin/clang++` | Passed | 9/9 |
| Clang 17.0.0 | Release | `/usr/local/swift/usr/bin/clang`, `/usr/local/swift/usr/bin/clang++` | Passed | 9/9 |

Total: `36/36` CTest executions passed. Eight clean installed static/shared SDK consumers (both variants for each of the four compiler/configuration combinations) configured, built and ran successfully. The tests include core lifecycle/C ABI, synthetic GPU-selection and queue-family policy, Increment 1 RHI contracts, JSON serializer/fixture validation, and public-header boundary checks. Synthetic device profiles are CPU test inputs only; they are not Vulkan enumeration.

Graphics-enabled compilation was attempted but is blocked in this Debian environment: SDL3 pkg-config/CMake development metadata and `/usr/include/SDL3/SDL.h` are absent; Vulkan headers and `/usr/include/vulkan/vulkan.h` are absent; `/dev/dri` is absent. The Vulkan adapter, SDL surface bridge and GPU report executable were not compiled or run here. The loader runtime library alone does not substitute for development headers or an SDL3 package.

Evidence is under `artifacts/m2/failure-reconciliation/debian/`. The run directories under `artifacts/m2/archlinux/` available in the package were generated from Debian and record only a host-guard rejection; they are not the user's Arch run.

## 7. Required raw evidence to complete the six-failure analysis

Please attach an archive of the existing target run directory; no rerun is required. On the Arch machine:

```bash
cd /home/peel/Music/MEngine
tar -czf /home/peel/Music/MEngine-M2-Increment02-20261222T101917Z-30908.tar.gz \
  -C artifacts/m2/archlinux 20261222T101917Z-30908
```

Attach `MEngine-M2-Increment02-20261222T101917Z-30908.tar.gz`. The archive should include `REPORT.md`, `REPORT.json`, `results.tsv`, `environment.txt`, individual failed-operation logs, configure/build/CTest logs and XML, compiler identities, GPU capability JSON, and consumer logs if those files exist. Do not upload unrelated build directories if the run output has already excluded them.

Once those exact records are available, each of the six failures and two skips can be mapped to an evidence-supported root cause and a narrowly scoped correction. Until then, the Arch failure analysis remains open.
