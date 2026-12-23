#pragma once
#include "export.h"
#include "result.hpp"
#include "log.hpp"
#include "input.hpp"
#include "graphics/gpu_selection.hpp"
#include <memory>
#include <string>

namespace mengine {

struct EngineConfig {
    std::string application_name{"MEngine Application"};
    bool create_window{true};
    int width{1280};
    int height{720};
    bool validation{true};
    bool enable_vulkan{false};
    std::string vertex_shader_path;
    std::string fragment_shader_path;
    std::string capability_report_path{"mengine-vulkan-capabilities.json"};
    graphics::GpuPreference gpu_preference{graphics::GpuPreference::Automatic};
    std::string preferred_device_uuid; // optional exact UUID; empty selects by preference
};

class MENGINE_API EngineHost final {
    struct Impl;
    std::unique_ptr<Impl> impl_;
public:
    EngineHost();
    ~EngineHost();
    EngineHost(EngineHost&&) noexcept;
    EngineHost& operator=(EngineHost&&) noexcept;
    EngineHost(const EngineHost&) = delete;
    EngineHost& operator=(const EngineHost&) = delete;

    Result<void> initialize(const EngineConfig& config = {});
    Result<void> run();
    void request_shutdown() noexcept;
    void shutdown() noexcept;
    [[nodiscard]] bool running() const noexcept;
    [[nodiscard]] const InputState& input_state() const noexcept;
};

MENGINE_API const char* version_string() noexcept;

} // namespace mengine
