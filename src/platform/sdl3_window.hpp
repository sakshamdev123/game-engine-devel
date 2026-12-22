#pragma once

#include "mengine/engine.hpp"
#include "mengine/rendering/presentation.hpp"
#include "../graphics/vulkan/vulkan_surface_provider.hpp"
#include <string>
#include <string_view>
#include <vector>

struct SDL_Window;

namespace mengine::platform {

class Sdl3Window final : public rendering::IPlatformSurface, public graphics::vulkan::VulkanSurfaceProvider {
public:
    Sdl3Window() = default;
    ~Sdl3Window();
    Sdl3Window(const Sdl3Window&) = delete;
    Sdl3Window& operator=(const Sdl3Window&) = delete;

    Result<void> initialize(const EngineConfig& config, bool vulkan_compatible, bool hidden = false);
    // Waits for at least one event or the timeout, then drains the pending queue.
    void wait_and_pump(InputState& input, bool& quit_requested, bool& resized, int timeout_ms);
    void drawable_size(int& width, int& height) const noexcept;
    SDL_Window* native_handle() const noexcept { return window_; }
    [[nodiscard]] std::string_view platform_id() const noexcept override { return "SDL3"; }
    [[nodiscard]] bool supports_backend(rendering::BackendId backend) const noexcept override;
    [[nodiscard]] bool vulkan_instance_extensions(
        std::vector<std::string>& extensions, std::string& error) const override;
    [[nodiscard]] bool create_vulkan_surface(
        VkInstance instance, VkSurfaceKHR& surface, std::string& error) const override;
    void drawable_size_pixels(std::uint32_t& width, std::uint32_t& height) const noexcept override;
    void shutdown() noexcept;

private:
    SDL_Window* window_{};
    bool owns_sdl_subsystems_{};
    bool vulkan_compatible_{};
    unsigned int window_id_{};
};

} // namespace mengine::platform
