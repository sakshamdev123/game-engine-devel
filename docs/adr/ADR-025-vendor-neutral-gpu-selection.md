# ADR-025: Vendor-neutral Vulkan physical-device discovery and selection

**Status:** Accepted for M1 source implementation; synthetic policy tests pass. Physical Intel/AMD/NVIDIA testing remains pending.

## Decision

The Vulkan backend enumerates every `VkPhysicalDevice` exposed by the Vulkan loader and evaluates each candidate against the SDL-created presentation surface. The renderer does not use PCI vendor IDs, model names, ICD filenames, list indices or vendor-specific extensions to select a common-renderer device.

A candidate must satisfy the M1 baseline:

- Physical-device API version at least Vulkan 1.1.
- `VK_KHR_swapchain` extension available.
- At least one graphics queue and at least one queue that supports presentation to the actual SDL surface. These queues may belong to different families.
- Non-empty surface format and present-mode lists.
- Surface color-attachment usage supported.

No optional physical-device features are requested for the triangle pipeline. The device creation request contains only the queues required by the selected candidate and `VK_KHR_swapchain`.

## Selection policy

The public, CPU-testable `mengine::graphics::select_gpu_device` policy supports:

- `Automatic`: prefer a compatible discrete GPU, then integrated, virtual, other and CPU devices.
- `PreferIntegrated`: prefer an integrated GPU, retaining compatible fallbacks if no integrated device qualifies.
- `PreferDiscrete`: prefer a discrete GPU, retaining compatible fallbacks if no discrete device qualifies.
- Exact UUID selection: `preferred_device_uuid` must match a compatible Vulkan device UUID; an absent or incompatible UUID is an explicit failure rather than silently selecting another device.

The ranking uses Vulkan-reported device type and generic capabilities such as queue topology and maximum 2D image dimension. Vendor IDs and model strings are diagnostics only. The triangle example exposes `--gpu auto|integrated|discrete` and `--gpu-uuid HEX`.

## Diagnostics

The renderer logs each enumerated device as compatible/rejected and explains its final decision. The capability JSON contains device name and PCI IDs, Vulkan API and driver versions, UUID, driver name/info when exposed, relevant limits, surface capabilities/formats/present modes, required extension inventory and queue-family presentation support.

## Verification boundary

Synthetic tests cover compatibility rejection, Vulkan 1.1 version requirement, swapchain/surface capability requirements, discrete/integrated preferences, exact UUID, fallback and split graphics/present queue families. These tests do not prove that an Intel, AMD RADV, proprietary NVIDIA or NVK driver is present or works. Real hardware validation is tracked separately in the M1 acceptance report.
