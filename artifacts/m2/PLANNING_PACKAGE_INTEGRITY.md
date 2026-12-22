# M2 Planning Package Integrity Checks

- Accepted M1 archive SHA-256 recomputed from the available archive and matched the expected digest exactly. A byte-for-byte copy of that accepted archive is retained at `artifacts/m1/frozen/MEngine-M1-ArchLinux.zip` with a checksum file.
- Git baseline tag `mengine-m1-accepted` resolves to the recorded import commit.
- Approved Phase 0.1 ZIP and the project `planning/` directory matched exactly: 53/53 files, identical relative paths and SHA-256 content hashes. Per-file digest manifest: `phase0_1-sha256-manifest.txt`.
- No source, test, CMake, dependency or approved Phase 0.1 planning file differs from the tagged M1 snapshot.
- `dependencies/lock.json` remains `NOT_FROZEN`.
- M2 additions are planning documents, proposed ADRs, and baseline/packaging metadata only.
- No M2 source implementation or build/runtime tests were run or claimed.
