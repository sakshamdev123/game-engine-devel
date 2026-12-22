# ADR-023: Vulkan frame synchronization and swapchain ownership

**Status:** Accepted for M1 implementation

M1 uses two CPU frame slots. Each slot owns one image-available semaphore and one initially-signaled in-flight fence. Every swapchain image owns its own render-finished semaphore and an image-in-flight fence association. The per-image present semaphore prevents a frame-slot semaphore from being reused merely because a graphics fence signaled while the presentation engine may still be waiting on it.

The frame order is:

1. Wait for the current frame-slot fence.
2. Acquire a swapchain image, signaling that slot's image-available semaphore.
3. If the acquired image is already associated with an in-flight fence, wait for it.
4. Record/reset the image command buffer.
5. Reset the frame-slot fence immediately before queue submission.
6. Submit while waiting at the color-attachment-output stage; signal the acquired image's render-finished semaphore and the frame-slot fence.
7. Present while waiting on the acquired image's render-finished semaphore.
8. Advance the frame slot; recreate after out-of-date/suboptimal presentation or a resize event.

The implementation uses `vkDeviceWaitIdle` only at explicit whole-device retirement points: synchronous swapchain recreation and final renderer shutdown. Normal frame pacing uses per-slot fences and image ownership tracking.

Swapchain-dependent command buffers, framebuffers, pipeline/render pass, image views, and per-image semaphores are destroyed before the swapchain. The device is destroyed before its surface and instance. The vertex buffer and its memory are released before the logical device.

This ADR defines the intended implementation. Runtime validation output is still required before the synchronization and cleanup behavior can be accepted on real software and hardware Vulkan implementations.
