# Raw target-host evidence availability

The user identified the original Arch verification run directory as:

`artifacts/m1/archlinux/20261221T152430Z-74179/`

That original directory was not present in the latest archive mounted in the Debian workspace. The Debian workspace cannot read the user's Arch filesystem or retrieve that directory remotely.

This reconciliation folder therefore contains only:

- `USER_SUPPLIED_RESULTS.md` — target-host build/runtime result summary supplied in the conversation.
- `manual-standalone-run-summary.md` — user's standalone triangle/resize/shutdown observations.
- `RAW_EVIDENCE_AVAILABILITY.md` — this provenance notice.

No synthetic raw configure/build logs, CTest XML, Vulkan capability JSON, validation output or screenshot has been created. Preserve the original raw files on the Arch machine. They may be copied into this folder in a later packaging update without changing their contents.
