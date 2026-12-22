# Proposed M2 Source-Tree Changes

**Implementation status:** Increment 1 public contract headers and CPU tests are now implemented. The remaining paths below are planned for subsequent increments and are not yet implemented. Future backend identities are documented/tested through capability fixtures; no empty GL/GLES/WebGL2/WebGPU backend targets are to be added.

```text
include/mengine/rendering/
  backend.hpp                 # Five independent backend identities; no native API types
  capabilities.hpp            # Feature/limit/format/usage/execution capability snapshots
  device.hpp                  # Device request, physical-device info, device interface
  execution.hpp               # Ordered render command context/executor; no assumed native queues
  resource.hpp                # Opaque IDs, descriptors, RAII owners, views
  pipeline.hpp                # Shader artifacts, logical bindings, pipeline descriptors
  render_pass.hpp             # Portable attachment/load/store compatibility descriptors
  presentation.hpp            # IPresentationTarget; optional explicit swapchain extension
  extensions.hpp              # Optional typed native queue/query/compute/native-access interfaces
  render_graph/
    graph.hpp                 # Imported/transient resource/version/pass declarations
    compiled_graph.hpp        # Immutable compile result and diagnostics

src/rendering/
  rhi/
    resource_registry.cpp
    deferred_destruction.cpp
    capability_validation.cpp
    command_lifetime.cpp
    completion_tracking.cpp
  backend_vulkan/
    vulkan_backend.cpp
    vulkan_device.cpp
    vulkan_queue.cpp
    vulkan_command.cpp
    vulkan_buffer.cpp
    vulkan_texture.cpp
    vulkan_sampler.cpp
    vulkan_pipeline.cpp
    vulkan_render_pass.cpp
    vulkan_barriers.cpp
    vulkan_presentation.cpp
  rendergraph/
    graph_builder.cpp
    graph_validation.cpp
    dependency_compiler.cpp
    lifetime_analysis.cpp
    transient_allocator.cpp
    barrier_planner.cpp
    graph_executor.cpp
    graph_debug_export.cpp
  renderer2d/
    camera2d.cpp
    sprite_batch.cpp
    sprite_pipeline.cpp
    glyph_atlas_text.cpp
  renderer3d/
    mesh.cpp
    camera3d.cpp
    forward_renderer.cpp

tools/shaderc/
  main.cpp                    # Host-native MEngine shader CLI
  dependency_scan.cpp         # Include graph and canonical dependency manifest
  artifact_manifest.cpp       # Tool/profile/input/output identities and hashes
  reflection_metadata.cpp    # Narrow M2 pipeline interface metadata

tests/
  rhi_cpu/
  rendergraph_cpu/
  shader_tool/
  vulkan_rhi/
  rendergraph_vulkan/
  renderer2d/
  renderer3d/
  backend_conformance/        # Reusable contract suite; Vulkan adapter only in M2
  graphics_regression/

benchmarks/
  rendering2d/                # Deterministic sample manifest and raw/results JSON
  forward3d/                  # Deterministic sample manifest and raw/results JSON

examples/
  rendergraph_triangle/
  rendergraph_2d/
  rendergraph_forward3d/

artifacts/m2/
  capabilities/               # Actual queried device reports, per run/device
  graph/                      # DOT/JSON and barrier/lifetime exports
  shaders/                    # Shader manifests and SPIR-V digest/validation records
  captures/                   # Actual capture file plus tool/device/commit/hash metadata
  benchmarks/                 # Results with machine/compiler/GPU provenance
```

## Module dependency rules

- `include/mengine/rendering` contains backend-neutral public contracts and opaque/forward-declared types only.
- `src/rendering/backend_vulkan` may include Vulkan headers and depend on RHI contracts. M2 implements this backend only.
- `src/platform/sdl3` owns SDL3 and implements the platform surface provider; neither RHI nor graph includes SDL headers.
- `src/rendering/rendergraph` depends on RHI contracts, not on `backend_vulkan`.
- `renderer2d`/`renderer3d` depend on RHI + RenderGraph, not Vulkan/SDL.
- `tools/shaderc` is a host-native tool under ADR-013; it emits target shader artifacts and does not link target runtime modules.
- `tests/backend_conformance` contains reusable test definitions/adapters; it does not create empty native backend targets or claim implementation.
- Future `rhi_opengl`, `rhi_gles`, `rhi_webgl2` and optional `rhi_webgpu` remain independent backend modules when their milestones are authorized.
- All component targets remain private implementation targets linked into monolithic `mengine_static` and `mengine_shared` products under ADR-012.
```
