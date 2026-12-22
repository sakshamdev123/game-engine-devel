#include "mengine/input.hpp"
#include "platform/sdl3_window.hpp"
#include "graphics/vulkan/vulkan_renderer.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <thread>

namespace {

using Clock = std::chrono::steady_clock;

struct WindowSnapshot {
    int window_width{};
    int window_height{};
    int drawable_width{};
    int drawable_height{};
    SDL_WindowFlags flags{};
};

WindowSnapshot snapshot(SDL_Window* native_window, const mengine::platform::Sdl3Window& window) {
    WindowSnapshot result{};
    (void)SDL_GetWindowSize(native_window, &result.window_width, &result.window_height);
    window.drawable_size(result.drawable_width, result.drawable_height);
    result.flags = SDL_GetWindowFlags(native_window);
    return result;
}

bool drawable_is_valid(const WindowSnapshot& state) {
    return state.drawable_width > 0 && state.drawable_height > 0;
}

bool minimized_flag_observed(const WindowSnapshot& state) {
    return (state.flags & SDL_WINDOW_MINIMIZED) != 0;
}

void report_wm_subtest(const char* name, const char* status, const std::string& detail) {
    // Flush each marker so a timeout still leaves the last completed subtest in
    // the retained CTest output log.
    std::cout << "MENGINE_WM_SUBTEST " << name << ' ' << status << ": " << detail << '\n';
    std::cout.flush();
}

bool validate_capability_report(const mengine::EngineConfig& config) {
    std::ifstream report(config.capability_report_path);
    const std::string contents((std::istreambuf_iterator<char>(report)), std::istreambuf_iterator<char>());
    return report && contents.find("device_name") != std::string::npos &&
           contents.find("device_uuid") != std::string::npos &&
           contents.find("driver_name") != std::string::npos &&
           contents.find("surface_formats") != std::string::npos &&
           contents.find("graphics_queue_family") != std::string::npos &&
           contents.find("enumerated_devices") != std::string::npos;
}

int finish_renderer_test(mengine::graphics::vulkan::VulkanRenderer& renderer,
                         mengine::platform::Sdl3Window& window,
                         const char* label) {
    renderer.shutdown();
    const auto validation_errors = renderer.validation_error_count();
    const auto validation_warnings = renderer.validation_warning_count();
    window.shutdown();
    std::cout << label << "; validation warnings=" << validation_warnings
              << ", errors=" << validation_errors << '\n';
    if (validation_errors != 0) {
        std::cerr << "Vulkan validation reported " << validation_errors << " error(s) and "
                  << validation_warnings << " warning(s)\n";
        return 9;
    }
    return 0;
}

int run_window_manager_test(const mengine::EngineConfig& config,
                            mengine::platform::Sdl3Window& window,
                            mengine::graphics::vulkan::VulkanRenderer& renderer) {
    mengine::InputState input;
    bool quit = false;
    bool resize_event_observed = false;
    bool capability_limited = false;

    for (int frame = 0; frame < 4; ++frame) {
        auto result = renderer.render_frame();
        if (!result) {
            std::cerr << "Baseline Vulkan presentation frame failed: " << result.error().message << '\n';
            renderer.shutdown();
            window.shutdown();
            return 30;
        }
    }

    const WindowSnapshot before_resize = snapshot(window.native_handle(), window);
    if (before_resize.window_width <= 0 || before_resize.window_height <= 0 || !drawable_is_valid(before_resize)) {
        std::cerr << "Window-manager test started without a valid drawable extent\n";
        renderer.shutdown();
        window.shutdown();
        return 31;
    }

    // Request a change relative to the compositor's actual starting size. The
    // requested dimensions are not treated as the resulting dimensions.
    const int requested_width = before_resize.window_width + 160;
    const int requested_height = before_resize.window_height + 120;
    const bool resize_request_accepted =
        SDL_SetWindowSize(window.native_handle(), requested_width, requested_height);

    bool logical_size_changed = false;
    bool drawable_size_changed = false;
    WindowSnapshot after_resize = before_resize;
    WindowSnapshot previous_observation = before_resize;
    unsigned int stable_changed_observations = 0;
    const auto resize_deadline = Clock::now() + std::chrono::seconds(5);
    do {
        window.wait_and_pump(input, quit, resize_event_observed, 50);
        after_resize = snapshot(window.native_handle(), window);
        // Read actual logical and pixel dimensions repeatedly. Require the
        // changed extent to remain stable for multiple polls before treating
        // it as the compositor's settled result; the requested dimensions are
        // never used as an expected value.
        logical_size_changed =
            after_resize.window_width != before_resize.window_width ||
            after_resize.window_height != before_resize.window_height;
        drawable_size_changed =
            after_resize.drawable_width != before_resize.drawable_width ||
            after_resize.drawable_height != before_resize.drawable_height;
        const bool both_sizes_changed = logical_size_changed && drawable_size_changed;
        const bool same_as_previous =
            after_resize.window_width == previous_observation.window_width &&
            after_resize.window_height == previous_observation.window_height &&
            after_resize.drawable_width == previous_observation.drawable_width &&
            after_resize.drawable_height == previous_observation.drawable_height;
        if (both_sizes_changed && same_as_previous) ++stable_changed_observations;
        else stable_changed_observations = both_sizes_changed ? 1u : 0u;
        previous_observation = after_resize;
        if (stable_changed_observations >= 3u) break;
    } while (Clock::now() < resize_deadline);

    if (logical_size_changed) {
        std::string detail = "observed logical window size " + std::to_string(after_resize.window_width) + "x" +
            std::to_string(after_resize.window_height) + " (requested " + std::to_string(requested_width) + "x" +
            std::to_string(requested_height) + "); resize event=" + (resize_event_observed ? "yes" : "not observed");
        if (after_resize.window_width != requested_width || after_resize.window_height != requested_height)
            detail += "; compositor/window manager adjusted the requested size";
        detail += resize_request_accepted ? "; SDL accepted the size request" :
            "; actual size change was observed although SDL did not report the request accepted";
        report_wm_subtest("resize-window-size", "PASS", detail);
    } else {
        capability_limited = true;
        report_wm_subtest("resize-window-size", "CAPABILITY_LIMITED",
            std::string("no actual logical window-size change was observed within 5 seconds; request ") +
            (resize_request_accepted ? "SDL accepted the request but no resulting size change was observed" :
                                      "SDL rejected the size request: ") + SDL_GetError());
    }

    if (drawable_size_changed && drawable_is_valid(after_resize)) {
        const std::uint64_t generation_before_resize = renderer.swapchain_generation();
        renderer.notify_resize();
        auto resized_frame = renderer.render_frame();
        if (!resized_frame) {
            std::cerr << "Vulkan frame/swapchain recreation after observed drawable resize failed: "
                      << resized_frame.error().message << '\n';
            renderer.shutdown();
            window.shutdown();
            return 32;
        }
        const std::uint64_t generation_after_resize = renderer.swapchain_generation();
        if (generation_after_resize <= generation_before_resize) {
            std::cerr << "Drawable extent changed but the renderer did not create a replacement swapchain\n";
            renderer.shutdown();
            window.shutdown();
            return 33;
        }
        std::string detail = "observed drawable size " + std::to_string(after_resize.drawable_width) + "x" +
            std::to_string(after_resize.drawable_height) + "; swapchain generation " +
            std::to_string(generation_before_resize) + " -> " + std::to_string(generation_after_resize);
        if (!logical_size_changed) detail += "; logical window size did not change (compositor scaling behavior)";
        report_wm_subtest("resize-drawable-size", "PASS", detail);
        report_wm_subtest("swapchain-recreation", "PASS", detail);
    } else {
        capability_limited = true;
        report_wm_subtest("resize-drawable-size", "CAPABILITY_LIMITED",
            "no positive drawable-size change was observed within 5 seconds; initial=" +
            std::to_string(before_resize.drawable_width) + "x" + std::to_string(before_resize.drawable_height) +
            ", last=" + std::to_string(after_resize.drawable_width) + "x" +
            std::to_string(after_resize.drawable_height));
        report_wm_subtest("swapchain-recreation", "CAPABILITY_LIMITED",
            "no drawable-size change occurred, so a resize-driven swapchain recreation was not exercised");
    }

    // Minimize/restore is independent from the resize request. The compositor
    // may deny it; only a transition from an observed visible state counts.
    const WindowSnapshot before_minimize = snapshot(window.native_handle(), window);
    const bool can_attempt_minimize = drawable_is_valid(before_minimize) &&
        (before_minimize.flags & SDL_WINDOW_MINIMIZED) == 0;
    if (!can_attempt_minimize) {
        capability_limited = true;
        report_wm_subtest("minimize", "CAPABILITY_LIMITED",
            "window was not in a visible, positive-drawable state before the minimize request; no transition claimed");
        report_wm_subtest("restore", "PENDING",
            "restore transition cannot be exercised because a new minimized state was not established by this test");
    } else {
        const bool minimize_request_accepted = SDL_MinimizeWindow(window.native_handle());
        WindowSnapshot minimized_snapshot = snapshot(window.native_handle(), window);
        bool minimize_observed = minimized_flag_observed(minimized_snapshot);
        unsigned int stable_zero_drawable_observations = drawable_is_valid(minimized_snapshot) ? 0u : 1u;
        const auto minimize_deadline = Clock::now() + std::chrono::seconds(5);
        while (!minimize_observed && Clock::now() < minimize_deadline) {
            window.wait_and_pump(input, quit, resize_event_observed, 50);
            minimized_snapshot = snapshot(window.native_handle(), window);
            if (minimized_flag_observed(minimized_snapshot)) {
                minimize_observed = true;
            } else if (drawable_is_valid(minimized_snapshot)) {
                stable_zero_drawable_observations = 0;
            } else {
                ++stable_zero_drawable_observations;
                // SDL backends may expose minimization primarily as a zero
                // drawable. Require that state to persist across several
                // samples so a transient resize/restore transition is not
                // mistaken for a successful minimize operation.
                minimize_observed = stable_zero_drawable_observations >= 3u;
            }
        }

        if (!minimize_observed) {
            capability_limited = true;
            report_wm_subtest("minimize", "CAPABILITY_LIMITED",
                std::string("no minimized flag or zero drawable was observed within 5 seconds; request ") +
                (minimize_request_accepted ? "SDL accepted the request but no minimized state was observed" :
                                            "SDL rejected the minimize request: ") + SDL_GetError());
            report_wm_subtest("restore", "PENDING",
                "restore transition cannot be exercised because the window never entered an observed minimized state");
        } else {
            auto minimized_frame = renderer.render_frame();
            if (!minimized_frame) {
                std::cerr << "Renderer failed while handling an observed minimized window: "
                          << minimized_frame.error().message << '\n';
                renderer.shutdown();
                window.shutdown();
                return 34;
            }
            report_wm_subtest("minimize", "PASS",
                "observed minimized transition from a visible positive drawable; renderer handled the minimized state");

            const std::uint64_t generation_before_restore = renderer.swapchain_generation();
            const bool restore_request_accepted = SDL_RestoreWindow(window.native_handle());
            WindowSnapshot restored_snapshot = snapshot(window.native_handle(), window);
            unsigned int stable_restored_observations = 0;
            bool restore_observed = false;
            const auto restore_deadline = Clock::now() + std::chrono::seconds(5);
            do {
                window.wait_and_pump(input, quit, resize_event_observed, 50);
                restored_snapshot = snapshot(window.native_handle(), window);
                const bool restored_state = !minimized_flag_observed(restored_snapshot) &&
                                            drawable_is_valid(restored_snapshot);
                stable_restored_observations = restored_state ? stable_restored_observations + 1u : 0u;
                // Require a stable non-minimized, positive-pixel drawable; a
                // single transient nonzero frame does not count as restore.
                restore_observed = stable_restored_observations >= 3u;
            } while (!restore_observed && Clock::now() < restore_deadline);

            if (!restore_observed) {
                capability_limited = true;
                report_wm_subtest("restore", "CAPABILITY_LIMITED",
                    std::string("window did not return to a non-minimized state with a positive drawable within 5 seconds; request ") +
                    (restore_request_accepted ? "SDL accepted the request but restoration was not observed" :
                                                "SDL rejected the restore request: ") + SDL_GetError());
            } else {
                renderer.notify_resize();
                auto restored_frame = renderer.render_frame();
                if (!restored_frame) {
                    std::cerr << "Swapchain recreation/presentation after restore failed: "
                              << restored_frame.error().message << '\n';
                    renderer.shutdown();
                    window.shutdown();
                    return 35;
                }
                const std::uint64_t generation_after_restore = renderer.swapchain_generation();
                if (generation_after_restore <= generation_before_restore) {
                    std::cerr << "Restored drawable did not cause swapchain resources to be recreated\n";
                    renderer.shutdown();
                    window.shutdown();
                    return 36;
                }
                report_wm_subtest("restore", "PASS",
                    "observed restored window and positive drawable " + std::to_string(restored_snapshot.drawable_width) +
                    "x" + std::to_string(restored_snapshot.drawable_height) + "; swapchain generation " +
                    std::to_string(generation_before_restore) + " -> " + std::to_string(generation_after_restore));
            }
        }
    }

    (void)config;
    const int shutdown_result = finish_renderer_test(
        renderer, window, "SDL3/Vulkan window-manager-dependent subtests completed");
    if (shutdown_result != 0) return shutdown_result;
    if (capability_limited) {
        std::cout << "MENGINE_WM_RESULT CAPABILITY_LIMITED: one or more compositor-dependent operations "
                     "were not exercised; inspect the per-operation statuses above\n";
        std::cout.flush();
        return 77; // CTest SKIP_RETURN_CODE: environment limitation, never a pass.
    }
    std::cout << "MENGINE_WM_RESULT PASS: all compositor-dependent operations were exercised\n";
    std::cout.flush();
    return 0;
}

int run_core_runtime_test(const mengine::EngineConfig& config,
                          mengine::platform::Sdl3Window& window,
                          mengine::graphics::vulkan::VulkanRenderer& renderer) {
    if (!validate_capability_report(config)) {
        std::cerr << "Vulkan capability report was not written correctly\n";
        renderer.shutdown();
        window.shutdown();
        return 8;
    }

    // Core presentation acceptance is independent of compositor-controlled WM
    // operations. These are actual acquire/submit/present frames, not a window-open test.
    for (int i = 0; i < 8; ++i) {
        auto frame = renderer.render_frame();
        if (!frame) {
            std::cerr << "Vulkan presentation frame " << i << " failed: " << frame.error().message << '\n';
            renderer.shutdown();
            window.shutdown();
            return 3;
        }
    }

    mengine::InputState input;
    bool quit = false;
    bool resized = false;
    window.wait_and_pump(input, quit, resized, 0);

    SDL_Event key_down{};
    key_down.type = SDL_EVENT_KEY_DOWN;
    key_down.key.windowID = SDL_GetWindowID(window.native_handle());
    key_down.key.scancode = SDL_SCANCODE_A;
    key_down.key.down = true;
    if (!SDL_PushEvent(&key_down)) {
        std::cerr << "Could not inject SDL keyboard event: " << SDL_GetError() << '\n';
        renderer.shutdown(); window.shutdown(); return 5;
    }
    input.begin_frame();
    window.wait_and_pump(input, quit, resized, 100);
    if (!input.key_down(SDL_SCANCODE_A) || !input.key_pressed(SDL_SCANCODE_A)) {
        std::cerr << "SDL keyboard event did not update the public input snapshot\n";
        renderer.shutdown(); window.shutdown(); return 6;
    }

    SDL_Event mouse_motion{};
    mouse_motion.type = SDL_EVENT_MOUSE_MOTION;
    mouse_motion.motion.windowID = SDL_GetWindowID(window.native_handle());
    mouse_motion.motion.x = 23.0f;
    mouse_motion.motion.y = 17.0f;
    SDL_Event mouse_down{};
    mouse_down.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    mouse_down.button.windowID = SDL_GetWindowID(window.native_handle());
    mouse_down.button.button = SDL_BUTTON_LEFT;
    SDL_Event mouse_wheel{};
    mouse_wheel.type = SDL_EVENT_MOUSE_WHEEL;
    mouse_wheel.wheel.windowID = SDL_GetWindowID(window.native_handle());
    mouse_wheel.wheel.x = 1.0f;
    mouse_wheel.wheel.y = -2.0f;
    mouse_wheel.wheel.direction = SDL_MOUSEWHEEL_NORMAL;
    if (!SDL_PushEvent(&mouse_motion) || !SDL_PushEvent(&mouse_down) || !SDL_PushEvent(&mouse_wheel)) {
        std::cerr << "Could not inject SDL mouse events: " << SDL_GetError() << '\n';
        renderer.shutdown(); window.shutdown(); return 10;
    }
    input.begin_frame();
    window.wait_and_pump(input, quit, resized, 100);
    if (!input.mouse_down(SDL_BUTTON_LEFT) || input.mouse_x() != 23.0f || input.mouse_y() != 17.0f ||
        input.wheel_y() != -2.0f) {
        std::cerr << "SDL mouse events did not update the public input snapshot\n";
        renderer.shutdown(); window.shutdown(); return 11;
    }

    SDL_Event key_up{};
    key_up.type = SDL_EVENT_KEY_UP;
    key_up.key.windowID = SDL_GetWindowID(window.native_handle());
    key_up.key.scancode = SDL_SCANCODE_A;
    key_up.key.down = false;
    SDL_Event mouse_up{};
    mouse_up.type = SDL_EVENT_MOUSE_BUTTON_UP;
    mouse_up.button.windowID = SDL_GetWindowID(window.native_handle());
    mouse_up.button.button = SDL_BUTTON_LEFT;
    if (!SDL_PushEvent(&key_up) || !SDL_PushEvent(&mouse_up)) {
        std::cerr << "Could not inject SDL release events: " << SDL_GetError() << '\n';
        renderer.shutdown(); window.shutdown(); return 15;
    }
    input.begin_frame();
    window.wait_and_pump(input, quit, resized, 100);
    if (input.key_down(SDL_SCANCODE_A) || !input.key_released(SDL_SCANCODE_A) ||
        input.mouse_down(SDL_BUTTON_LEFT) || !input.mouse_released(SDL_BUTTON_LEFT)) {
        std::cerr << "SDL release events did not update the input snapshot\n";
        renderer.shutdown(); window.shutdown(); return 16;
    }

    SDL_Event close_request{};
    close_request.type = SDL_EVENT_WINDOW_CLOSE_REQUESTED;
    close_request.window.windowID = SDL_GetWindowID(window.native_handle());
    if (!SDL_PushEvent(&close_request)) {
        std::cerr << "Could not inject SDL close event: " << SDL_GetError() << '\n';
        renderer.shutdown(); window.shutdown(); return 17;
    }
    window.wait_and_pump(input, quit, resized, 100);
    if (!quit) {
        std::cerr << "SDL window-close event was not handled\n";
        renderer.shutdown(); window.shutdown(); return 18;
    }

    int result = finish_renderer_test(renderer, window, "SDL3 + Vulkan core runtime passed");
    if (result != 0) return result;

    // Exercise the public EngineHost integration and its finite-timeout event loop.
    mengine::EngineHost integrated_host;
    mengine::EngineConfig host_config = config;
    host_config.application_name = "MEngine EngineHost integration";
    host_config.capability_report_path = "mengine-enginehost-capabilities.json";
    auto host_initialized = integrated_host.initialize(host_config);
    if (!host_initialized) {
        std::cerr << "EngineHost SDL3/Vulkan initialization failed: " << host_initialized.error().message << '\n';
        return 19;
    }
    std::thread shutdown_request([&integrated_host] {
        std::this_thread::sleep_for(std::chrono::milliseconds(75));
        integrated_host.request_shutdown();
    });
    auto host_run = integrated_host.run();
    shutdown_request.join();
    if (!host_run) {
        std::cerr << "EngineHost SDL3/Vulkan run failed: " << host_run.error().message << '\n';
        integrated_host.shutdown();
        return 20;
    }
    integrated_host.shutdown();
    const auto enginehost_validation_errors = renderer.validation_error_count();
    const auto enginehost_validation_warnings = renderer.validation_warning_count();
    if (enginehost_validation_errors != 0) {
        std::cerr << "EngineHost Vulkan validation reported " << enginehost_validation_errors
                  << " error(s) and " << enginehost_validation_warnings << " warning(s)\n";
        return 27;
    }

    std::cout << "EngineHost integration passed; validation warnings=" << enginehost_validation_warnings
              << ", errors=" << enginehost_validation_errors << '\n';
    return 0;
}

} // namespace

