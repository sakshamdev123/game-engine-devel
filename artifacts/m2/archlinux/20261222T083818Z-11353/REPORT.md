# M2 Increment 1 Arch Verification Report

- Run: `20261222T083818Z-11353`
- Host: Arch Linux x86_64 (the script host guard passed)
- Scope: portable RHI CPU-only contracts; graphics is intentionally disabled for this increment.
- PASS records: 26
- FAIL records: 0
- SKIPPED/PENDING records: 0

See `results.tsv`, exact command logs, `CMakeCache` compiler identity extracts, CTest XML, installation logs and independent consumer logs.

SDL3/Vulkan availability is recorded in `environment.txt`. No graphics renderer, shader or GPU test is claimed by this increment-specific script. Those are run by later M2 graphics verification steps after their source increments exist.

A PASS applies only to the named operation. Any FAIL prevents the complete Increment 1 matrix from being considered passed.
