# Vulkan backend adapter — Increment 2

## Internal modules

- `src/graphics/vulkan/vulkan_backend.hpp/.cpp`: private `VulkanBackend : IRenderingBackend`, Vulkan instance/device ownership and physical-device inspection.
- `src/graphics/vulkan/vulkan_surface_provider.hpp`: private bridge for an engine-owned platform surface to supply Vulkan instance extensions, create its surface and report drawable pixel extent. The Vulkan state destroys the VkSurfaceKHR directly through Vulkan, avoiding a callback into a possibly destroyed SDL window.
- `src/platform/sdl3_window.hpp/.cpp`: SDL3 implementation of the private surface bridge while retaining the existing M1 window/input lifecycle.
- `src/graphics/vulkan/vulkan_capability_report.hpp/.cpp`: native-header-independent report model and JSON serialization, compiled within the `rhi_vulkan` build target.
- `examples/gpu_report/main.cpp`: actual device discovery/selection/logical-device smoke-test command-line tool.

## Device and instance lifecycle

The adapter requires a loader that exposes Vulkan 1.1 instance-version enumeration. It requests instance API 1.1 exactly. It queries global instance extensions and layers, verifies every SDL-required extension, and optionally enables Khronos validation plus debug-utils reporting. The SDL surface is created after the instance/debug messenger and destroyed before the instance. The surface provider is non-owning and must outlive the backend, every retained physical-device reference and every created render device, because those objects share backend state that owns the VkSurfaceKHR.

Physical devices are inspected with runtime Vulkan calls. Device properties, ID properties and driver properties are chained only when the applicable core version/extension supports the query. The device list is sorted by stable identity fields before report indices are assigned. Each queue family is queried for real surface support when a surface exists. Graphics, presentation, compute and transfer family selection uses the existing vendor-neutral queue/GPU policy helpers.

`create_device` validates backend/API/UUID/required-feature constraints before `vkCreateDevice`. It creates one queue per selected family, enables `VK_KHR_swapchain` only for surface-backed operation, and enables optional Vulkan feature bits only when explicitly requested and available. A successful result exposes the logical queue topology and queried presentation capabilities as typed extensions. Native handles remain private.

## Teardown

A logical device owns a shared reference to the backend state and its inspected physical-device record. Its destructor performs a teardown-only `vkDeviceWaitIdle` and then `vkDestroyDevice`. Increment 2 does not submit commands, so no work can reference its queues/resources. This deliberate empty-device teardown must be replaced by per-queue completion and deferred destruction in Increment 5; it is not a proposed steady-state synchronization strategy. The backend state destroys the SDL Vulkan surface before destroying the debug messenger and instance.

## Scope boundary

No new resource registry, buffer/image allocation, sampler creation, command buffers, queue submission, persistent explicit-swapchain interface, image acquisition or presentation is implemented here. A short-lived VkSwapchainKHR smoke object is created, queried and destroyed to validate surface/device compatibility; no rendering work is submitted. No fake command/presentation interface is returned. The M1 direct renderer remains the proven swapchain/render/present regression implementation.
