# M2 Architecture — Common RHI and Render Graph

**Status:** Approved for M2 implementation on 2026-12-22. This document is the normative architecture; implementation status is tracked separately in `M2_IMPLEMENTATION_STATUS.md` (Increment 1 complete, M2 not accepted).
**Compatibility baseline:** accepted M1 `0.1.0`, C++20, SDL3 platform boundary, Vulkan 1.1 runtime.

## 1. Architectural principles

1. **The RHI is engine-owned.** Public/common contracts describe resource, command, synchronization and presentation semantics; backend translation stays in backend-private modules.
2. **Do not manufacture a lowest common denominator.** The common contract covers common semantics, while capability records and optional typed interfaces express non-universal functionality. This is the explicit rule of Phase 0.1 Master Architecture §5.2 and ADR-003.
3. **Vulkan first, not Vulkan-shaped public API.** Vulkan 1.1 is the first implementation and runtime floor. Common headers must not expose `Vk*` types, `VkResult`, Vulkan extension names or Vulkan headers.
4. **Preserve the M1 implementation.** M1 direct rendering remains buildable and testable while RHI/graph paths are added behind explicit paths. Replace the direct sample only after graph output/validation parity is proven.
5. **Ownership is explicit.** CPU owners, recorded command references, submitted GPU uses and deferred destruction are different lifetimes.
6. **Start single-owner and measurable.** Render-thread ownership, bounded queues and simple synchronization come before multi-threaded recording or lock-free scheduling, as required by ADR-015.
7. **Capability-gate rather than silently downgrade.** The effective profile is the intersection of compiled support, API/driver/device support, platform constraints and selected backend path.

## 2. Layering and module boundaries

```mermaid
flowchart TB
  subgraph Clients
    R2D[Renderer2D]
    R3D[Renderer3D]
    SAMPLE[Samples and SDK clients]
  end
  GRAPH[Render Graph Builder / Compiler / Executor]
  RHI[Portable RHI Contracts]
  CAP[Capabilities and Feature Requirements]
  VK[Vulkan 1.1 Backend]
  PLATFORM[Platform Surface Provider]
  SDL[SDL3 Adapter]
  DEVICE[Logical Device / RHI Resources]
  R2D --> GRAPH
  R3D --> GRAPH
  SAMPLE --> GRAPH
  GRAPH --> RHI
  RHI --> CAP
  VK --> RHI
  VK --> DEVICE
  PLATFORM --> VK
  SDL --> PLATFORM
```

Dependency direction:

- Renderers depend on RenderGraph and RHI contracts, never a backend implementation.
- RenderGraph depends on RHI descriptors, handles, command abstractions and core diagnostics. It does not include a Vulkan header.
- `rhi_vulkan` depends on RHI contracts, platform surface-provider contracts and the Vulkan loader/header package.
- SDL3 implements the platform window/surface provider; SDL types remain private to the platform adapter.
- Future backend targets implement the same common interfaces where semantics match and publish their own capability/extension records.
- The installed package remains `MEngine::Static`/`MEngine::Shared`. Internal object/component targets are not exported independently.

## 3. Common RHI object model

The following are proposed interface responsibilities, not committed C++ declarations. Exact names and signatures are finalized during implementation review.

### 3.1 Backend and instance

`IRenderingBackend` identifies one independently implemented backend, performs instance/adapter discovery and creates a logical device from a `DeviceRequest`. Its immutable `BackendInfo` reports backend ID, backend build revision, API/shading-language versions and backend feature schema. The backend IDs remain five distinct identities: Vulkan, desktop OpenGL 4.6, OpenGL ES 3.x, WebGL2 and optional WebGPU; none is a generic GL family alias.

`IPhysicalDevice` exposes a snapshot `PhysicalDeviceInfo` and `BackendCapabilities`, not a native handle. `DeviceRequest` includes:

- backend selection or ordered backend candidates;
- required/preferred/optional feature sets;
- device preference (`Automatic`, `Integrated`, `Discrete`, explicit stable UUID);
- optional presentation surface requirements;
- minimum API/profile (Vulkan minimum 1.1 for the first backend);
- validation/diagnostic policy.

The M1 GPU selection policy is reused, but its Vulkan-specific input stays in the Vulkan adapter. The generic policy evaluates engine-owned device descriptions and rejection reasons. Device identity uses a stable UUID when available; indices are never persisted as identity.

`IRenderDevice` owns the selected backend device, execution endpoint(s), resource registry, capability snapshot and device epoch. It exposes a `DeviceState` (`Ready`, `Lost`, `ShuttingDown`, `Destroyed`) and returns structured `Result<T>` failures. Native queue topology is queried through an optional typed interface; the portable device contract does not assume that every backend owns queue families. Device loss invalidates the epoch; handles from the old epoch become invalid instead of being recycled into a replacement device.

