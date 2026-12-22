# M2 Increment 2 — Vulkan RHI Adapter and Runtime Capability Report

**Implementation state:** `SOURCE IMPLEMENTED — CPU SERIALIZER TESTED; GRAPHICS BUILD/RUNTIME PENDING ARCH EXECUTION`  
**Scope:** Increment 2 only. Increment 3 and later are not implemented.

## Deliverables

- Internal CMake backend target `rhi_vulkan` compiles `VulkanBackend` and the private capability-report serializer separately from the core contract sources. Its object files are linked into the existing static/shared SDK products. Internal backend symbols use hidden visibility and are not added to the public SDK ABI; the report records a CMake version/configuration build identity where available. There are no placeholder targets for other APIs.
- `VulkanBackend` implements the Increment 1 `IRenderingBackend` discovery and logical-device creation contracts using real Vulkan 1.1 API calls.
- An internal platform bridge connects an engine-owned `IPlatformSurface` to SDL3's Vulkan extension discovery, surface creation and destruction. SDL3 and Vulkan native types are limited to `src/` modules.
- Physical-device discovery queries identity, API and driver data, extensions, queue families, graphics/compute/transfer/presentation support, format usages, surface properties, memory types/heaps, resource limits and supported engine features.
- The adapter reuses the existing vendor-neutral `select_gpu_device` policy and queue-family selection helper. It supports integrated/discrete/automatic preference and stable UUID selection. It does not hardcode a vendor, model or device index.
- The adapter creates a Vulkan logical device and actual queues for the selected family topology. Separate graphics/presentation families are supported.
- `mengine_gpu_report` initializes the real backend and writes versioned JSON. Default mode creates a hidden SDL3 Vulkan-capable surface; `--headless` reports graphics-device capabilities without claiming presentation support.
- Surface-backed device creation performs a one-shot `VkSwapchainKHR` smoke test: it chooses a valid extent/format/FIFO mode, creates the swapchain, queries its real images, and destroys it without image acquisition or command submission. A zero drawable extent is reported as `capability_limited`, not success.
- Synthetic serializer tests cover JSON escaping, nullability, support-level consistency and deterministic serialization. The JSON validator uses Python's standard library.
- `scripts/archlinux_m2_increment02_verify.sh` prepares a non-privileged Arch-only build/install/consumer/runtime verification and evidence workflow.

## Vulkan baseline and enabled features

The instance requests Vulkan API 1.1. Device API versions above 1.1 are reported but are not required. The adapter uses Vulkan 1.1 core property/feature queries, binary-compatible queue creation, and no Vulkan 1.2/1.3-only submission or rendering calls. `VK_KHR_swapchain` is required only when an SDL presentation surface is supplied. `VK_EXT_debug_utils` and `VK_LAYER_KHRONOS_validation` are enabled only when available and requested by the validation policy; `required` mode fails if they are absent.

The `DeviceRequest` feature evaluator runs before `vkCreateDevice`. Optional feature bits (currently sampler anisotropy and independent blend) are enabled only when requested and physically supported. Core capabilities and extension support are distinguished from logical-device enabled state. Features whose execution API is not implemented in Increment 2 remain explicitly disabled even when the device exposes related hardware support (compute command execution, asynchronous transfer submission and timestamp-query execution). A compute-capable queue is reported separately from the availability of an `IComputeCommands` execution extension.

## Queue identity boundary

Native Vulkan queue-family indices are retained only in the private capability report/backend state. Before logical-device creation, the common `BackendCapabilities::queues` vector is empty because no logical queues exist yet. After `vkCreateDevice`, the backend assigns engine-owned logical queue IDs and exposes portable `QueueDescription` values plus the typed `IQueueTopology` extension. The report separately records native family indices and the mapping to logical queue IDs. Vulkan descriptor/resource limits are preserved individually in the backend-specific report. Portable `max_bindings_per_group` and generic `max_buffer_size` remain zero (not mapped) because Vulkan 1.1 has no semantically identical generic limit; `maxStorageBufferRange` is not reported as a generic buffer-size limit.

## Surface and presentation boundary

The default report mode creates an SDL3 Vulkan surface before physical-device enumeration. Each device is queried for `vkGetPhysicalDeviceSurfaceSupportKHR`, `vkGetPhysicalDeviceSurfaceCapabilitiesKHR`, `vkGetPhysicalDeviceSurfaceFormatsKHR` and `vkGetPhysicalDeviceSurfacePresentModesKHR`. The selected logical device enables `VK_KHR_swapchain` when surface-backed.

