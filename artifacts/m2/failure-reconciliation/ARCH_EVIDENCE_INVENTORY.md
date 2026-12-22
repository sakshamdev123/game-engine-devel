# Arch evidence inventory and provenance

The latest user-supplied Arch verification run is preserved at:

`artifacts/m2/archlinux/20261222T114109Z-37334/`

It is the actual Arch Linux x86-64 run supplied in this conversation. Its original tar archive SHA-256 is recorded in `PROVENANCE.md`; selected original logs are copied byte-for-byte and verified by `SOURCE_EVIDENCE_SHA256SUMS.txt`. The run reports 15 PASS, 6 FAIL and 2 SKIPPED, overall FAIL, exit code 1. Operation-level diagnosis is in `RECONCILIATION.md` and `RECONCILIATION.json`.

Other run directories under `artifacts/m2/archlinux/` are local Debian host-guard checks from prior script syntax/report tests; they are not Arch build/runtime evidence. The latest final host-guard check is `20261222T120909Z-3440`, with `host_os_id=debian` and expected script exit code 2. It does not execute any graphics build.

An earlier user-reported run ID `20261222T101917Z-30908` was not included in the supplied files at the time and is superseded for this analysis by the later raw evidence run `20261222T114109Z-37334`.
