#include "mengine/engine.hpp"
#include "mengine/rendering/device.hpp"
#include "platform/sdl3_window.hpp"
#include "graphics/vulkan/vulkan_backend.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

namespace {
using namespace mengine;
using namespace mengine::rendering;
using namespace mengine::graphics;
using namespace mengine::graphics::vulkan;

struct Options {
    bool headless{};
    std::string output;
    std::string uuid;
    GpuPreference preference{GpuPreference::Automatic};
    ValidationMode validation{ValidationMode::IfAvailable};
};

void print_usage(std::ostream& out) {
    out << "Usage: mengine_gpu_report [--headless] [--output <file>] "
           "[--gpu automatic|integrated|discrete|software] [--uuid <32-hex-digits>] "
           "[--validation optional|off|required]\n"
           "Default mode creates a hidden SDL3 Vulkan surface and verifies surface presentation compatibility.\n"
           "--headless enumerates and selects graphics devices without asserting presentation support.\n";
}

std::optional<DeviceUuid> parse_uuid(std::string_view text) {
    if (text.size() != 32) return std::nullopt;
    DeviceUuid uuid;
    uuid.available = true;
    const auto nibble = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        return -1;
    };
    for (std::size_t i = 0; i < uuid.bytes.size(); ++i) {
        const int hi = nibble(text[i * 2]);
        const int lo = nibble(text[i * 2 + 1]);
        if (hi < 0 || lo < 0) return std::nullopt;
        uuid.bytes[i] = static_cast<std::uint8_t>((hi << 4) | lo);
    }
    return uuid;
}

std::optional<Options> parse_args(int argc, char** argv) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg(argv[i]);
        if (arg == "--help" || arg == "-h") {
            print_usage(std::cout);
            return std::nullopt;
        }
        if (arg == "--headless") {
            options.headless = true;
        } else if (arg == "--output" || arg == "--gpu" || arg == "--uuid" || arg == "--validation") {
            if (i + 1 >= argc) {
                std::cerr << "Missing value for " << arg << '\n';
                return std::nullopt;
            }
            const std::string value(argv[++i]);
            if (arg == "--output") options.output = value;
            else if (arg == "--uuid") {
                if (!parse_uuid(value)) {
                    std::cerr << "UUID must contain exactly 32 hexadecimal digits.\n";
                    return std::nullopt;
                }
                options.uuid = value;
            } else if (arg == "--gpu") {
                if (value == "automatic") options.preference = GpuPreference::Automatic;
                else if (value == "integrated") options.preference = GpuPreference::PreferIntegrated;
                else if (value == "discrete") options.preference = GpuPreference::PreferDiscrete;
                else if (value == "software") options.preference = GpuPreference::PreferSoftware;
                else {
                    std::cerr << "Unsupported GPU preference: " << value << '\n';
                    return std::nullopt;
                }
            } else {
                if (value == "optional") options.validation = ValidationMode::IfAvailable;
                else if (value == "off") options.validation = ValidationMode::Off;
                else if (value == "required") options.validation = ValidationMode::Required;
                else {
                    std::cerr << "Unsupported validation mode: " << value << '\n';
                    return std::nullopt;
                }
            }
        } else {
            std::cerr << "Unknown option: " << arg << '\n';
            print_usage(std::cerr);
            return std::nullopt;
        }
    }
    return options;
}

bool write_report(const VulkanBackend& backend, const std::string& path) {
    const std::string json = backend.report_json();
    if (path.empty() || path == "-") {
        std::cout << json;
        return static_cast<bool>(std::cout);
    }
    const std::filesystem::path destination(path);
    std::error_code ec;
    if (destination.has_parent_path()) std::filesystem::create_directories(destination.parent_path(), ec);
    if (ec) {
        std::cerr << "Unable to create report directory: " << ec.message() << '\n';
        return false;
    }
    const auto temporary = destination.string() + ".tmp";
    {
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        if (!output) {
            std::cerr << "Unable to open temporary report file: " << temporary << '\n';
            return false;
        }
        output << json;
        output.flush();
        if (!output) {
            std::cerr << "Unable to write capability report.\n";
            return false;
        }
    }
    std::filesystem::rename(temporary, destination, ec);
    if (ec) {
        std::filesystem::remove(temporary);
        std::cerr << "Unable to replace report file: " << ec.message() << '\n';
        return false;
    }
    return true;
}

int print_rhi_error(const RhiError& error) {
    std::cerr << "Vulkan RHI error during " << error.operation << ": " << error.message;
    if (error.native_code != 0) std::cerr << " (native=" << error.native_code << ')';
    std::cerr << '\n';
    return 1;
}
} // namespace

