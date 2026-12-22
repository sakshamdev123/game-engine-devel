#pragma once

#include "mengine/engine.hpp"
#include <string>

struct SDL_Window;

namespace mengine::platform {

class Sdl3Window final {
public:
    Sdl3Window() = default;
    ~Sdl3Window();
    Sdl3Window(const Sdl3Window&) = delete;
    Sdl3Window& operator=(const Sdl3Window&) = delete;

    Result<void> initialize(const EngineConfig& config, bool vulkan_compatible);
    // Waits for at least one event or the timeout, then drains the pending queue.
    void wait_and_pump(InputState& input, bool& quit_requested, bool& resized, int timeout_ms);
    void drawable_size(int& width, int& height) const noexcept;
    SDL_Window* native_handle() const noexcept { return window_; }
    void shutdown() noexcept;

private:
    SDL_Window* window_{};
    bool owns_sdl_subsystems_{};
    unsigned int window_id_{};
};

} // namespace mengine::platform
