# Runtime-test robustness source review

Review date: 2026-12-21
Review host: Debian GNU/Linux 13 x86-64 (not the target Arch Linux computer)

## `tests/test_graphics_runtime.cpp`

- Core presentation and window-manager operations remain separate entry modes and separate CTest registrations.
- Core mode initializes SDL3/Vulkan, validates the capability JSON, executes eight real acquire/submit/present frames, checks injected keyboard/mouse transitions and close handling, exercises `EngineHost`, and checks validation counters at teardown.
- Window-manager mode starts with an actually observed positive window/drawable extent. It requests a relative size change, waits using event pumping in 50ms increments up to five seconds, and compares actual `SDL_GetWindowSize` and `SDL_GetWindowSizeInPixels` results with the initial snapshot.
- When both logical and drawable sizes change, the changed extent must remain stable across multiple consecutive polls before the test treats it as the settled compositor result. The requested size is never assumed to be the resulting size; actual dimensions are included in diagnostics and any compositor adjustment is called out.
- Swapchain recreation is attempted only after the final observed drawable extent changed and is positive. The test requires `swapchain_generation()` to advance after a rendered frame.
- Minimize is only counted as exercised after the SDL minimized flag is observed, or after a zero drawable persists across multiple polls. Restore is attempted only after that state; it requires a non-minimized positive drawable stable across multiple polls, successful frame processing and an advancing swapchain generation.
- Each operation prints a flushed `MENGINE_WM_SUBTEST` record with `PASS`, `CAPABILITY_LIMITED`, `PENDING` or `FAIL`.
- When no operation fails but at least one compositor-dependent operation is unexercised, the program returns `77`; CTest maps that value to `Skipped` with `SKIP_RETURN_CODE 77`. Therefore the WM CTest does not report a compositor-limited run as Passed. Its validation-clean teardown summary and the individual operation states remain separate evidence.

## Timeouts and log retention

- `mengine.graphics-runtime-core`: CTest `TIMEOUT 150` seconds.
- `mengine.graphics-window-manager`: CTest `TIMEOUT 150` seconds.
- `scripts/archlinux_m1_verify.sh`: outer `timeout` defaults to 180 seconds (`MENGINE_GRAPHICS_TEST_OUTER_TIMEOUT_SECONDS` must exceed 150). It uses SIGTERM followed by a 15-second kill grace.
- CTest per-test timeouts and outer timeout exit codes are recorded as failures. Their logs are retained; the verifier does not use `set -e`, so its final report generation can continue after a runtime failure/timeout.
- The script detects CTest's skipped marker and records a window-manager capability-limited run as `SKIPPED`, while extracting the individual `MENGINE_WM_SUBTEST` statuses. It does not treat `CAPABILITY_LIMITED` or `PENDING` as a passing operation.

## Verification boundary

The SDL3/Vulkan integration test source and CMake test properties were statically reviewed only. They were **not compiled or run** in this Debian workspace because SDL3 development package metadata/headers and Vulkan development headers are unavailable. The small CTest control harness in this evidence folder only verifies CTest's generic `SKIP_RETURN_CODE`, per-test `TIMEOUT`, and outer `timeout(1)` behavior; it is not an MEngine graphics test and does not prove renderer behavior.
