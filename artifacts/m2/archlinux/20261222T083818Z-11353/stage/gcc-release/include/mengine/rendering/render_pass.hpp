#pragma once

#include "mengine/rendering/resource.hpp"

#include <cstdint>
#include <vector>

namespace mengine::rendering {

enum class AttachmentLoadOp : std::uint8_t { Load, Clear, DontCare };
enum class AttachmentStoreOp : std::uint8_t { Store, DontCare };

struct ClearColor {
    float r{};
    float g{};
    float b{};
    float a{1.0F};
};

struct ClearDepthStencil {
    float depth{1.0F};
    std::uint32_t stencil{};
};

struct AttachmentDesc {
    PixelFormat format{PixelFormat::Unknown};
    std::uint32_t sample_count{1};
    AttachmentLoadOp load{AttachmentLoadOp::Clear};
    AttachmentStoreOp store{AttachmentStoreOp::Store};
    AttachmentLoadOp stencil_load{AttachmentLoadOp::DontCare};
    AttachmentStoreOp stencil_store{AttachmentStoreOp::DontCare};
};

struct RenderPassSignature {
    std::vector<AttachmentDesc> color_attachments;
    bool has_depth_stencil{};
    AttachmentDesc depth_stencil_attachment{};
    std::uint32_t subpass_count{1};
};

struct FramebufferAttachment {
    TextureViewHandle view{};
};

struct FramebufferDesc {
    RenderPassHandle render_pass{};
    std::vector<FramebufferAttachment> color_attachments;
    FramebufferAttachment depth_stencil_attachment{};
    std::uint32_t width{};
    std::uint32_t height{};
    std::uint32_t layers{1};
};

} // namespace mengine::rendering
