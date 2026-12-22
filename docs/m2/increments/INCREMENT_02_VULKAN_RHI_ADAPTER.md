# M2 Increment 2 — Vulkan RHI Adapter and Runtime Capability Report

**Implementation state:** `SOURCE CORRECTIONS APPLIED — ARCH GRAPHICS RE-VERIFICATION REQUIRED`  
**Scope:** Increment 2 only. Increment 3 and later are not implemented.

## Implemented source

- Internal CMake backend target `rhi_vulkan` compiles `VulkanBackend` and the private capability-report serializer separately from the core contract sources. Its objects are linked into the existing static/shared SDK products when graphics is enabled. Backend implementation symbols are hidden and the target is not exported as a public SDK target.
- `VulkanBackend` implements Increment 1 `IRenderingBackend` discovery and logical-device creation contracts using Vulkan 1.1 API calls.
- A private `IPlatformSurface` bridge connects the engine surface provider to SDL3 Vulkan instance-extension discovery, surface creation and destruction. SDL3 and Vulkan native types remain in private `src/` modules.
- Physical-device discovery queries API/driver identity, device UUID, extensions, queue families, graphics/compute/transfer/presentation support, format feature bits, memory types/heaps, resource limits and enabled/supported engine feature state.
- Device selection reuses the vendor-neutral M1 policy. It supports automatic, integrated, discrete and software preferences, stable UUID selection, request evaluation and rejection rationale. Required-feature failures are blocking; Preferred/Optional gaps are diagnostics and are not promoted to hard rejection.
- Logical-device creation uses actual `vkCreateDevice` and queue retrieval. Separate graphics and presentation families are supported. Native Vulkan family indices remain backend-private; portable queue IDs are engine-owned.
- `mengine_gpu_report` has headless and SDL surface-backed modes, GPU preference/UUID options and `off`/`optional`/`required` validation policy. It writes versioned JSON using the standard-library serializer and schema.
- In surface mode, the adapter performs a short-lived `VkSwapchainKHR` smoke operation: query capabilities/formats/modes, choose a valid configuration, create the swapchain, enumerate its images and destroy it. No image acquisition, command submission or presentation occurs in Increment 2.
- The JSON fixture is synthetic CPU test data and is explicitly labelled. It is not a physical device report.

## Vulkan runtime baseline

The instance requests Vulkan API 1.1. A higher physical-device API version is reported but not required. The adapter does not require Vulkan 1.2/1.3, dynamic rendering, synchronization2, timeline semaphores, `vkQueueSubmit2` or `vkCmdPipelineBarrier2`. `VK_KHR_swapchain` is required only when a presentation surface is supplied. `VK_EXT_debug_utils` and `VK_LAYER_KHRONOS_validation` follow the selected validation policy. Required validation fails when unavailable; optional validation continues with an explicit report diagnostic; disabled validation is not enabled.

Supported hardware capability is kept separate from logical-device enabled state and from execution interfaces not yet implemented. For example, discovery of a compute-capable queue does not mean Increment 2 exposes compute command submission.

## Queue identity and capability boundary

Native Vulkan queue-family indices and handles remain in backend-private diagnostics. Before logical-device creation, the portable logical-queue list is empty. After `vkCreateDevice`, the backend publishes engine-owned logical queue IDs and queue descriptions through the typed queue-topology extension. The detailed report maps logical IDs to native family indices. Vulkan limits without a semantically equivalent portable meaning remain in the Vulkan-specific portion of the report; they are not misrepresented as generic portable limits.

## Surface and swapchain boundary

In surface mode, SDL3 provides the required Vulkan instance extensions and creates the `VkSurfaceKHR`. The backend checks `vkGetPhysicalDeviceSurfaceSupportKHR`, surface capabilities, formats and present modes. The selected logical device enables `VK_KHR_swapchain` and retrieves a presentation queue, which may be different from the graphics queue.