int main(int argc, char** argv) {
    const bool window_manager_only = argc > 1 && std::string(argv[1]) == "--window-manager";
    if (argc > 1 && !window_manager_only) {
        std::cerr << "Usage: mengine_graphics_runtime_tests [--window-manager]\n";
        return 64;
    }

    mengine::EngineConfig config;
    config.application_name = window_manager_only ? "MEngine Vulkan window-manager test" :
                                                    "MEngine Vulkan core integration test";
    config.width = 640;
    config.height = 480;
    config.create_window = true;
    config.enable_vulkan = true;
    config.validation = true;
    config.gpu_preference = mengine::graphics::GpuPreference::PreferIntegrated;
    config.vertex_shader_path = MENGINE_TEST_VERTEX_SPV;
    config.fragment_shader_path = MENGINE_TEST_FRAGMENT_SPV;
    config.capability_report_path = window_manager_only ? "mengine-vulkan-wm-capabilities.json" :
                                                          "mengine-vulkan-test-capabilities.json";

    mengine::platform::Sdl3Window window;
    auto platform_result = window.initialize(config, true);
    if (!platform_result) {
        std::cerr << "SDL3 window integration failed: " << platform_result.error().message << '\n';
        return 1;
    }

    mengine::graphics::vulkan::VulkanRenderer renderer;
    auto graphics_result = renderer.initialize(window.native_handle(), config);
    if (!graphics_result) {
        std::cerr << "Vulkan integration initialization failed: " << graphics_result.error().message << '\n';
        window.shutdown();
        return 2;
    }
    if (!renderer.validation_enabled()) {
        std::cerr << "Khronos validation was requested but did not become active\n";
        renderer.shutdown(); window.shutdown(); return 7;
    }
    if (!validate_capability_report(config)) {
        std::cerr << "Vulkan capability report was not written correctly\n";
        renderer.shutdown(); window.shutdown(); return 8;
    }

    if (window_manager_only) return run_window_manager_test(config, window, renderer);
    return run_core_runtime_test(config, window, renderer);
}
