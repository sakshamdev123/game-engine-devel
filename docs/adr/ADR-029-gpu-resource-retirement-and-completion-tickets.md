# ADR-029: Completion-ticket-based GPU resource retirement

**Status:** Proposed — conformance-audited M2 planning; not accepted for implementation
**Date:** 2026-12-21
**Elaborates:** Phase 0.1 ADR-007/015 and accepted M1 ADR-023.
**Supersedes:** None.

## Context

A CPU owner can release a resource while an unsubmitted command buffer or in-flight GPU submission still references it. A CPU destructor cannot safely destroy a native GPU object until every recorded and submitted use is finished. One queue's fence does not prove completion on another queue. Presentation may continue to own a swapchain image/semaphore after the graphics submission using it has completed. M1 already has frame-slot fences and per-swapchain-image presentation semaphore ownership; M2 must generalize rather than discard these protections.

## Decision proposed

1. CPU-facing resources use non-copyable RAII owners. Copyable `ResourceHandle<T>` values are opaque generational IDs qualified by a device epoch; a handle identifies a resource but does not independently extend lifetime.
2. Recording work retains explicit use tokens for referenced resources. Discarding/resetting unsubmitted work releases tokens; successful submission transfers them into a submission-retention record.
3. An `ICompletionToken`/`SubmissionTicket` is backend-neutral and carries the actual executor/queue identity when such an independently ordered queue exists, a monotonic serial and device epoch. Context-managed backends expose only their real completion guarantee.
4. A resource's last-use set stores one completion condition for each actual independently ordered queue which may still reference it, or a backend-defined completion set for APIs with other semantics. A queue completion never implies another queue completed unless explicit dependency ordering proves it.
5. A device-owned deferred destruction queue retires a resource only after its CPU owner requested destruction, no unsubmitted command references remain, all submitted uses complete, and external/presentation ownership permits destruction.
6. Frame contexts own backend command storage/transient frame data. They reset only after their own completion token/fence is observed complete. Native command pools are not a portable requirement for APIs that lack them.
7. Device epochs invalidate stale handles after loss/recreation. Device loss stops submissions, fails outstanding tickets with a structured error and uses a loss-safe teardown path without waiting forever for impossible completion.
8. Backend destruction follows dependency order and documented thread affinity. Native objects are not destroyed on arbitrary CPU threads unless the backend explicitly guarantees it.
9. Explicit swapchain images and their per-image synchronization objects are generation-scoped. Graphics/transfer completion tickets account for queue use, but they do not by themselves prove the presentation engine has released an image or binary semaphore. Preserve M1's per-image semaphore/reacquisition rule. If no finer present-completion mechanism is supported by the Vulkan 1.1 runtime, a deliberate documented queue/device idle operation may be used only at swapchain-generation teardown after new uses stop; it is not a steady-state frame strategy.

## Vulkan 1.1 mapping

The baseline uses `VkFence`-backed completion records and binary semaphores for submission dependencies/presentation. A monotonically increasing engine serial is maintained per actual Vulkan queue independently of the native fence representation. Timeline semaphores, synchronization2 and `vkQueueSubmit2` are optional higher-tier paths only and are not required. Resource barriers use Vulkan 1.1 `vkCmdPipelineBarrier`.

Cross-queue dependencies require semaphore ordering and matching queue-family ownership release/acquire barriers when ownership transfers. Waiting on the graphics fence alone cannot retire an object still in use by another queue. The initial M2 graph executor uses one graphics queue, so the multi-queue ticket model is first CPU-tested and only used by a runtime path when a real transfer queue is deliberately enabled.

## Swapchain generations and presentation

Swapchain-dependent views, framebuffers, render-pass compatibility objects, command buffers and per-image synchronization objects are grouped by generation. New submissions stop referencing an old generation before retirement. Every queue-use ticket for that generation must complete. The presentation engine's image/semaphore ownership is tracked separately using reacquisition/present completion or a deliberate teardown idle fallback where required. A graphics fence is not treated as presentation completion. The M1 per-image semaphore ownership rule remains intact.

## Affected Phase 0.1 requirements and decisions

- Master Architecture §4.4 (threading/ownership), §5.2 (resource lifetime/synchronization) and §14 (diagnostics/tests).
- Requirements inventory rows “Memory” and “RHI”.
- ADR-007 (RAII, generational handles and tagged allocation), ADR-015 (thread ownership) and accepted M1 ADR-023 (Vulkan frame ownership).

## Alternatives considered

- Immediate native destruction in a resource destructor: rejected because GPU/recording use may continue.
- Global `vkDeviceWaitIdle` on every release: rejected due to stalls and loss of ownership granularity. A deliberate teardown/recreation fallback is permitted only where required for presentation lifetime.
- One fence on one queue treated as global completion: rejected because independent queues have independent progress.
- Mandatory Vulkan timeline semaphores: rejected because production runtime baseline is Vulkan 1.1.
- Pervasive public `shared_ptr`: rejected by ADR-007 due to hidden ownership cycles/cost and unclear thread affinity.
- Lock-free global retirement queues: rejected until contention is measured, consistent with ADR-015.

## Compatibility consequences

- Opaque generational handles and RAII owners remain consistent with the approved memory model.
- Existing M1 frame-slot and per-image present-semaphore logic remains the first Vulkan reference implementation.
- The portable completion contract does not require every backend to expose queues or semaphores.
- M2 starts render-thread-owned; no parallel command recording or arbitrary-thread destruction is introduced.
- Device-loss cleanup may abandon native GPU work only through a backend-safe loss path; it never falsely reports completion.

## Test and migration implications

- CPU property tests randomize owner release, command recording/discard, submit, completion and multi-queue completion ordering; destruction must occur only after all required uses.
- Tests cover stale generations, device epoch invalidation, failed submission, partial creation, fence reuse, frame-context reset and reverse-order teardown.
- Vulkan validation tests cover buffer/image use, queue submission, per-image present semaphore reuse, resize/swapchain-generation retirement, shutdown and device-loss error propagation where injectable.
- M1 direct path remains a regression fixture until the RHI/graph path provides equivalent evidence.

## M2 constraints

Use render-thread ownership and Vulkan 1.1 fences/binary semaphores first. Multi-queue runtime scheduling is capability-gated and not required for the initial graph executor. This proposal does not authorize implementation.
