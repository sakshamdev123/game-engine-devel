#include "sdl3_window.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

namespace mengine::platform {

Sdl3Window::~Sdl3Window() { shutdown(); }

Result<void> Sdl3Window::initialize(const EngineConfig& config, bool vulkan_compatible, bool hidden) {
    if (window_ || owns_sdl_subsystems_) {
        return Result<void>::failure({ErrorCode::InvalidArgument, "SDL window is already initialized", "Sdl3Window::initialize"});
    }
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        return Result<void>::failure({ErrorCode::PlatformFailure, SDL_GetError(), "SDL_Init"});
    }
    owns_sdl_subsystems_ = true;

    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (vulkan_compatible) flags |= SDL_WINDOW_VULKAN;
    if (hidden) flags |= SDL_WINDOW_HIDDEN;
    vulkan_compatible_ = vulkan_compatible;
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

bool Sdl3Window::supports_backend(rendering::BackendId backend) const noexcept {
    return backend == rendering::BackendId::Vulkan && window_ != nullptr && vulkan_compatible_;
}

bool Sdl3Window::vulkan_instance_extensions(
    std::vector<std::string>& extensions, std::string& error) const {
    extensions.clear();
    if (!supports_backend(rendering::BackendId::Vulkan)) {
        error = "SDL3 window was not created with Vulkan support";
        return false;
    }
    Uint32 count = 0;
    const char* const* names = SDL_Vulkan_GetInstanceExtensions(&count);
    if (!names || count == 0) {
        error = SDL_GetError();
        if (error.empty()) error = "SDL_Vulkan_GetInstanceExtensions returned no extensions";
        return false;
    }
    extensions.reserve(count);
    for (Uint32 i = 0; i < count; ++i) {
        if (names[i] && *names[i]) extensions.emplace_back(names[i]);
    }
    return !extensions.empty();
}

bool Sdl3Window::create_vulkan_surface(
    VkInstance instance, VkSurfaceKHR& surface, std::string& error) const {
    surface = VK_NULL_HANDLE;
    if (!supports_backend(rendering::BackendId::Vulkan)) {
        error = "SDL3 Vulkan surface requested for a non-Vulkan window";
        return false;
    }
    if (!SDL_Vulkan_CreateSurface(window_, instance, nullptr, &surface)) {
        error = SDL_GetError();
        if (error.empty()) error = "SDL_Vulkan_CreateSurface failed";
        return false;
    }
    return surface != VK_NULL_HANDLE;
}

void Sdl3Window::drawable_size_pixels(std::uint32_t& width, std::uint32_t& height) const noexcept {
    int pixel_width = 0;
    int pixel_height = 0;
    drawable_size(pixel_width, pixel_height);
    width = pixel_width > 0 ? static_cast<std::uint32_t>(pixel_width) : 0u;
    height = pixel_height > 0 ? static_cast<std::uint32_t>(pixel_height) : 0u;
}

void Sdl3Window::shutdown() noexcept {
    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
        window_id_ = 0;
        vulkan_compatible_ = false;
    }
    if (owns_sdl_subsystems_) {
        SDL_QuitSubSystem(SDL_INIT_VIDEO | SDL_INIT_EVENTS);
        owns_sdl_subsystems_ = false;
    }
}

} // namespace mengine::platform