int main(int argc, char** argv) {
    const auto parsed = parse_args(argc, argv);
    if (!parsed) return argc > 1 && (std::string_view(argv[1]) == "--help" || std::string_view(argv[1]) == "-h") ? 0 : 2;
    const Options options = *parsed;

    // Declaration order is deliberate: device/backend are destroyed before the SDL window.
    mengine::platform::Sdl3Window window;
    if (!options.headless) {
        EngineConfig config;
        config.application_name = "MEngine Vulkan GPU Capability Report";
        config.width = 320;
        config.height = 240;
        const auto initialized = window.initialize(config, true, true);
        if (!initialized) {
            std::cerr << "Unable to initialize a hidden SDL3 Vulkan surface: " << initialized.error().message << '\n'
                      << "Use --headless to run device discovery without a presentation surface.\n";
            const auto configured = [](const char* name) {
                const char* value = std::getenv(name);
                return value != nullptr && value[0] != '\0';
            };
            const bool display_configured = configured("WAYLAND_DISPLAY") ||
                                            configured("DISPLAY") ||
                                            configured("SDL_VIDEODRIVER");
            // With no display/video backend configured, surface mode is not
            // exercisable on this host and CTest may classify it as skipped.
            // Once the caller has configured a display/backend, SDL failures
            // are real runtime failures and must not be hidden by skip code 77.
            return display_configured ? 1 : 77;
        }
    }

    VulkanBackendOptions backend_options;
    backend_options.surface = options.headless ? nullptr : &window;
    backend_options.gpu_preference = options.preference;
    backend_options.preferred_device_uuid = options.uuid;
    backend_options.validation = options.validation;
    auto created_backend = VulkanBackend::create(backend_options);
    if (!created_backend) return print_rhi_error(created_backend.error());
    auto backend = std::move(created_backend).value();

    DeviceRequest request;
    request.backend = BackendId::Vulkan;
    request.minimum_api_version = {1, 1, 0};
    switch (options.preference) {
    case GpuPreference::Automatic: request.preference = DevicePreference::Automatic; break;
    case GpuPreference::PreferIntegrated: request.preference = DevicePreference::PreferIntegrated; break;
    case GpuPreference::PreferDiscrete: request.preference = DevicePreference::PreferDiscrete; break;
    case GpuPreference::PreferSoftware: request.preference = DevicePreference::PreferSoftware; break;
    }
    if (!options.uuid.empty()) request.required_uuid = parse_uuid(options.uuid);

    auto discovered = backend->enumerate_physical_devices();
    if (!discovered) return print_rhi_error(discovered.error());
    if (discovered.value().empty()) {
        if (!write_report(*backend, options.output)) return 1;
        std::cerr << "Vulkan runtime is available but no physical devices were enumerated.\n";
        return 77;
    }
    auto selected = backend->select_preferred_device(request);
    if (!selected) {
        // No logical-device creation was attempted; the report preserves the
        // device rejections and leaves that status as not_attempted.
        if (!write_report(*backend, options.output)) return 1;
        std::cerr << selected.error().message << '\n';
        return 3;
    }
    auto logical_device = backend->create_device(*selected.value(), request);
    if (!logical_device) {
        backend->record_device_creation_result(false, logical_device.error().message);
        if (!write_report(*backend, options.output)) return 1;
        return print_rhi_error(logical_device.error());
    }
    backend->record_device_creation_result(true);
    const auto& info = selected.value()->description().identity;
    if (!write_report(*backend, options.output)) return 1;
    std::cerr << "Vulkan 1.1 logical device created: " << info.name
              << " (vendor=0x" << std::hex << info.vendor_id << ", device=0x" << info.device_id << std::dec << ")\n";
    std::cerr << (options.headless
        ? "Presentation compatibility was not tested (headless run).\n"
        : "SDL3 Vulkan surface, presentation support and surface capabilities were queried.\n");
    const auto& swapchain_smoke = backend->report().presentation_swapchain_smoke;
    std::cerr << "Swapchain smoke=" << swapchain_smoke.status;
    if (!swapchain_smoke.error.empty()) std::cerr << " (" << swapchain_smoke.error << ')';
    std::cerr << '\n';
    std::cerr << "Validation warnings=" << backend->validation_warning_count()
              << " errors=" << backend->validation_error_count() << '\n';
    if (!options.headless && swapchain_smoke.status == "failed") return 4;
    if (!options.headless && swapchain_smoke.status == "capability_limited") return 77;
    return 0;
}