### 3.2 Capabilities and typed extensions

`BackendCapabilities` is a value snapshot with:

- backend/API/shader profile and driver/device identity;
- queue kinds/family mapping and queue concurrency semantics;
- feature set and per-feature required extensions/limits;
- format × usage × sample-count support;
- max dimensions/layers/attachments, alignment and binding limits;
- memory budgets/heaps when exposed;
- presentation format/mode/surface constraints;
- timestamp query support and timestamp period/valid bits where valid;
- debug label/marker and native interop support.

A feature is not represented by one global boolean if semantics differ. Use typed extension queries such as `IComputeCommands`, `IAsyncTransferQueue`, `IIndirectDraw`, `IGpuTimestampQueries`, `IExternalMemoryInterop` and `INativeBackendAccess`. Query returns an interface only when its contract can actually be honoured. A backend may implement a partial capability profile without pretending it implements every extension.

Feature requirements carry `Required`, `Preferred` or `Optional` importance. Device creation fails with all required-feature rejection reasons if any required feature is unsupported. Preferred/optional fallback is recorded diagnostically.

Queries are represented as typed capability interfaces rather than a universal promise of hardware query kinds. The Vulkan M2 profile provides timestamp queries only when `timestampValidBits` is non-zero, applying the device timestamp period. Occlusion/other query types remain unavailable unless an exact backend profile exposes and tests them.

### 3.3 Execution, queues and commands

The portable contract is an ordered `IRenderCommandContext`/command-list abstraction for the common draw, copy, render-pass and state-intent operations needed by the M2 raster baseline. `ICommandExecutor` (or an equivalent backend-neutral submission endpoint) accepts recorded work and returns an opaque completion result where the backend can provide one. The common interface describes ordering and completion semantics; it does not promise that every API records native command buffers or exposes hardware queues.

`QueueIntent` describes intended work (`Graphics`, `Compute`, `Transfer`, `Present`). An optional typed queue-topology interface reports actual native queue identities/families, capabilities, aliasing and independent ordering. Vulkan implements this explicitly. A future GL/GLES/WebGL/WebGPU backend may expose one ordered context/executor and report no independently addressable queue families. An `IAsyncTransferQueue` is queryable only where a real transfer path and cross-queue synchronization contract exist.

Vulkan's `VkCommandPool`/`VkCommandBuffer` allocation and reset rules remain inside `rhi_vulkan`; an implementation-private pool/command-buffer abstraction is expected there. Other backends may use context-bound or encoder-backed command storage without implementing a fake common command pool. The M2 Vulkan command buffers have explicit states (`Initial`, `Recording`, `Executable`, `Submitted`, `Retired`) and may not reset until all uses complete. Secondary/parallel recording is out of scope.

Where an API provides independently ordered queues, its backend submission record associates a monotonically increasing per-queue serial with completion. Where the API provides only one ordered context, completion follows that backend's actual semantics and is not represented as fabricated per-queue progress.
### 3.4 Synchronization primitives

The portable core exposes an opaque `ICompletionToken`/`SubmissionTicket` only for a completion guarantee the selected backend can actually provide. A bounded wait/poll operation reports completion, timeout, device loss or unsupported semantics explicitly. The common RHI does not require every backend to expose binary semaphores, fences or timeline-like primitives.

Explicit cross-queue dependency objects belong to an optional typed queue-synchronization extension. Vulkan 1.1 implements that extension privately with binary semaphores and `VkFence`-backed submission records. Fences are not recycled before observed completion. Timeline semaphores and synchronization2 are optional future tiers only. GL/browser implementations may use ordered context execution, `GLsync`, callbacks/promises or other API-specific behavior only where those semantics are genuinely supported and documented.

Completion serials are maintained per actual independently ordered queue, not per `QueueIntent` label. A fence from one Vulkan queue does not imply completion of another queue. The graph's initial executor uses one graphics queue and therefore has a simple deterministic completion path.

### 3.5 Resources

Common resource descriptions are value types with explicit validation:

- `BufferDesc`: byte size, usage flags, CPU visibility/update policy, alignment and debug name.
- `TextureDesc`: dimensions, mip/layer count, sample count, pixel format, usage and memory intent.
- `TextureViewDesc`: format/aspect and mip/layer subrange.
- `SamplerDesc`: filtering, addressing, comparison and anisotropy request.
- `ShaderArtifact`: stage, entry point, target profile, binary/source representation, interface metadata and content/tool hashes.
- `PipelineLayoutDesc`: logical resource groups/binding ranges and push-constant-like data only if the backend profile can map it honestly.
- `GraphicsPipelineDesc`: shader stages, vertex inputs, raster/depth/blend state and render-pass compatibility signature.