The smoke object is created, queried and destroyed. It does not acquire images, record commands, submit, present or persist across frames. `IExplicitSwapchain`/frame execution, image acquisition, submission, synchronization and resize lifetime remain later Increment work. The accepted M1 direct renderer remains the proven presentation/render/resize path and has not been replaced.

## Device request evaluation correction

The supplied Arch build exposed an invalid access to `DeviceRejection::priority`; that field is not part of the Increment 1 public type. The adapter now consumes the normalized `DeviceRejection::reason` entries, which already represent blocking request failures. The public contract was not changed. The new CPU regression covers Required-feature rejection, Preferred/Optional non-rejection, and backend/API/UUID mismatches.

## Capability-report exit semantics

- `0`: selected logical device created and report written; in surface mode the swapchain smoke succeeded.
- `1`: Vulkan/SDL/report I/O failure. When a display/video backend was explicitly configured, SDL initialization/window creation failure is a genuine failure, not a skip.
- `2`: command-line usage/argument error.
- `3`: no compatible device satisfies the explicit request; a rejection report is written where possible.
- `4`: surface swapchain smoke failed; the report is written where possible.
- `77`: no physical Vulkan device was enumerated, no display/video backend is configured for surface mode, or the actual drawable extent is capability-limited. The report explains the specific condition where possible.

An explicitly configured display with an SDL/window initialization failure must not return `77`. A surface creation, logical-device or swapchain API failure must not be converted into a skip. The Arch verifier separately records skipped/pending states and returns `3` when a run has no failures but still contains skipped/pending operations.

## Arch run failure analysis

The supplied run `20261222T114109Z-37334` recorded 15 PASS, 6 FAIL and 2 SKIPPED. The root causes were:

- `vulkan-loader`: the old script's `ldconfig -p`-only check was a false negative; CMake found `/usr/lib/libvulkan.so`, pkg-config found Vulkan 1.4.370 and `vulkaninfo --summary` enumerated the Intel device.
- All four GCC/Clang Debug/Release builds failed on the same invalid `DeviceRejection::priority` access.
- `gpu-report-headless` was a downstream prerequisite failure because the build did not link the executable.
- `gpu-report-surface` was blocked by the missing executable, not by Wayland; Wayland and DISPLAY variables were present.
- `m1-direct-triangle` was intentionally opt-in and was not enabled in that run.

The complete per-operation analysis is in `INCREMENT_02_FAILURE_ANALYSIS.md`. The original Arch archive is preserved under `artifacts/m2/archlinux/20261222T114109Z-37334/`, with provenance and file hashes. It contains no CTest XML, consumer logs, MEngine GPU report JSON, surface/swapchain logs, validation output or cleanup logs because builds stopped before those stages.

## Verification boundary

### Debian development workspace

The latest fresh core-only GCC Debug/Release and Clang Debug/Release builds passed 10/10 CTests each (40/40 total). Eight independent installed static/shared SDK consumers passed. CMake preset parsing, JSON structural/schema tests, public-header isolation and shell syntax passed. The graphics configure attempt stopped at missing SDL3 CMake package metadata. Vulkan headers and `/dev/dri` are also absent. The Vulkan and SDL3 adapter translation units have **not** been compiled in Debian; no runtime Vulkan device/surface/swapchain report was produced there.

### Arch target

The corrections have not yet been re-run on the user's Arch machine. Arch graphics compilation, logical-device creation, actual capability JSON, SDL surface creation, swapchain smoke, validation/cleanup and M1 direct-renderer regression remain pending the next user-executed verification.

## Capability report references

- Schema: `docs/m2/schemas/vulkan-capability-report-v1.schema.json`
- Schema notes: `docs/m2/VULKAN_GPU_CAPABILITY_REPORT.md`
- Example: `examples/gpu_report/example-report.json` (synthetic CPU fixture only).

Increment 2 is **NOT COMPLETE** until the fixed graphics builds and runtime acceptance operations succeed on the target environment. Increment 3 has not started.
