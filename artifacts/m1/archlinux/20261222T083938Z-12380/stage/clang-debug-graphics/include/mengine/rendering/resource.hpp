#pragma once

#include "mengine/rendering/capabilities.hpp"

#include <cstdint>
#include <string>

namespace mengine::rendering {

enum class ResourceKind : std::uint8_t {
    Invalid, Buffer, Texture, TextureView, Sampler, Shader, BindingGroupLayout,
    BindingGroup, PipelineLayout, Pipeline, RenderPass, Framebuffer
};

struct ResourceId {
    std::uint32_t slot{UINT32_MAX};
    std::uint32_t generation{};
    std::uint64_t device_epoch{};
    ResourceKind kind{ResourceKind::Invalid};

    [[nodiscard]] constexpr bool valid() const noexcept {
        return slot != UINT32_MAX && generation != 0 && device_epoch != 0 && kind != ResourceKind::Invalid;
    }
    friend constexpr bool operator==(const ResourceId&, const ResourceId&) noexcept = default;
};

template <ResourceKind Kind>
struct ResourceHandle {
    static_assert(Kind != ResourceKind::Invalid);
    std::uint32_t slot{UINT32_MAX};
    std::uint32_t generation{};
    std::uint64_t device_epoch{};

    [[nodiscard]] constexpr bool valid() const noexcept {
        return slot != UINT32_MAX && generation != 0 && device_epoch != 0;
    }
    [[nodiscard]] constexpr ResourceId id() const noexcept {
        return {slot, generation, device_epoch, Kind};
    }
    friend constexpr bool operator==(const ResourceHandle&, const ResourceHandle&) noexcept = default;
};

using BufferHandle = ResourceHandle<ResourceKind::Buffer>;
using TextureHandle = ResourceHandle<ResourceKind::Texture>;
using TextureViewHandle = ResourceHandle<ResourceKind::TextureView>;
using SamplerHandle = ResourceHandle<ResourceKind::Sampler>;
using ShaderHandle = ResourceHandle<ResourceKind::Shader>;
using BindingGroupLayoutHandle = ResourceHandle<ResourceKind::BindingGroupLayout>;
using BindingGroupHandle = ResourceHandle<ResourceKind::BindingGroup>;
using PipelineLayoutHandle = ResourceHandle<ResourceKind::PipelineLayout>;
using PipelineHandle = ResourceHandle<ResourceKind::Pipeline>;
using RenderPassHandle = ResourceHandle<ResourceKind::RenderPass>;
using FramebufferHandle = ResourceHandle<ResourceKind::Framebuffer>;

enum class BufferUsage : std::uint32_t {
    None = 0,
    Vertex = 1u << 0u,
    Index = 1u << 1u,
    Uniform = 1u << 2u,
    Storage = 1u << 3u,
    TransferSource = 1u << 4u,
    TransferDestination = 1u << 5u
};
[[nodiscard]] constexpr BufferUsage operator|(BufferUsage lhs, BufferUsage rhs) noexcept {
    return static_cast<BufferUsage>(static_cast<std::uint32_t>(lhs) | static_cast<std::uint32_t>(rhs));
}
[[nodiscard]] constexpr bool contains(BufferUsage set, BufferUsage value) noexcept {
    return (static_cast<std::uint32_t>(set) & static_cast<std::uint32_t>(value)) ==
           static_cast<std::uint32_t>(value);
}

enum class CpuAccess : std::uint8_t { None, Write, Read, ReadWrite };
enum class MemoryIntent : std::uint8_t { DeviceLocal, CpuToGpu, GpuToCpu, CpuVisibleCoherentPreferred };

struct BufferDesc {
    std::uint64_t size_bytes{};
    BufferUsage usage{BufferUsage::None};
    CpuAccess cpu_access{CpuAccess::None};
    MemoryIntent memory{MemoryIntent::DeviceLocal};
    std::uint64_t required_alignment{1};
    std::string debug_name;
};

enum class TextureDimension : std::uint8_t { D1, D2, D3 };
enum class TextureAspect : std::uint8_t { Color, Depth, Stencil, DepthStencil };

struct TextureDesc {
    TextureDimension dimension{TextureDimension::D2};
    std::uint32_t width{1};
    std::uint32_t height{1};
    std::uint32_t depth{1};
    std::uint32_t mip_levels{1};
    std::uint32_t array_layers{1};
    std::uint32_t sample_count{1};
    PixelFormat format{PixelFormat::Unknown};
    TextureUsage usage{TextureUsage::None};
    MemoryIntent memory{MemoryIntent::DeviceLocal};
    std::string debug_name;
};

struct TextureViewDesc {
    PixelFormat format{PixelFormat::Unknown};
    TextureAspect aspect{TextureAspect::Color};
    std::uint32_t base_mip_level{};
    std::uint32_t mip_level_count{1};
    std::uint32_t base_array_layer{};
    std::uint32_t array_layer_count{1};
};

enum class Filter : std::uint8_t { Nearest, Linear };
enum class AddressMode : std::uint8_t { Repeat, MirroredRepeat, ClampToEdge, ClampToBorder };
enum class CompareOperation : std::uint8_t { Never, Less, Equal, LessEqual, Greater, NotEqual, GreaterEqual, Always };

struct SamplerDesc {
    Filter min_filter{Filter::Linear};
    Filter mag_filter{Filter::Linear};
    Filter mip_filter{Filter::Linear};
    AddressMode address_u{AddressMode::Repeat};
    AddressMode address_v{AddressMode::Repeat};
    AddressMode address_w{AddressMode::Repeat};
    bool compare_enabled{};
    CompareOperation compare{CompareOperation::Always};
    float max_anisotropy{1.0F};
};

struct DescriptorValidation {
    bool valid{true};
    std::string reason;
};

[[nodiscard]] inline DescriptorValidation validate_buffer_desc(const BufferDesc& desc) {
    if (desc.size_bytes == 0) return {false, "buffer size must be greater than zero"};
    if (desc.usage == BufferUsage::None) return {false, "buffer must declare at least one usage"};
    if (desc.required_alignment == 0) return {false, "buffer alignment must be non-zero"};
    return {};
}

[[nodiscard]] inline DescriptorValidation validate_texture_desc(const TextureDesc& desc) {
    if (desc.width == 0 || desc.height == 0 || desc.depth == 0)
        return {false, "texture dimensions must be non-zero"};
    if (desc.mip_levels == 0 || desc.array_layers == 0 || desc.sample_count == 0)
        return {false, "texture mip, layer and sample counts must be non-zero"};
    if (desc.format == PixelFormat::Unknown) return {false, "texture format must be specified"};
    if (desc.usage == TextureUsage::None) return {false, "texture must declare at least one usage"};
    if (desc.dimension == TextureDimension::D1 && (desc.height != 1 || desc.depth != 1))
        return {false, "1D texture height and depth must equal one"};
    if (desc.dimension == TextureDimension::D2 && desc.depth != 1)
        return {false, "2D texture depth must equal one"};
    if (desc.dimension != TextureDimension::D2 && desc.array_layers != 1)
        return {false, "only 2D textures may declare array layers in the initial RHI profile"};
    const auto largest_dimension = desc.dimension == TextureDimension::D1
        ? desc.width : (desc.dimension == TextureDimension::D2
            ? (desc.width > desc.height ? desc.width : desc.height)
            : (desc.width > desc.height ? (desc.width > desc.depth ? desc.width : desc.depth)
                                        : (desc.height > desc.depth ? desc.height : desc.depth)));
    std::uint32_t maximum_mip_levels = 1;
    for (auto dimension = largest_dimension; dimension > 1; dimension >>= 1u) ++maximum_mip_levels;
    if (desc.mip_levels > maximum_mip_levels)
        return {false, "texture mip count exceeds the maximum for its dimensions"};
    if (desc.sample_count > 1 && desc.mip_levels != 1)
        return {false, "multisampled textures must have one mip level"};
    if (desc.sample_count > 1 && contains(desc.usage, TextureUsage::Storage))
        return {false, "multisampled storage textures are not in the portable M2 profile"};
    return {};
}

[[nodiscard]] inline DescriptorValidation validate_texture_capabilities(
    const TextureDesc& desc, const BackendCapabilities& capabilities) {
    const auto basic = validate_texture_desc(desc);
    if (!basic.valid) return basic;
    if (!capabilities.supports_format(desc.format, desc.usage, desc.sample_count)) {
        return {false, "selected backend does not support the requested format/usage/sample-count combination"};
    }
    return {};
}

[[nodiscard]] inline DescriptorValidation validate_texture_view_desc(
    const TextureDesc& texture, const TextureViewDesc& view) {
    if (view.format == PixelFormat::Unknown) return {false, "texture view format must be specified"};
    if (view.format != texture.format)
        return {false, "format reinterpretation is not part of the portable M2 texture-view contract"};
    if (view.mip_level_count == 0 || view.array_layer_count == 0)
        return {false, "texture view ranges must be non-empty"};
    if (view.base_mip_level >= texture.mip_levels ||
        view.mip_level_count > texture.mip_levels - view.base_mip_level)
        return {false, "texture view mip range is out of bounds"};
    if (view.base_array_layer >= texture.array_layers ||
        view.array_layer_count > texture.array_layers - view.base_array_layer)
        return {false, "texture view layer range is out of bounds"};
    return {};
}

} // namespace mengine::rendering