The first RHI version deliberately focuses on buffers, 2D/3D textures, views, samplers, shader modules and graphics pipelines. Descriptor/binding abstraction is a logical binding-group model. Vulkan maps it to descriptor set layouts/sets; GL-family backends may map it to binding tables; WebGPU maps to bind groups. The interface must not claim identical update frequency or binding limits.

Format validation is capability-driven: a texture cannot be created for a usage/sample combination the selected device does not support. Unsupported operations return a structured error before native API calls when possible.

### 3.6 Render passes, framebuffers and presentation

M2 exposes explicit `RenderPassDesc`/`RenderPassSignature` and `FramebufferDesc` contracts. Attachment declarations include format, sample count, load/store operations, clear value and the required preservation/initialization semantics. The initial portable model supports one subpass per graph pass. Native subpasses, input attachments and other non-common behavior are typed Vulkan/backend extensions rather than mandatory common semantics.

The Vulkan 1.1 backend creates `VkRenderPass` and `VkFramebuffer` objects. Pipelines are created against a compatible render-pass signature. Dynamic rendering is not used by the M2 baseline. Future GL/GLES backends map supported attachment semantics to FBOs/state; WebGL2 maps to browser-managed framebuffer binding; WebGPU maps to render-pass encoders and attachment views. Any unsupported load/store/sample behavior is rejected or explicitly limited rather than silently emulated.

The portable contract is an `IPresentationTarget` with an explicit present operation and a documented frame lifecycle. Explicit image acquisition, image-view enumeration, swapchain generations and out-of-date/suboptimal results are exposed through an optional typed `IExplicitSwapchain` capability. Vulkan implements this in M2 using an opaque `ISurface` supplied by the platform layer. Context/browser-managed backends may present without exposing swapchain images and must not fabricate an explicit swapchain. SDL3 types and Vulkan surface types stay inside their adapters.

### 3.7 Contract inventory and expected operations

| Contract | Proposed operations/responsibility | Backend-specific mapping |
|---|---|---|
| `IRenderingBackend` / `IPhysicalDevice` | Enumerate candidates, return immutable capability snapshots, validate `DeviceRequest`, report rejection reasons | Vulkan instance/physical-device enumeration; GL context adapters; browser adapter discovery |
| `IRenderDevice` | Expose device state/epoch/capabilities; create buffers, textures, views, samplers, shader modules, layouts, pipelines, render passes and framebuffers; expose a truthful execution endpoint | `VkDevice`, queues, command pools and registries are private to Vulkan backend |
| `ICommandExecutor` / optional queue-topology extension | Submit ordered command work and expose truthful completion; query native queue families only through a typed extension | Vulkan has explicit `VkQueue` objects/families; GL/Web may expose one ordered context/executor without native queue families |
| `IRenderCommandContext` / backend-private command storage | Record or execute common render/bind/viewport/scissor/draw/copy operations and enforce lifetime/completion semantics | Vulkan-private command pool/buffer; context-bound recorder for GL; browser/WebGPU encoder model |
| `IBuffer` | Query descriptor/size, update or map only under declared CPU visibility policy, expose diagnostic ID | `VkBuffer` + memory; GL buffer object; WebGPU buffer |
| `ITexture` / `ITextureView` | Query texture descriptor and view range; imported/transient ownership distinction | `VkImage`/`VkImageView`; GL texture/FBO attachment; WebGPU texture/view |
| `ISampler` | Immutable sampler descriptor and capability-validated creation | `VkSampler`; GL sampler state/object; WebGPU sampler |
| `IShaderModule` / `IPipelineLayout` | Validate stage, entry point, shader target/interface metadata and logical bindings | SPIR-V module and descriptor-set layout for Vulkan; backend shader/link/bind group representation elsewhere |
| `IGraphicsPipeline` | Create immutable raster/depth/blend/vertex-input state against a render-pass compatibility signature | Vulkan graphics pipeline; GL linked program + fixed state bundle; WebGPU render pipeline |
| `IRenderPass` / `IFramebuffer` | Declare attachment formats, samples, load/store and clear semantics; validate compatibility | Vulkan 1.1 render pass/framebuffer; GL/GLES/WebGL FBO state; WebGPU render-pass attachments/encoder |
| `IPresentationTarget` / optional `IExplicitSwapchain` | Present a rendered result; expose acquired images/generation only when the backend actually has explicit swapchain-image semantics | Vulkan surface/swapchain; GL context swap; browser-managed canvas/WebGPU surface without fabricated explicit swapchain images |
| `ICompletionToken` / `SubmissionTicket` | Check completion or perform bounded wait; carry actual executor/queue identity when one exists and device epoch | Fence-backed Vulkan completion record in baseline; native API completion callbacks/sync objects elsewhere |
| Optional `IGpuTimestampQueries` | Report timestamp query support, valid bits/period and readback semantics only when supported | Vulkan timestamp query pools; future backend-specific query/timing mechanisms |
| `INativeBackendAccess` | Scoped native lease only when requested; require explicit external state/sync reconciliation | Vulkan native handles remain in Vulkan extension scope; not available by default |

