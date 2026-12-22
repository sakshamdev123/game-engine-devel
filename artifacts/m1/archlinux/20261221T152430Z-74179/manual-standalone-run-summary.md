# Manual Intel triangle/resize run — user-supplied summary

**Provenance:** this is a transcription of details supplied by the user, not an independently captured terminal stdout/stderr file.

## Command reported

```bash
./artifacts/m1/archlinux/20261221T152430Z-74179/build/gcc-debug-graphics/mengine_triangle --gpu integrated
```

## Reported behavior

- The application initialized and displayed the MEngine triangle on the physical Intel integrated GPU.
- Integrated preference was honoured; graphics/presentation queue family `0` was selected.
- The physical Intel device was Tiger Lake-LP GT2 UHD Graphics G4 (`0x8086:0x9a78`), UUID `8680789a010000000002000000000000`.
- The running window was manually resized and continued to work.
- Swapchain generation sequence observed:

```text
1 → 2 → 3 → 4 → 5 → 6 → 7 → 8 → 9 → 10 → 11
```

- Reported observed extents:

```text
319 × 364
307 × 357
631 × 357
638 × 364
1366 × 768
```

- Reported shutdown line (provided verbatim):

```text
[INFO] [core] Engine shut down
```

## Result

- `INTEL GPU TRIANGLE PRESENTATION: MANUALLY VERIFIED`
- `INTEL GPU RESIZE: MANUALLY VERIFIED`
- `SWAPCHAIN RECREATION: MANUALLY VERIFIED`
- `ENGINE SHUTDOWN: MANUALLY VERIFIED`

This standalone summary does not make a claim about validation warning/error counts. The zero-warning/zero-error result belongs to the earlier automated Arch graphics runtime test results supplied by the user. No screenshot was supplied.
