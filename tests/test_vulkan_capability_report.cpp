#include "graphics/vulkan/vulkan_capability_report.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

using namespace mengine::graphics::vulkan;

#define CHECK(value) do { if (!(value)) { std::cerr << "CHECK failed: " #value << '\n'; std::abort(); } } while (false)

int main(int argc, char** argv) {
    VulkanCapabilityReport report;
    report.engine_version = "0.1.0";
    report.build_identity = "cpu-test-build";
    report.run_id = "fixture-run";
    report.generated_at_utc = "2026-12-22T00:00:00Z";
    report.loader_api_version = "not-queried-in-synthetic-fixture";
    report.instance_extensions_available = {"VK_KHR_surface", "VK_EXT_debug_utils"};
    report.validation_status = "not_requested";
    report.selection_rationale = "GPU said \"hello\"\\path\nsecond line\tcontrol";
    report.logical_device_creation_status = "not_attempted";
    report.surface_available = false;
    report.surface_platform.clear();
    report.presentation_swapchain_smoke.status = "not_requested";
    report.inspection_failures = {"unavailable: \x01"};

    CapabilityDevice device;
    device.name = "SYNTHETIC TEST DEVICE (not enumerated)";
    device.vendor_id = 0xFFFF; // Reserved/unassigned sentinel for a CPU fixture.
    device.device_id = 0xFFFF;
    device.device_type = "synthetic";
    device.device_uuid.clear(); // unavailable is JSON null, not an empty invented UUID
    device.api_version = "not-queried-in-synthetic-fixture";
    device.compatible = false;
    device.rejection_reasons = {"synthetic CPU test only"};
    device.graphics_queue_family = std::nullopt;
    device.presentation_queue_family = std::nullopt;
    device.graphics_presentation_queue_alias = false;
    device.surface.available = false;
    device.queue_families.push_back({0, 1, true, true, true, false, false, 0, 0.0, std::nullopt});
    device.features.push_back({"sampler_anisotropy", true, true, false, "supported but not enabled", "supported"});
    device.features.push_back({"compute_commands", true, true, false, "compute-capable queue available; command submission/dispatch deferred to Increment 5", "supported"});
    device.features.push_back({"async_transfer", false, true, false, "conditional queue topology; submission not implemented in Increment 2", "conditional"});
    report.devices.push_back(device);

    const auto json = capability_report_json(report);
    CHECK(json == capability_report_json(report));
    CHECK(json.find("\\\"hello\\\"") != std::string::npos);
    CHECK(json.find("\\\\path") != std::string::npos);
    CHECK(json.find("\\nsecond line\\tcontrol") != std::string::npos);
    CHECK(json.find("\\u0001") != std::string::npos);
    CHECK(json.find("\"device_uuid\":null") != std::string::npos);
    CHECK(json.find("\"presentation\":{\"available\":false") != std::string::npos);
    CHECK(json.find("\"presentation_swapchain_smoke\":{\"status\":\"not_requested\"") != std::string::npos);
    CHECK(json.find("\"image_count\":null") != std::string::npos);
    CHECK(json.find("SYNTHETIC TEST DEVICE (not enumerated)") != std::string::npos);
    CHECK(json.find("\"enabled\":false") != std::string::npos);
    CHECK(json.find("\"support_level\":\"supported\"") != std::string::npos);
    CHECK(json.find("\"support_level\":\"conditional\"") != std::string::npos);
    CHECK(json.find("\"name\":\"compute_commands\",\"supported\":true,\"requested\":true,\"enabled\":false") != std::string::npos);

    if (argc > 1) {
        std::ofstream output(argv[1], std::ios::binary | std::ios::trunc);
        CHECK(static_cast<bool>(output));
        output << json;
        CHECK(static_cast<bool>(output));
    }
    std::cout << "Capability JSON serializer tests passed (escaping, nullability, deterministic output).\n";
    return 0;
}