M2 command scope is intentionally a small raster/copy set (begin/end, barriers through the graph, pipeline/resource binding, viewport/scissor, vertex/index binding, draw/draw-indexed and buffer/image copies). Compute dispatch, indirect commands and advanced query kinds are typed optional extensions, not unconditional members of the common command context. Vulkan timestamp queries are exposed only when supported by the selected queue/device.

### 3.8 Native interop

An optional `INativeBackendAccess` extension returns a scoped `NativeHandleLease` with backend ID, object type, opaque value, device epoch and validity lifetime. The lease is invalid after its scope/device epoch. Interop callers must declare external state/synchronization effects and call an explicit state-invalidation/reimport operation before the engine resumes use. Common headers do not include platform graphics SDK headers.

## 4. Resource identity, ownership and lifetime

### 4.1 CPU ownership

Use non-copyable RAII owner wrappers for created RHI objects. Copyable `ResourceHandle<T>` values are opaque, generational, device-epoch-qualified identifiers used by graph declarations, diagnostics and caches; a handle alone does not own or extend resource lifetime. Avoid pervasive `shared_ptr` as a public resource model. The resource registry owns records and validates stale handles.

Destroying the last CPU owner requests retirement. It does **not** immediately destroy the native object if recorded/submitted work still refers to it.

### 4.2 Recorded and submitted references

While a command buffer is recording, each referenced resource is retained by a command-use token. On successful submission, those tokens transfer into a submission-retention record associated with that queue's completion ticket. They are released only when the ticket is complete. A command buffer that is reset/discarded without submission releases its recorded references immediately.

For multiple independently ordered queues, the resource's last-use set contains one completion ticket per actual queue (or a backend-defined completion set). Retirement requires every relevant ticket to complete. Cross-queue dependency primitives establish ordering; fence completion on one queue does not prove work on another queue has completed. A single-context backend reports its actual completion guarantee rather than synthesizing queue tickets.

### 4.3 Deferred destruction

The device owns a `DeferredDestructionQueue`. A resource is destroyed only when:

1. its CPU owner has requested destruction;
2. no unsubmitted command buffer retains it;
3. every submitted use is complete;
4. it is not an active swapchain/imported resource owned externally;
5. its backend device epoch is still valid, or device-loss cleanup uses the backend's device-loss-specific path.

The retire queue batches destruction by completed queue serial and releases dependent objects in dependency order: framebuffers/views before images, pipelines before layouts/render-pass compatibility objects as required, descriptor objects before referenced resources, and native allocations after resource objects. Destruction is render-thread/backend-thread-affine unless a backend explicitly guarantees otherwise.

### 4.4 Frame contexts

Use a small configurable ring of `FrameContext` records. Each context owns command pools/buffers, a completion fence/ticket, transient descriptor/upload storage and a list of submitted-use references. A context may be reset only after its completion ticket is signaled. The M1 frame ownership rules remain the regression baseline; M2 generalizes them rather than discarding the per-image presentation semaphore ownership required by M1.

### 4.5 Swapchain recreation and presentation ownership

Explicit swapchains use generation-scoped bundles for images, views, framebuffers, per-image synchronization objects and any generation-dependent pipelines. Resize/out-of-date handling stops new submissions that reference the old generation, waits for the completion tickets associated with its graphics/transfer uses, and separately satisfies the presentation engine's ownership/completion rule before destroying old swapchain images or per-image present semaphores. A graphics fence alone is not proof that the presentation engine has finished with an image or semaphore. On Vulkan 1.1, retain the M1 per-image semaphore/reacquisition rule; if the selected runtime exposes no finer present-completion mechanism, a deliberate documented queue/device-idle operation may be used at generation teardown only, never as the steady-state frame synchronization strategy. Create the new generation and resume only after old-generation ownership is safe. Context-managed backends follow their native surface lifecycle and do not emulate swapchain image generations.

### 4.6 Device loss

Device loss transitions the `IRenderDevice` to `Lost`, stops new submissions, fails outstanding tickets with a device-lost error, invalidates handles by epoch, and releases backend objects through a loss-safe teardown path. Resources may be re-created only from retained CPU-side descriptors/data or higher-level asset sources; opaque GPU-only state is not presumed recoverable. Device recreation is a future follow-up unless a testable basic loss path fits M2.

