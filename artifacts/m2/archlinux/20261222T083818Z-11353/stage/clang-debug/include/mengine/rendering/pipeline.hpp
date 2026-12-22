#pragma once

#include "mengine/rendering/render_pass.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace mengine::rendering {

enum class ShaderStage : std::uint8_t { Vertex, Fragment, Compute };
enum class ShaderArtifactFormat : std::uint8_t { Unknown, SpirV, BackendNative };

struct ShaderInterfaceBinding {
    std::uint32_t group{};
    std::uint32_t binding{};
    std::uint32_t array_count{1};
    std::uint8_t visibility_mask{};
    std::string logical_name;
};

struct ShaderInterfaceMetadata {
    std::vector<ShaderInterfaceBinding> bindings;
    std::vector<std::uint32_t> vertex_location_inputs;
    std::vector<std::uint32_t> fragment_location_outputs;
};

struct ShaderArtifactDesc {
    ShaderStage stage{ShaderStage::Vertex};
    ShaderArtifactFormat format{ShaderArtifactFormat::Unknown};
    std::string entry_point{"main"};
    std::string target_profile;
    std::string source_hash;
    std::string output_hash;
    std::string compiler_identity;
    std::vector<std::byte> bytecode;
    ShaderInterfaceMetadata interface_metadata;
};

enum class BindingResourceKind : std::uint8_t { UniformBuffer, StorageBuffer, SampledTexture, StorageTexture, Sampler };

struct LogicalBindingDesc {
    std::uint32_t binding{};
    BindingResourceKind resource_kind{BindingResourceKind::UniformBuffer};
    std::uint32_t array_count{1};
    std::uint8_t shader_visibility_mask{};
    std::string debug_name;
};

struct BindingGroupLayoutDesc {
    std::uint32_t group{};
    std::vector<LogicalBindingDesc> bindings;
};

struct PipelineLayoutDesc {
    std::vector<BindingGroupLayoutDesc> groups;
    // Non-zero only when the selected backend profile can represent this
    // explicitly. It is not a cross-backend guarantee.
    std::uint32_t push_constant_bytes{};
};

struct BufferBindingDesc {
    std::uint32_t binding{};
    BufferHandle buffer{};
    std::uint64_t offset{};
    std::uint64_t range{};
};

struct TextureBindingDesc {
    std::uint32_t binding{};
    TextureViewHandle view{};
};

struct SamplerBindingDesc {
    std::uint32_t binding{};
    SamplerHandle sampler{};
};

struct BindingGroupDesc {
    BindingGroupLayoutHandle layout{};
    std::vector<BufferBindingDesc> buffers;
    std::vector<TextureBindingDesc> textures;
    std::vector<SamplerBindingDesc> samplers;
};

enum class PrimitiveTopology : std::uint8_t { TriangleList, TriangleStrip, LineList, LineStrip, PointList };
enum class CullMode : std::uint8_t { None, Front, Back, FrontAndBack };
enum class FrontFace : std::uint8_t { Clockwise, CounterClockwise };
enum class BlendFactor : std::uint8_t { Zero, One, SourceAlpha, OneMinusSourceAlpha, DestinationAlpha, OneMinusDestinationAlpha };
enum class BlendOperation : std::uint8_t { Add, Subtract, ReverseSubtract, Min, Max };

struct BlendState {
    bool enabled{};
    BlendFactor source_color{BlendFactor::One};
    BlendFactor destination_color{BlendFactor::Zero};
    BlendOperation color_operation{BlendOperation::Add};
    BlendFactor source_alpha{BlendFactor::One};
    BlendFactor destination_alpha{BlendFactor::Zero};
    BlendOperation alpha_operation{BlendOperation::Add};
};

struct DepthStencilState {
    bool depth_test_enabled{};
    bool depth_write_enabled{};
    CompareOperation depth_compare{CompareOperation::Less};
    bool stencil_test_enabled{};
};

struct VertexAttributeDesc {
    std::uint32_t location{};
    std::uint32_t binding{};
    std::uint32_t offset{};
    PixelFormat format{PixelFormat::Unknown};
};

struct VertexBindingDesc {
    std::uint32_t binding{};
    std::uint32_t stride{};
    bool per_instance{};
};

struct GraphicsPipelineDesc {
    ShaderHandle vertex_shader{};
    ShaderHandle fragment_shader{};
    PipelineLayoutDesc layout;
    RenderPassSignature render_pass;
    PrimitiveTopology topology{PrimitiveTopology::TriangleList};
    CullMode cull_mode{CullMode::None};
    FrontFace front_face{FrontFace::CounterClockwise};
    DepthStencilState depth_stencil{};
    std::vector<BlendState> blend_states;
    std::vector<VertexBindingDesc> vertex_bindings;
    std::vector<VertexAttributeDesc> vertex_attributes;
    std::string debug_name;
};

} // namespace mengine::rendering
