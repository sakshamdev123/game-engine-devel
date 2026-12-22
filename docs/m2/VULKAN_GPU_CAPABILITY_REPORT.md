# Vulkan GPU Capability Report

`mengine_gpu_report` produces schema-v1 JSON from the Increment 2 Vulkan backend.

## Commands

```bash
# Physical device discovery and logical-device creation; no presentation claim.
mengine_gpu_report --headless --gpu integrated --output gpu-capabilities-headless.json

# Hidden SDL3 Vulkan surface, presentation capability query and real swapchain smoke.
mengine_gpu_report --gpu integrated --output gpu-capabilities-surface.json

# Require Khronos validation support; fail if the layer/debug-utils setup is unavailable.
mengine_gpu_report --validation required --output gpu-capabilities-validated.json
```

GPU preferences: `automatic`, `integrated`, `discrete`, `software`. An explicit stable device UUID can be supplied with `--uuid <32-hex-digits>`. Validation policies are `off`, `optional` and `required`.

## Exit codes

| Code | Meaning |
|---:|---|
| 0 | Device selected, logical device created and report written; a surface-backed run also completed swapchain create/query/destroy. |
| 1 | SDL/Vulkan initialization, query, logical-device, surface, swapchain or report I/O failure. A configured display that fails SDL initialization is a failure, not a skip. |
| 2 | Invalid command-line arguments. |
| 3 | No enumerated device satisfies the requested backend/API/UUID/required-feature constraints; rejection details are written where possible. |
| 4 | Swapchain smoke failure. |
| 77 | No physical Vulkan devices enumerated; surface mode requested with no display/video backend configured; or the actual drawable extent is capability-limited. This is a skip/capability status only, never used for a runtime API failure when a display is configured. |

The Arch verification script has its own run exit codes: 0 complete with no skips; 1 one or more failures; 2 unsupported host/architecture; 3 no failures but one or more skipped/pending operations. Missing prerequisites for downstream operations are reported `PENDING`, not `PASS` or an additional unrelated `FAIL`.

## Report semantics

- The headless report does not claim presentation support.
- Native Vulkan queue-family indices and native handles are backend-specific diagnostics; the portable queue IDs are engine-owned identifiers.
- Hardware support is separate from features enabled on the created logical device.
- A queue's compute capability does not imply compute command submission exists in Increment 2.
- Surface-backed mode creates, queries and destroys a real short-lived `VkSwapchainKHR`. It does not acquire images, submit commands or present frames.
- A failed Vulkan API call must be recorded as an error; only a genuinely unavailable or intentionally unexercised capability can be skipped.
- Missing/unknown values are represented as `null` or an explicit unavailable state, not as fabricated zero measurements.

The schema is `docs/m2/schemas/vulkan-capability-report-v1.schema.json`. The checked-in example `examples/gpu_report/example-report.json` is synthetic serializer-test data, clearly labelled and not a physical-device report.
