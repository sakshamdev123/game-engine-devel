# Vulkan GPU Capability Report — Schema v1

The `mengine_gpu_report` executable uses the internal `rhi_vulkan` backend and serializes runtime queries into JSON matching `schemas/vulkan-capability-report-v1.schema.json`.

## Report semantics

- `schema_version` is `1`. A future incompatible field/layout change requires a new schema version.
- `null` means a value is not available or was not queried; it is not a zero/false device capability.
- `supported` describes physical/backend capability. `requested` records the current `DeviceRequest`. `enabled` is true only after logical-device creation when the feature is enabled for that device. `support_level` is `supported`, `conditional` or `unsupported`; conditional features are not advertised as generally supported.
- `extensions.supported` is the physical-device extension inventory. `extensions.enabled` is the logical-device extension set actually passed to `vkCreateDevice`.
- `selected_queue_families` and each `queue_families[].index` are Vulkan-native family indices in this backend-specific report. `logical_queue_id` is present only after successful logical-device creation.
- `presentation.available=false` in a headless run means no surface was supplied; it does not mean the device cannot present.
- `selection.selected_device_index` refers to the deterministic sorted `devices` array, not a Vulkan physical-device ordinal.
- `logical_device_creation_status` distinguishes `not_attempted`, `created` and `failed`.
- `inspection_failures` contains failed per-device query details. The serializer preserves null/unavailable values instead of substituting invented capabilities.

## Included data

Metadata and instance API/extension/layer status; device name, vendor/device ID and UUID; device/driver/API version; graphics, compute, transfer and presentation queue-family properties; supported format feature masks and supported usage sets; image limits, sample masks, alignment and descriptor limits; memory types/heaps; feature support/requested/enabled state; surface formats/color spaces, image-count/extent constraints and present modes; compatibility/rejection reasons; selected-device and logical-device creation status.

The report's format sample-count list is queried from Vulkan for the reported optimal-tiling usage combination. Raw linear/optimal/buffer format-feature masks are also preserved to support more specific downstream decisions.

## Commands

```bash
mengine_gpu_report --headless --gpu automatic --output gpu-capabilities.json
mengine_gpu_report --gpu integrated --output gpu-capabilities-wayland.json
mengine_gpu_report --gpu discrete --output gpu-capabilities-discrete.json
mengine_gpu_report --uuid 8680789a010000000002000000000000 --output gpu-capabilities-uuid.json
```

The UUID option accepts 32 hexadecimal digits. A surface-backed report needs a working SDL3 display platform and Vulkan ICD. `--headless` does not check a presentation queue or surface formats. The executable creates a logical device to report actually enabled features. In surface mode it also creates, queries and destroys a short-lived Vulkan swapchain smoke-test object; it does not acquire an image or render/present a frame.

`examples/gpu_report/example-report.json` is generated from synthetic CPU fixture values solely to test JSON serialization. It uses a reserved/unassigned `0xFFFF` vendor/device sentinel, an explicitly non-enumerated device name, a not-queried loader version, no surface and `not_requested` swapchain smoke status. It is marked `SYNTHETIC_CPU_TEST_FIXTURE_NOT_HARDWARE`; it is not physical-device evidence and does not simulate a successful GPU operation.


### Presentation swapchain smoke evidence

For a surface-backed run, schema v1 includes `presentation_swapchain_smoke`. The adapter creates a short-lived Vulkan 1.1-compatible swapchain, queries the actual swapchain image list, then destroys it without acquiring an image or submitting work. `created_and_destroyed` is a successful swapchain initialization smoke result, not a triangle/presentation result. A zero-sized drawable is `capability_limited` and exits with code 77; a Vulkan call failure is `failed` and exits with code 4. Headless runs use `not_requested`.

The portable RHI leaves `max_bindings_per_group` and generic `max_buffer_size` unmapped (zero) rather than equating them to non-equivalent Vulkan 1.1 limits. The JSON retains concrete limits such as `maxStorageBufferRange`, `maxUniformBufferRange`, `maxBoundDescriptorSets` and the offset alignments.
