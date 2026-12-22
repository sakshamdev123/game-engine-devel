#pragma once

#include "mengine/rendering/error.hpp"
#include "mengine/rendering/resource.hpp"
#include "mengine/rendering/render_pass.hpp"

#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace mengine::rendering {

class ICompletionToken {
public:
    virtual ~ICompletionToken() = default;
    [[nodiscard]] virtual RhiResult<bool> is_complete() = 0;
    // A bounded wait. Implementations must not silently busy-spin.
    [[nodiscard]] virtual RhiResult<bool> wait_for(std::chrono::nanoseconds timeout) = 0;
    [[nodiscard]] virtual std::uint64_t device_epoch() const noexcept = 0;
};

enum class CommandContextState : std::uint8_t { Initial, Recording, Executable, Submitted, Retired, Invalid };

struct Viewport {
    float x{};
    float y{};
    float width{};
    float height{};
    float min_depth{};
    float max_depth{1.0F};
};

struct Scissor {
    std::int32_t x{};
    std::int32_t y{};
    std::uint32_t width{};
    std::uint32_t height{};
};

struct DrawArguments {
    std::uint32_t vertex_count{};
    std::uint32_t instance_count{1};
    std::uint32_t first_vertex{};
    std::uint32_t first_instance{};
};

struct DrawIndexedArguments {
    std::uint32_t index_count{};
    std::uint32_t instance_count{1};
    std::uint32_t first_index{};
    std::int32_t vertex_offset{};
    std::uint32_t first_instance{};
};

struct RenderPassBeginInfo {
    std::vector<ClearColor> color_clear_values;
    ClearDepthStencil depth_stencil_clear{};
};

struct BufferCopyRegion {
    std::uint64_t source_offset{};
    std::uint64_t destination_offset{};
    std::uint64_t size_bytes{};
};

class IRenderCommandContext {
public:
    virtual ~IRenderCommandContext() = default;
    [[nodiscard]] virtual CommandContextState state() const noexcept = 0;
    [[nodiscard]] virtual RhiResult<void> begin() = 0;
    [[nodiscard]] virtual RhiResult<void> end() = 0;
    [[nodiscard]] virtual RhiResult<void> set_viewport(const Viewport& viewport) = 0;
    [[nodiscard]] virtual RhiResult<void> set_scissor(const Scissor& scissor) = 0;
    [[nodiscard]] virtual RhiResult<void> begin_render_pass(RenderPassHandle render_pass,
                                                            FramebufferHandle framebuffer,
                                                            const RenderPassBeginInfo& begin_info) = 0;
    [[nodiscard]] virtual RhiResult<void> end_render_pass() = 0;
    [[nodiscard]] virtual RhiResult<void> bind_pipeline(PipelineHandle pipeline) = 0;
    [[nodiscard]] virtual RhiResult<void> bind_binding_group(std::uint32_t group,
                                                             BindingGroupHandle binding_group) = 0;
    [[nodiscard]] virtual RhiResult<void> bind_vertex_buffer(std::uint32_t binding, BufferHandle buffer,
                                                            std::uint64_t offset) = 0;
    [[nodiscard]] virtual RhiResult<void> bind_index_buffer(BufferHandle buffer, std::uint64_t offset) = 0;
    [[nodiscard]] virtual RhiResult<void> draw(const DrawArguments& arguments) = 0;
    [[nodiscard]] virtual RhiResult<void> draw_indexed(const DrawIndexedArguments& arguments) = 0;
    [[nodiscard]] virtual RhiResult<void> copy_buffer(BufferHandle source, BufferHandle destination,
                                                     const BufferCopyRegion& region) = 0;
};

struct CommandSubmissionDesc {
    QueueIntent intent{QueueIntent::Graphics};
    std::vector<std::shared_ptr<IRenderCommandContext>> command_contexts;
    std::vector<std::shared_ptr<ICompletionToken>> waits;
    std::string debug_label;
};

class ICommandExecutor {
public:
    virtual ~ICommandExecutor() = default;
    [[nodiscard]] virtual RhiResult<std::shared_ptr<ICompletionToken>> submit(
        const CommandSubmissionDesc& submission) = 0;
};

} // namespace mengine::rendering