## 5. Render graph model

### 5.1 Graph inputs

A `RenderGraphBuilder` declares:

- imported resources (swapchain images, externally owned textures/buffers) together with an explicit initial state and required final state/ownership contract;
- transient resources (graph-owned, allocated for the graph execution);
- passes with a stable name, queue intent, explicit external side effects and an execution callback;
- typed read/write declarations over resource versions and optional subresource ranges;
- explicit dependencies only for non-resource side effects or ordering that cannot be inferred from resource edges.

Each graph resource has a logical ID and immutable versions. A pass reading version `vN` consumes that version. A write takes the input version (when load/modify semantics require it) and creates `vN+1`. The builder rejects ambiguous multiple writers for one output version and read-before-produce of transient data. This SSA-like version model makes producer/consumer and write-after-read relationships explicit.

### 5.2 Access declarations

Declarations use backend-neutral semantic access values, e.g. `ColorAttachmentWrite`, `DepthStencilWrite`, `SampledRead`, `StorageRead`, `StorageWrite`, `TransferSource`, `TransferDestination`, `VertexRead`, `IndexRead`, `UniformRead`, `Present`, `HostUpload` and `HostReadback`. Unsupported access types are rejected against backend capabilities; they are not silently translated to a weaker access.

A declaration includes stage intent, access intent, read/write mode, resource range and whether prior contents must be preserved. Backend mapping translates these to API-specific stage/access/layout/state values. The graph compiler, not a renderer pass callback, owns ordinary resource transition planning.

### 5.3 Dependency construction

The graph compiler builds edges from:

- producer of a version to all consumers of that version (RAW);
- all consumers of the prior version to the next writer when the prior contents/readers must remain valid (WAR);
- prior writer/version to next writer (WAW);
- explicit dependencies for external side effects and presentation ordering.

It validates resource version lineage and ranges, then performs deterministic topological sorting using pass declaration index as a stable tie-breaker. Cycles produce a diagnostic path of pass/resource names. Unused transient outputs may be culled only when they have no externally observable side effect and the culling is explicitly enabled.

### 5.4 Normative version, range and load/store rules

The graph compiler applies the following rules to each logical resource and each normalized subresource range:

1. An imported resource starts at an explicit external version/state and initialized-range declaration supplied by its owner. A transient resource starts undefined. Initialization is tracked at the normalized subresource-range granularity: a read is valid only when every requested aspect/mip/layer or buffer-byte interval is covered by initialized contents in the consumed version. A write initializes only the range it declares; a partial write never makes the rest of the resource implicitly valid. A read of any undefined portion is invalid.
2. Every write declares one predecessor version and produces exactly one new immutable version. A writer cannot silently target a version that already has another writer. Writes to independent, non-overlapping ranges may be independent; a partially overlapping range that cannot be normalized safely is rejected conservatively in the first compiler.
3. Multiple readers may consume the same version. They are all consumers of the same producer; the compiler does not serialize them unless a later write would invalidate the contents they consume.
4. `Load` reads and preserves the predecessor contents, so the entire loaded range must be initialized and its producer is a RAW dependency. `Clear` initializes the new version over the declared clear range from the declared clear value and does not read predecessor contents. `DontCare` discards prior contents in the declared range and the pass must fully define every subsequently read texel/element in that range.
5. A destructive write to reused physical storage is ordered after all earlier readers of the predecessor version (WAR), even when the new contents use `Clear` or `DontCare`. The compiler may avoid that physical ordering only if distinct physical allocations are proven and selected. The baseline compiler assumes storage reuse for a logical resource unless allocation analysis proves otherwise.
6. A later write is ordered after the previous writer where ranges overlap (WAW). Chained versions express intended overwrite order. Two writers claiming the same output version, ambiguous version lineage or unordered conflicting writes are compile errors.
7. `Store` makes the produced version available to graph consumers. `StoreOp::DontCare` makes the output undefined after the pass; a later read/present of that output is invalid. A transient resource must be written before any read. An imported resource's declared initial contents/state may be read only when the owner declares them valid.
8. Range overlap is evaluated per aspect, mip level and array layer (and buffer byte interval). Disjoint ranges do not create false hazards. Overlapping conflicting access within one pass is rejected unless the access combination is explicitly defined by the backend capability/contract.
9. A side-effect pass is explicitly marked non-cullable and may name predecessor/successor dependencies where no resource edge expresses the order. Pass culling is allowed only for passes proven free of observable external side effects.
10. Presentation is an explicit terminal consumer of a specific imported swapchain image/version. The graph produces the final `Present` state/transition and orders the present operation after all writers/readers required by that image's generation. Swapchain generation and presentation ownership remain tracked outside ordinary transient aliasing.

