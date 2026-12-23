#pragma once

#include "export.h"
#include <array>
#include <cstddef>

namespace mengine {

inline constexpr std::size_t max_input_scancodes = 512;
inline constexpr std::size_t max_mouse_buttons = 8;

enum class InputEventType {
    KeyDown,
    KeyUp,
    MouseButtonDown,
    MouseButtonUp,
    MouseMove,
    MouseWheel,
    FocusLost
};

struct InputEvent {
    InputEventType type{};
    int code{};       // SDL physical scancode or mouse button number (1..8)
    float x{};
    float y{};
    bool repeat{};
};

// SDL-independent frame input snapshot. Events are applied in queue order;
// a press and release in the same frame therefore expose both transitions.
class MENGINE_API InputState final {
public:
    void begin_frame() noexcept {
        key_pressed_.fill(false);
        key_released_.fill(false);
        mouse_pressed_.fill(false);
        mouse_released_.fill(false);
        mouse_dx_ = mouse_dy_ = wheel_x_ = wheel_y_ = 0.0f;
    }

    void apply(const InputEvent& event) noexcept {
        switch (event.type) {
        case InputEventType::KeyDown:
            if (valid_key(event.code) && !keys_[static_cast<std::size_t>(event.code)]) {
                keys_[static_cast<std::size_t>(event.code)] = true;
                if (!event.repeat) key_pressed_[static_cast<std::size_t>(event.code)] = true;
            }
            break;
        case InputEventType::KeyUp:
            if (valid_key(event.code) && keys_[static_cast<std::size_t>(event.code)]) {
                keys_[static_cast<std::size_t>(event.code)] = false;
                key_released_[static_cast<std::size_t>(event.code)] = true;
            }
            break;
        case InputEventType::MouseButtonDown:
            if (valid_button(event.code) && !mouse_buttons_[static_cast<std::size_t>(event.code - 1)]) {
                mouse_buttons_[static_cast<std::size_t>(event.code - 1)] = true;
                mouse_pressed_[static_cast<std::size_t>(event.code - 1)] = true;
            }
            break;
        case InputEventType::MouseButtonUp:
            if (valid_button(event.code) && mouse_buttons_[static_cast<std::size_t>(event.code - 1)]) {
                mouse_buttons_[static_cast<std::size_t>(event.code - 1)] = false;
                mouse_released_[static_cast<std::size_t>(event.code - 1)] = true;
            }
            break;
        case InputEventType::MouseMove:
            mouse_dx_ += event.x - mouse_x_;
            mouse_dy_ += event.y - mouse_y_;
            mouse_x_ = event.x;
            mouse_y_ = event.y;
            break;
        case InputEventType::MouseWheel:
            wheel_x_ += event.x;
            wheel_y_ += event.y;
            break;
        case InputEventType::FocusLost:
            for (std::size_t i = 0; i < keys_.size(); ++i) {
                if (keys_[i]) key_released_[i] = true;
                keys_[i] = false;
            }
            for (std::size_t i = 0; i < mouse_buttons_.size(); ++i) {
                if (mouse_buttons_[i]) mouse_released_[i] = true;
                mouse_buttons_[i] = false;
            }
            break;
        }
    }

    [[nodiscard]] bool key_down(int scancode) const noexcept { return valid_key(scancode) && keys_[static_cast<std::size_t>(scancode)]; }
    [[nodiscard]] bool key_pressed(int scancode) const noexcept { return valid_key(scancode) && key_pressed_[static_cast<std::size_t>(scancode)]; }
    [[nodiscard]] bool key_released(int scancode) const noexcept { return valid_key(scancode) && key_released_[static_cast<std::size_t>(scancode)]; }
    [[nodiscard]] bool mouse_down(int button) const noexcept { return valid_button(button) && mouse_buttons_[static_cast<std::size_t>(button - 1)]; }
    [[nodiscard]] bool mouse_pressed(int button) const noexcept { return valid_button(button) && mouse_pressed_[static_cast<std::size_t>(button - 1)]; }
    [[nodiscard]] bool mouse_released(int button) const noexcept { return valid_button(button) && mouse_released_[static_cast<std::size_t>(button - 1)]; }
    [[nodiscard]] float mouse_x() const noexcept { return mouse_x_; }
    [[nodiscard]] float mouse_y() const noexcept { return mouse_y_; }
    [[nodiscard]] float mouse_delta_x() const noexcept { return mouse_dx_; }
    [[nodiscard]] float mouse_delta_y() const noexcept { return mouse_dy_; }
    [[nodiscard]] float wheel_x() const noexcept { return wheel_x_; }
    [[nodiscard]] float wheel_y() const noexcept { return wheel_y_; }

private:
    static constexpr bool valid_key(int key) noexcept { return key >= 0 && static_cast<std::size_t>(key) < max_input_scancodes; }
    static constexpr bool valid_button(int button) noexcept { return button >= 1 && static_cast<std::size_t>(button) <= max_mouse_buttons; }
    std::array<bool, max_input_scancodes> keys_{};
    std::array<bool, max_input_scancodes> key_pressed_{};
    std::array<bool, max_input_scancodes> key_released_{};
    std::array<bool, max_mouse_buttons> mouse_buttons_{};
    std::array<bool, max_mouse_buttons> mouse_pressed_{};
    std::array<bool, max_mouse_buttons> mouse_released_{};
    float mouse_x_{};
    float mouse_y_{};
    float mouse_dx_{};
    float mouse_dy_{};
    float wheel_x_{};
    float wheel_y_{};
};

} // namespace mengine
