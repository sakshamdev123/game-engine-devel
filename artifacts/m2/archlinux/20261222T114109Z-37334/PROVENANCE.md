# User-supplied Arch run provenance

- User-supplied archive: `MEngine-M2-Increment02-20261222T114109Z-37334.tar.gz`
- Original Arch run ID: `20261222T114109Z-37334`
- Target host in source evidence: Arch Linux x86-64, Linux 7.3.8-arch1-1
- Original uploaded archive SHA-256: `8b64d16f0720bdc2e645dc0729baf3922a11c1c9d8993907efb2441c28d6710a`
- Original tar members: 358
- Original uncompressed member total: 3,801,489 bytes

This directory preserves the report, machine report, results table, environment, Vulkan summary, loader/ICD/layer checks, per-configuration configure/build logs and compiler-cache identities. The raw tar also contained partial CMake build directories, generated CMake files, compiler-ID executables and intermediate object files; these transient build/cache artifacts were intentionally not copied into the source delivery. Their existence and original archive hash are recorded above.

No CTest XML, CTest logs, SDK consumer logs, MEngine GPU report JSON, SDL surface logs, swapchain logs, validation output or cleanup logs were present in the uploaded tar. Those stages were not reached because all four graphics build attempts stopped at the same C++ compilation error. The generic sentence in the original `REPORT.md` saying CTest XML was retained does not match the archive inventory.

The copied evidence files are byte-for-byte copies from the uploaded archive. `SOURCE_EVIDENCE_SHA256SUMS.txt` records their individual hashes.