A deterministic tie-breaker is used only after the dependency graph is valid. Declaration order must never be used to conceal a missing dependency or conflicting access.

### 5.5 Illustrative declaration shape

The following is conceptual pseudocode to explain the proposed contract; it is not an existing API or source file:

```cpp
GraphTexture sceneColor = graph.createTransientTexture("SceneColor", colorDesc);
GraphTextureVersion colorV0 = sceneColor.initialVersion();

GraphPassId draw = graph.addPass("Triangle", QueueIntent::Graphics,
    [&](PassBuilder& pass) {
        colorV0 = pass.write(colorV0, ResourceAccess::ColorAttachmentWrite,
                             LoadOp::Clear, StoreOp::Store);
    },
    [&](IRenderCommandContext& commands) -> Result<void> {
        // Bind portable pipeline/resources and issue draw calls.
        return drawTriangle(commands);
    });

graph.exportToPresentation(colorV0, swapchain.currentImage(), ResourceAccess::Present);
```

The real API must make version production explicit in its builder return types; the snippet is intentionally illustrative and does not define signature details. Imported resources must provide their actual initial state, and the graph declares the final state needed by the consumer (for example `Present`).

### 5.6 Lifetime analysis and transient allocation

After ordering, compute first and last graph use for each transient resource. Initial implementation can pool/reuse compatible allocations where lifetimes do not overlap. Physical memory aliasing is a stricter optional optimization: it is allowed only when backend memory requirements, alignment, memory type, image create flags, dimensions, format/tiling/usage/sample constraints and lifetime non-overlap all prove compatibility. For Vulkan image aliasing, the backend must request the correct alias creation semantics and obey memory binding rules. If compatibility is uncertain, allocate separately. Aliasing is off by default until validated on software and physical Vulkan targets.

Imported/swapchain resources are never aliased by the graph. Persistent resources are not silently converted to transient allocations.

### 5.7 Queue scheduling and synchronization

M2 starts with deterministic single-graphics-queue execution for graph passes. This makes the dependency and barrier compiler testable without inventing async queues. Queue intent remains in the graph so future scheduling is possible. A transfer pass may run on a transfer queue only when an `IAsyncTransferQueue` capability exists and the scheduler can create correct semaphore dependencies and queue-family release/acquire barriers.

For same-queue hazards, the Vulkan backend emits Vulkan 1.1 pipeline barriers with appropriate `VkPipelineStageFlags`, access masks, `VkBufferMemoryBarrier` or `VkImageMemoryBarrier` and old/new image layouts. For cross-queue ownership, it emits matching release/acquire barriers and binary semaphore wait/signal operations. Queue-family ignored ownership is used only when ownership is genuinely not transferred. Present transitions use the surface/swapchain-specific state.

No synchronization2 commands, `vkCmdPipelineBarrier2`, timeline semaphores or dynamic rendering are required for the Vulkan 1.1 profile.

### 5.8 Graph execution

Compiled graph contains ordered pass records, resource physical bindings, transition plans, render-pass/framebuffer compatibility, submission batches and diagnostics. The compiled graph retains graph-level leases for imported resources until its execution/retirement tickets complete; a bare public handle is not treated as an ownership lease. Execution obtains/reuses frame context, creates or resolves physical resources, records command buffers, begins/ends RHI render passes, issues pipeline/resource bindings and draw/copy commands, submits queues, presents imported surface output, and associates resource references with completion tickets.

Callbacks receive an `IRenderCommandContext`, not a backend native command buffer. Backend-native work is allowed only through the scoped native interop extension, where resource state and synchronization are explicitly revalidated after the callback.

### 5.9 Render graph debugging

Provide:

- text pass order with dependency reason;
- DOT graph output with pass/resource/version nodes;
- JSON resource lifetime/allocation report;
- per-pass CPU recording/submission timing;
- backend barrier/state transition trace;
- resource diagnostic IDs and debug names;
- cycle, invalid read, unsupported access and alias rejection reasons.

Debug exports are deterministic for the same graph declaration and capability profile.

## 6. M2 2D and forward 3D renderer baseline

The renderers are consumers of RHI and RenderGraph. They never depend directly on SDL or a native graphics API. Their scope is exactly the rendering foundation described by the Phase 0.1 M2 roadmap, not the later gameplay or full 3D milestones.

### 6.1 2D baseline

