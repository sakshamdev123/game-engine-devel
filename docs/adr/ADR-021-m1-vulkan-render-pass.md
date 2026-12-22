# ADR-021: M1 Vulkan render-pass baseline

**Status:** Accepted and implemented in source; graphics compilation/runtime verification pending.

M1 uses the Vulkan 1.1 render-pass/framebuffer path. Dynamic rendering is a Vulkan 1.3 core feature and is not required for the baseline. The implementation creates a color attachment render pass with `PRESENT_SRC_KHR` final layout, image views and one framebuffer per swapchain image, then records a graphics pipeline draw in that render pass.

The triangle uses checked-in GLSL vertex/fragment source compiled to Vulkan 1.1 SPIR-V by `glslc` or `glslangValidator`. A host-visible vertex buffer contains three position/color vertices. The pipeline uses dynamic viewport/scissor and a triangle-list topology.

The implementation source is present, but no claim of a successful graphics-enabled compile, runtime rendering, resize recreation or validation-layer-clean shutdown is made until those tests have been run on a configured Vulkan host.
