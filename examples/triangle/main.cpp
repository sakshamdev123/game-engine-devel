#include "mengine/engine.hpp"

#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    mengine::EngineHost engine;
    mengine::EngineConfig config;
    config.application_name = "MEngine Vulkan 1.1 Triangle";
    config.width = 1280;
    config.height = 720;
    config.create_window = true;
    config.enable_vulkan = true;
    config.validation = true;
    config.vertex_shader_path = MENGINE_TRIANGLE_VERTEX_SPV;
    config.fragment_shader_path = MENGINE_TRIANGLE_FRAGMENT_SPV;
    config.capability_report_path = "mengine-vulkan-capabilities.json";

    for (int i = 1; i < argc; ++i) {
        const std::string_view argument(argv[i]);
        if (argument == "--gpu" && i + 1 < argc) {
            const std::string_view preference(argv[++i]);
            if (preference == "integrated") config.gpu_preference = mengine::graphics::GpuPreference::PreferIntegrated;
            else if (preference == "discrete") config.gpu_preference = mengine::graphics::GpuPreference::PreferDiscrete;
            else if (preference == "auto") config.gpu_preference = mengine::graphics::GpuPreference::Automatic;
            else {
                std::cerr << "Unknown GPU preference: " << preference << " (expected auto, integrated or discrete)\n";
                return 64;
            }
        } else if (argument == "--gpu-uuid" && i + 1 < argc) {
            config.preferred_device_uuid = argv[++i];
        } else if (argument == "--no-validation") {
            config.validation = false;
        } else {
            std::cerr << "Usage: mengine_triangle [--gpu auto|integrated|discrete] [--gpu-uuid HEX] [--no-validation]\n";
            return 64;
        }
    }

    auto initialized = engine.initialize(config);
    if (!initialized) {
        std::cerr << "MEngine initialization failed: " << initialized.error().message
                  << " [" << initialized.error().source << "]\n";
        return 1;
    }

    std::cout << "MEngine Vulkan 1.1 triangle is running. Close the window to exit.\n";
    auto run_result = engine.run();
    if (!run_result) {
        std::cerr << "MEngine render loop failed: " << run_result.error().message
                  << " [" << run_result.error().source << "]\n";
        engine.shutdown();
        return 2;
    }
    engine.shutdown();
    return 0;
}
