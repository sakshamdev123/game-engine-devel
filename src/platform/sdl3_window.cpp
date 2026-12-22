#include "sdl3_window.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

namespace mengine::platform {

Sdl3Window::~Sdl3Window() { shutdown(); }

Result<void> Sdl3Window::initialize(const EngineConfig& config, bool vulkan_compatible) {
    if (window_ || owns_sdl_subsystems_) {
        return Result<void>::failure({ErrorCode::InvalidArgument, "SDL window is already initialized", "Sdl3Window::initialize"});
    }
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        return Result<void>::failure({ErrorCode::PlatformFailure, SDL_GetError(), "SDL_Init"});
    }
    owns_sdl_subsystems_ = true;

    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (vulkan_compatible) flags |= SDL_WINDOW_VULKAN;
    window_ = SDL_CreateWindow(config.application_name.c_str(), config.width, config.height, flags);
    if (!window_) {
        const std::string error = SDL_GetError();
        shutdown();
        return Result<void>::failure({ErrorCode::PlatformFailure, error, "SDL_CreateWindow"});
    }
    window_id_ = SDL_GetWindowID(window_);
    if (window_id_ == 0) {
        const std::string error = SDL_GetError();
        shutdown();
        return Result<void>::failure({ErrorCode::PlatformFailure, error, "SDL_GetWindowID"});
    }
    return Result<void>::success();
}

void Sdl3Window::wait_and_pump(InputState& input, bool& quit_requested, bool& resized, int timeout_ms) {
    SDL_Event event{};
    if (SDL_WaitEventTimeout(&event, timeout_ms)) {
        // Process the event returned by the wait before draining the queue.
        const auto process = [&](const SDL_Event& current) {
            if (current.type == SDL_EVENT_QUIT) {
                quit_requested = true;
                return;
            }
            switch (current.type) {
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                if (current.window.windowID == window_id_) quit_requested = true;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
            case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            case SDL_EVENT_WINDOW_MINIMIZED:
            case SDL_EVENT_WINDOW_RESTORED:
                if (current.window.windowID == window_id_) resized = true;
                break;
            case SDL_EVENT_WINDOW_FOCUS_LOST:
                if (current.window.windowID == window_id_) input.apply({InputEventType::FocusLost});
                break;
            case SDL_EVENT_KEY_DOWN:
                if (current.key.windowID == window_id_) input.apply({InputEventType::KeyDown, static_cast<int>(current.key.scancode), 0, 0, current.key.repeat});
                break;
            case SDL_EVENT_KEY_UP:
                if (current.key.windowID == window_id_) input.apply({InputEventType::KeyUp, static_cast<int>(current.key.scancode)});
                break;
            case SDL_EVENT_MOUSE_MOTION:
                if (current.motion.windowID == window_id_) input.apply({InputEventType::MouseMove, 0, current.motion.x, current.motion.y});
                break;
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                if (current.button.windowID == window_id_) input.apply({InputEventType::MouseButtonDown, static_cast<int>(current.button.button)});
                break;
            case SDL_EVENT_MOUSE_BUTTON_UP:
                if (current.button.windowID == window_id_) input.apply({InputEventType::MouseButtonUp, static_cast<int>(current.button.button)});
                break;
            case SDL_EVENT_MOUSE_WHEEL: {
                const float direction = current.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -1.0f : 1.0f;
                if (current.wheel.windowID == window_id_) input.apply({InputEventType::MouseWheel, 0, current.wheel.x * direction, current.wheel.y * direction});
                break;
            }
            default:
                break;
            }
        };
        process(event);
        while (SDL_PollEvent(&event)) process(event);
    }
}

void Sdl3Window::drawable_size(int& width, int& height) const noexcept {
    width = height = 0;
    if (window_) (void)SDL_GetWindowSizeInPixels(window_, &width, &height);
}

void Sdl3Window::shutdown() noexcept {
    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
        window_id_ = 0;
    }
    if (owns_sdl_subsystems_) {
        SDL_QuitSubSystem(SDL_INIT_VIDEO | SDL_INIT_EVENTS);
        owns_sdl_subsystems_ = false;
    }
}

} // namespace mengine::platform