Increment 2 exposes `IPresentationCapabilities`, not `IExplicitSwapchain`. It creates a short-lived `VkSwapchainKHR` smoke-test object, queries its actual image count, and destroys it immediately without acquiring images, submitting draw commands or presenting. Persistent swapchain ownership, acquire/submit/present and resize recreation remain later command/synchronization work and use the accepted M1 renderer as the regression path. The accepted M1 direct renderer remains the only verified swapchain/render/present implementation and is preserved unchanged. No second renderer or fake presentation interface is introduced.

## Runtime report

Schema: `docs/m2/schemas/vulkan-capability-report-v1.schema.json`  
Schema notes: `docs/m2/VULKAN_GPU_CAPABILITY_REPORT.md`  
Example: `examples/gpu_report/example-report.json` (**synthetic CPU fixture, not hardware evidence**).

Command examples:

```bash
# Graphics-device discovery without a platform surface; presentation is not tested.
mengine_gpu_report --headless --gpu integrated --output gpu-capabilities-headless.json

# Actual SDL3 surface and presentation-capability discovery on the current display session.
mengine_gpu_report --gpu integrated --output gpu-capabilities-surface.json

# Require Khronos validation rather than silently continuing without it.
mengine_gpu_report --validation required --output gpu-capabilities-validated.json
```

Exit codes in the current source: `0` selected logical device created and report written (and the surface swapchain smoke succeeded when surface-backed); `1` Vulkan initialization/query or report I/O failure; `2` command-line error; `3` no compatible selected device (a report is written); `4` surface swapchain smoke failed (a report is written); `77` no physical Vulkan device enumerated, SDL initialization/window creation failure, or a valid surface has a capability-limited zero drawable extent (where possible a partial report is written). Static review flagged that the SDL initialization failure currently shares the CTest skip code `77`; this may hide a real SDL/runtime failure as a skip and is pending correlation with the unavailable Arch run logs. A headless report never claims presentation compatibility.

## Verification status and limitations

- Debian CPU-only build/test of the serializer, portable RHI contracts, selection policies and public-header boundary is performed and recorded under `artifacts/m2/increment-02/`.
- The Vulkan adapter and SDL3 source were statically reviewed, but **were not compiled** in this Debian workspace because SDL3 development metadata and Vulkan headers are absent.
- No Vulkan runtime device, physical GPU, SDL surface, logical device or capability report containing actual device data was produced in this workspace.
- The supplied Arch environment is not accessible from this workspace. The user reports a run with `PASS=15 FAIL=6 SKIPPED/PENDING=2` at run ID `20261222T101917Z-30908`, but its raw report/log directory was not present in the supplied project archive or accessible file library. Individual failures cannot yet be diagnosed. See `INCREMENT_02_FAILURE_ANALYSIS.md`.
- The source implementation is not declared complete/accepted until graphics compilation and runtime smoke tests pass on Arch.

## Capability semantics and build identity

The report's `build_identity` is populated from the configured engine version and CMake build configuration (for example `0.1.0-Debug`) when provided at compile time. It is not a Git commit identifier. The backend object target is compiled with hidden symbol visibility so its implementation classes do not expand the installed public SDK ABI.

A compute-capable queue family is a physical queue capability. `compute_commands` may therefore be `supported=true` while `enabled=false`: Increment 2 creates/discovers queue topology but does not expose command recording, submission or dispatch. The typed `IComputeCommands`/execution path remains deferred to Increment 5. Similar distinctions apply to asynchronous transfer submission and timestamp-query execution.

## Arch failure-analysis status (2026-12-22)

The user reports run `20261222T101917Z-30908` with `PASS=15 FAIL=6 SKIPPED/PENDING=2`. Its raw evidence was not included in the latest source archive or accessible Library material. The six operation names, exact subcommands, exit codes, error messages and two skip identities remain unknown. See `INCREMENT_02_FAILURE_ANALYSIS.md`; no Vulkan adapter correction is attributed to these unknown results.

Static inspection flagged one independent CLI status issue: failure to initialize/create the hidden SDL3 window currently returns skip code `77`, which could mask a real SDL/runtime failure when a display is available. No C++ change was made without the requested Arch operation-level failure evidence. After the raw logs are available, distinguish no-display capability absence from an SDL/window failure and add a targeted regression. The verifier report's skip/exit classification was improved separately.
