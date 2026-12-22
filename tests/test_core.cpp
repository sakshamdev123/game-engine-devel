#include "mengine/engine.hpp"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <cmath>
#include <iostream>

namespace {
void test_result() {
    auto ok = mengine::Result<int>::success(42);
    assert(ok && ok.value() == 42);
    auto err = mengine::Result<int>::failure({mengine::ErrorCode::InvalidArgument, "bad", "test"});
    assert(!err && err.error().code == mengine::ErrorCode::InvalidArgument);
}

void test_input_transitions_and_event_order() {
    mengine::InputState input;
    constexpr int key_a = 4;
    input.apply({mengine::InputEventType::KeyDown, key_a});
    input.apply({mengine::InputEventType::KeyDown, key_a, 0, 0, true}); // repeat is not a second edge
    assert(input.key_down(key_a));
    assert(input.key_pressed(key_a));
    assert(!input.key_released(key_a));

    mengine::InputState orphan_repeat;
    orphan_repeat.apply({mengine::InputEventType::KeyDown, key_a, 0, 0, true});
    assert(orphan_repeat.key_down(key_a));
    assert(!orphan_repeat.key_pressed(key_a));

    input.begin_frame();
    assert(input.key_down(key_a));
    assert(!input.key_pressed(key_a));
    input.apply({mengine::InputEventType::KeyUp, key_a});
    assert(!input.key_down(key_a));
    assert(input.key_released(key_a));

    input.begin_frame();
    input.apply({mengine::InputEventType::KeyDown, key_a});
    input.apply({mengine::InputEventType::KeyUp, key_a});
    assert(!input.key_down(key_a));
    assert(input.key_pressed(key_a));
    assert(input.key_released(key_a)); // both edges are retained in event order
}

void test_mouse_state_and_accumulation() {
    mengine::InputState input;
    input.apply({mengine::InputEventType::MouseMove, 0, 10.0f, 15.0f});
    input.apply({mengine::InputEventType::MouseMove, 0, 14.0f, 12.0f});
    input.apply({mengine::InputEventType::MouseButtonDown, 1});
    input.apply({mengine::InputEventType::MouseWheel, 0, 1.0f, -2.0f});
    assert(input.mouse_down(1) && input.mouse_pressed(1));
    assert(std::fabs(input.mouse_x() - 14.0f) < 0.001f);
    assert(std::fabs(input.mouse_delta_x() - 14.0f) < 0.001f);
    assert(std::fabs(input.mouse_delta_y() - 12.0f) < 0.001f);
    assert(std::fabs(input.wheel_y() + 2.0f) < 0.001f);
    input.begin_frame();
    assert(input.mouse_down(1));
    assert(!input.mouse_pressed(1));
    input.apply({mengine::InputEventType::MouseButtonUp, 1});
    assert(!input.mouse_down(1) && input.mouse_released(1));
    input.apply({mengine::InputEventType::KeyDown, 9});
    input.apply({mengine::InputEventType::MouseButtonDown, 2});
    input.apply({mengine::InputEventType::FocusLost});
    assert(!input.key_down(9) && input.key_released(9));
    assert(!input.mouse_down(2) && input.mouse_released(2));
}

void test_engine_lifecycle_and_failure_paths() {
    mengine::EngineHost host;
    auto before_initialize = host.run();
    assert(!before_initialize && before_initialize.error().code == mengine::ErrorCode::NotInitialized);
    mengine::EngineConfig config;
    config.application_name = "core-test";
    config.create_window = false;
    auto initialized = host.initialize(config);
    assert(initialized && host.running());
    auto duplicate = host.initialize(config);
    assert(!duplicate && duplicate.error().code == mengine::ErrorCode::InvalidArgument);
    auto run = host.run();
    assert(run && !host.running());
    host.shutdown();
    assert(!host.running());

    mengine::EngineConfig bad;
    bad.create_window = false;
    bad.width = 0;
    auto invalid = host.initialize(bad);
    assert(!invalid && invalid.error().code == mengine::ErrorCode::InvalidArgument);

    mengine::EngineConfig impossible;
    impossible.create_window = false;
    impossible.enable_vulkan = true;
    auto no_window = host.initialize(impossible);
    assert(!no_window && no_window.error().code == mengine::ErrorCode::InvalidArgument);

    mengine::EngineHost shutdown_host;
    auto shutdown_init = shutdown_host.initialize(config);
    assert(shutdown_init && shutdown_host.running());
    shutdown_host.request_shutdown();
    assert(!shutdown_host.running());
    shutdown_host.shutdown();
    assert(!shutdown_host.running());
}
}

int main() {
    test_result();
    test_input_transitions_and_event_order();
    test_mouse_state_and_accumulation();
    test_engine_lifecycle_and_failure_paths();
    std::cout << "core, input-state and lifecycle tests passed\n";
    return 0;
}