- `Camera2D` stores an orthographic projection and explicit world/view convention; the viewport maps that camera to a target extent and scissor.
- Sprite input contains transform, tint, atlas/page reference, region UVs, blend/material key and stable sort key. Atlas regions validate normalized UV bounds and source extent.
- Sprite batches group only adjacent/order-compatible sprites with the same pipeline/material/texture bindings and blend state, bounded by backend vertex/index/instance limits. Opaque/order-independent sorting is not silently applied to alpha content.
- Basic alpha blending uses a documented premultiplied or straight-alpha convention; the M2 sample and shader must agree. Unsupported blend modes are capability-rejected.
- Text uses quads generated from a supplied glyph atlas and glyph metrics (advance, bearing, UV rectangle). No font rasterization, font importer or complete text layout/localization system is included.
- The deterministic sample includes camera/viewport changes, atlas-region selection, batch splits and text quads, and exports pass/resource/batch/draw statistics.

### 6.2 Minimal forward 3D baseline

- Meshes own basic vertex/index data with explicit vertex layout and index format; no general-purpose import pipeline is added.
- `Camera3D` defines view/projection matrices and a documented handedness/depth range convention. Tests cover known transforms and clipping/depth behavior.
- A color target and depth attachment feed a minimal forward render pass. The baseline material path is deliberately unlit or minimally lit and exercises pipeline state, depth compare/write and indexed drawing.
- The deterministic scene uses fixed mesh data/transforms and a fixed camera; graph/pass/resource/draw statistics are emitted. PBR, shadow maps, advanced lighting, LOD, skeletal animation and physics are excluded.

## 7. Backend mapping and capability differences

| Concept | Vulkan 1.1 first backend | Desktop GL 4.6 future | GLES 3.x future | WebGL 2 future | WebGPU optional future |
|---|---|---|---|---|---|
| Queue model | Graphics/present/optional transfer families; explicit submit | Usually one context command stream | One context command stream | Browser-managed one context | Queue submission model is browser/API managed; no Vulkan-style family mapping |
| Completion | Fences + binary semaphores | `GLsync` where available | `GLsync` profile/extension checked | Restricted browser sync/timing | Promises/completion callbacks per WebGPU runtime |
| Resource states | Explicit layouts/access/stages and barriers | Backend state tracker + memory barriers | Restricted translated state/memory barriers | Restricted translated state; no compute path | Encoder validation and usage scopes |
| Render pass | Vulkan 1.1 render pass/framebuffer | FBO/state binding | FBO/state binding | WebGL framebuffer | Render-pass encoder + attachment views |
| Binding model | Descriptor sets and pipeline layouts | Uniform/storage/sampler binding tables | Profile-specific binding table | WebGL binding table | Bind groups; semantics differ |
| Transient aliasing | Explicit memory allocation and compatibility proof | Backend-managed/extension-specific reuse | Backend-specific | Browser-managed; no exposed native aliasing guarantee | API validation-managed; no common alias assumption |
| Shader path | SPIR-V | GLSL 4.60; optional validated translation | GLSL ES profile | GLSL ES 3.00 | WGSL; not assumed to come from SPIRV-Cross |

Future backends implement their own adapters and conformance tests. This table describes expected mapping, not a claim of existing implementation or parity.

## 8. Diagnostics and performance

Every RHI object receives a monotonically assigned engine resource ID plus generation and device epoch. Diagnostics record create, bind/use, submit, retire, destroy and failure events with object type, debug name, size/format/usage, backend/device and owning pass/command list.

Submission trace records queue ID, serial, waits/signals, command-buffer IDs, CPU recording/submit duration, completion observation and associated resource-retention set. RenderGraph diagnostics record pass order, resource versions, barriers, lifetime intervals, allocation decisions and culled passes.

GPU timestamps are optional and capability-gated. Vulkan uses timestamp query pools only for queues/families with non-zero `timestampValidBits`, applying the device's `timestampPeriod`; unsupported devices use CPU timings and report GPU timing unavailable. Debug labels/markers use backend-supported mechanisms (`VK_EXT_debug_utils` on Vulkan when available). Validation layers remain diagnostic/test features, not a runtime dependency for all users. No mandatory Tracy or external profiler is introduced.

## 9. Shader tool, capability report and reproducibility

### 9.1 Host-native shader tool

The roadmap's shader tool is a host-native tool under `tools/`, following ADR-013. It compiles target shader artifacts but does not link target runtime libraries and is never executed as a target binary. The M2 Vulkan path accepts the Vulkan-targeted GLSL/HLSL variants defined by the Phase 0.1 shader architecture and emits SPIR-V for the Vulkan 1.1 profile. It does not claim GL/GLES/WebGL translation or WGSL generation.

A shader manifest records canonical source path, recursive include paths and hashes, source/include content hash, compiler name/version/identity, target backend/profile, stage, entry point, defines/options, reflection schema version, output hash and validation result. Changing any source/include/compiler/profile/define/option invalidates the cache key. Builds must not depend on ambient include ordering or unspecified compiler defaults.

