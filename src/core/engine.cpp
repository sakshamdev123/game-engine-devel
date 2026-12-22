#include "mengine/engine.hpp"

#ifdef MENGINE_HAS_SDL3
#include "platform/sdl3_window.hpp"
#include "graphics/vulkan/vulkan_renderer.hpp"
#endif

#include <atomic>
#include <memory>
#include <utility>

namespace mengine {

struct EngineHost::Impl {
    bool initialized{};
    std::atomic_bool active{false};
    EngineConfig config;
    InputState input;
#ifdef MENGINE_HAS_SDL3
    std::unique_ptr<platform::Sdl3Window> platform;
#ifdef MENGINE_HAS_VULKAN
    std::unique_ptr<graphics::vulkan::VulkanRenderer> renderer;
#endif
#endif
};

EngineHost::EngineHost() : impl_(std::make_unique<Impl>()) {}
EngineHost::~EngineHost() { shutdown(); }
EngineHost::EngineHost(EngineHost&&) noexcept = default;
EngineHost& EngineHost::operator=(EngineHost&&) noexcept = default;

Result<void> EngineHost::initialize(const EngineConfig& config) {
    if (!impl_) return Result<void>::failure({ErrorCode::Internal, "Invalid engine host", "EngineHost::initialize"});
    if (impl_->initialized) return Result<void>::failure({ErrorCode::InvalidArgument, "Engine already initialized", "EngineHost::initialize"});
    if (config.width <= 0 || config.height <= 0) return Result<void>::failure({ErrorCode::InvalidArgument, "Window dimensions must be positive", "EngineHost::initialize"});
    if (config.enable_vulkan && !config.create_window) return Result<void>::failure({ErrorCode::InvalidArgument, "Vulkan rendering requires an SDL window", "EngineHost::initialize"});
    impl_->config = config;
    impl_->input = InputState{};

    if (config.create_window) {
#ifdef MENGINE_HAS_SDL3
        impl_->platform = std::make_unique<platform::Sdl3Window>();
        auto platform_result = impl_->platform->initialize(config, config.enable_vulkan);
        if (!platform_result) {
            impl_->platform.reset();
            return platform_result;
        }
        if (config.enable_vulkan) {
#ifdef MENGINE_HAS_VULKAN
            impl_->renderer = std::make_unique<graphics::vulkan::VulkanRenderer>();
            auto renderer_result = impl_->renderer->initialize(impl_->platform->native_handle(), config);
            if (!renderer_result) {
                impl_->renderer.reset();
                impl_->platform->shutdown();
                impl_->platform.reset();
                return renderer_result;
            }
#else
            impl_->platform->shutdown();
            impl_->platform.reset();
            return Result<void>::failure({ErrorCode::GraphicsFailure, "MEngine was built without the Vulkan renderer", "EngineHost::initialize"});
#endif
        }
#else
        return Result<void>::failure({ErrorCode::PlatformFailure, "MEngine was built without SDL3 platform support", "EngineHost::initialize"});
#endif
    }

    impl_->initialized = true;
    impl_->active = true;
    MENGINE_LOG(LogLevel::Info, "core", "Engine initialized");
    return Result<void>::success();
}

Result<void> EngineHost::run() {
    if (!impl_ || !impl_->initialized) return Result<void>::failure({ErrorCode::NotInitialized, "Engine is not initialized", "EngineHost::run"});
    if (!impl_->config.create_window) {
        impl_->active = false;
        return Result<void>::success();
    }
#ifdef MENGINE_HAS_SDL3
    bool quit_requested = false;
    bool resized = false;
    while (impl_->active && !quit_requested) {
        impl_->input.begin_frame();
        resized = false;
#ifdef MENGINE_HAS_VULKAN
        const int wait_ms = impl_->renderer ? 16 : 100;
#else
        const int wait_ms = 100;
#endif
        impl_->platform->wait_and_pump(impl_->input, quit_requested, resized, wait_ms);
        if (resized) {
#ifdef MENGINE_HAS_VULKAN
            if (impl_->renderer) impl_->renderer->notify_resize();
#endif
        }
        if (quit_requested || !impl_->active) break;
#ifdef MENGINE_HAS_VULKAN
        if (impl_->renderer) {
            auto frame_result = impl_->renderer->render_frame();
            if (!frame_result) {
                impl_->active = false;
                return frame_result;
            }
        }
#endif
    }
#else
    impl_->active = false;
    return Result<void>::failure({ErrorCode::PlatformFailure, "MEngine was built without SDL3 platform support", "EngineHost::run"});
#endif
    impl_->active = false;
    return Result<void>::success();
}

void EngineHost::request_shutdown() noexcept { if (impl_) impl_->active.store(false, std::memory_order_release); }

void EngineHost::shutdown() noexcept {
    if (!impl_ || !impl_->initialized) return;
    impl_->active = false;
#ifdef MENGINE_HAS_SDL3
#ifdef MENGINE_HAS_VULKAN
    if (impl_->renderer) {
        impl_->renderer->shutdown();
        impl_->renderer.reset();
    }
#endif
    if (impl_->platform) {
        impl_->platform->shutdown();
        impl_->platform.reset();
    }
#endif
    impl_->initialized = false;
    MENGINE_LOG(LogLevel::Info, "core", "Engine shut down");
}

bool EngineHost::running() const noexcept { return impl_ && impl_->active.load(std::memory_order_acquire); }
const InputState& EngineHost::input_state() const noexcept {
    static const InputState empty;
    return impl_ ? impl_->input : empty;
}
const char* version_string() noexcept { return "0.1.0"; }

} // namespace mengine
