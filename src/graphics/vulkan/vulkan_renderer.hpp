#pragma once

#include "mengine/engine.hpp"
#include <cstdint>

struct SDL_Window;

namespace mengine::graphics::vulkan {

class VulkanRenderer final {
public:
    VulkanRenderer();
    ~VulkanRenderer();
    VulkanRenderer(const VulkanRenderer&) = delete;
    VulkanRenderer& operator=(const VulkanRenderer&) = delete;

    Result<void> initialize(SDL_Window* window, const EngineConfig& config);
    Result<void> render_frame();
    void notify_resize() noexcept;
    [[nodiscard]] std::uint64_t swapchain_generation() const noexcept;
    [[nodiscard]] bool validation_enabled() const noexcept;
    [[nodiscard]] std::uint64_t validation_error_count() const noexcept;
    [[nodiscard]] std::uint64_t validation_warning_count() const noexcept;
    void shutdown() noexcept;

private:
    struct Impl;
    Impl* impl_{};
};

} // namespace mengine::graphics::vulkan