The M2 interface metadata covers entry points and stages, descriptor set/binding declarations, used push-constant ranges (if any), vertex inputs and fragment outputs needed to validate pipeline layout and render-target compatibility. Reflection can use qualified compiler output plus a narrowly scoped SPIR-V metadata reader; it must not pull in SPIRV-Cross solely for the Vulkan-only baseline. Exact implementation choice is an approval-time decision recorded in `M2_OPEN_DECISIONS.md`.

Compile and validate with the selected qualified glslang/shaderc and SPIRV-Tools versions, targeting Vulkan 1.1. Tool stdout/stderr, command line, output and manifest are retained. Invalid shader or SPIR-V is a failing artifact; reflection mismatch fails pipeline creation before native submission.

### 9.2 Runtime GPU capability report

A Vulkan runtime command emits a versioned JSON report from actual device/driver queries. It includes selected physical-device identity (name, vendor/device IDs, UUID when available), driver and Vulkan API versions, device type, graphics/presentation/transfer queue topology, present support, surface formats/modes, supported format×usage×sample combinations, relevant limits/memory properties, enabled features/extensions, unavailable features with reasons, selected backend profile and the device-selection rationale. It records the engine commit, report schema and query environment.

Synthetic capability test data is explicitly labelled synthetic and never appears as a physical-device report. A report does not advertise a feature merely because a future backend could theoretically support it.

## 10. M2 benchmark and GPU capture evidence

M2 uses deterministic sample workloads rather than an elaborate profiling subsystem or a mandatory third-party profiler.

- The initial 2D benchmark profile uses seed `0x4D454E32`, a 1280×720 target, 1,024 deterministic sprite quads, a checked-in atlas plus glyph atlas, and four predeclared material/texture/blend groups. The manifest fixes the group boundaries and batch capacity so the observed batch/draw count is reproducible; no run-time random ordering is allowed. It records graph pass order/count, resources, allocation bytes/count, batch count, draw count, CPU batch-build/record/submit timing and optional GPU pass timestamps.
- The initial forward 3D profile uses the same seed and 1280×720 target, four fixed mesh geometries instantiated as 64 indexed mesh instances with deterministic transforms, one camera, color/depth attachments and one minimal forward pipeline. It records graph pass order/count, resource/memory summary, draw calls, CPU record/submit timing and optional GPU timestamps.
- Each profile performs 60 warm-up frames followed by 300 measured frames unless a documented device/CI constraint requires a separately labelled reduced diagnostic run; only the full profile is the comparable baseline.
- CPU timings use a monotonic host clock and are never labelled GPU execution time. GPU timestamps are collected only when queue `timestampValidBits` and `timestampPeriod` support them; otherwise the report states `GPU_TIMING_UNAVAILABLE` with the reason.
- Each result identifies the engine commit, compiler/version/flags, build configuration, toolchain/dependency identities, sample seed and parameters, OS, GPU/device UUID, driver, Vulkan API, render extent, warm-up count, sample count and aggregate distribution (at least median and P95; include variance where meaningful).
- Record at least one actual Vulkan frame capture from a deterministic M2 sample using an available capture tool. The capture artifact is not fabricated and is accompanied by tool/version, device/driver, frame/sample, commit and SHA-256 metadata. RenderDoc or another suitable capture tool may be used if available; no profiler/capture product becomes a mandatory runtime dependency. If no suitable tool is available in the acceptance environment, capture status remains pending and is reported for explicit acceptance disposition; it is not replaced by a screenshot or synthetic capture.
- Publish baseline values without inventing performance thresholds. Any regression threshold is justified by repeated measurements and a recorded workload.

## 11. Failure and recovery contracts

All creation and submission operations return `Result<T>` with engine error category, backend result code represented as an opaque numeric/detail field, operation, resource/pass name and recovery hint. Device loss is terminal for the current device epoch. Swapchain out-of-date/suboptimal results request controlled recreation, not a generic device failure. Failed graph compilation does not allocate or submit resources. Partial physical allocation failure unwinds already-created resources in reverse dependency order. Deferred destruction failures are reported and retained for safe teardown rather than silently freeing in-use objects.

## 12. Consequences and constraints

- RHI contracts remain testable without a physical GPU by using descriptor validation and a deterministic test backend for CPU-side graph/handle logic only. Such tests are not graphics runtime tests.
- Vulkan is the only M2 backend implementation; future backend stubs or profiles do not imply support.
- First graph execution favors correctness and deterministic submission over aggressive pass merging, aliasing or async compute.
- Resource state tracking is central to RHI correctness and requires property/invariant tests plus Vulkan validation runtime tests.
- Public/native separation preserves the C++ API and stable C ABI strategy from Phase 0.1.
