#include "mengine/graphics/gpu_selection.hpp"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>
#include <vector>

using mengine::graphics::GpuKind;
using mengine::graphics::GpuPreference;
using mengine::graphics::GpuSelectionOptions;
using mengine::graphics::PhysicalDeviceCandidate;

namespace {
PhysicalDeviceCandidate make_device(const char* name, const char* uuid, GpuKind kind) {
    PhysicalDeviceCandidate result;
    result.name = name;
    result.device_uuid = uuid;
    result.kind = kind;
    result.api_version = mengine::graphics::vulkan_1_1_api_version;
    result.has_swapchain_extension = true;
    result.has_surface_formats = true;
    result.has_present_modes = true;
    result.supports_color_attachment = true;
    result.has_graphics_queue = true;
    result.has_presentation_queue = true;
    result.has_graphics_and_presentation_queue = true;
    result.max_image_dimension_2d = 8192;
    return result;
}

void test_automatic_ranking_is_vendor_neutral() {
    std::vector<PhysicalDeviceCandidate> devices{
        make_device("Intel integrated", "00000000000000000000000000000001", GpuKind::Integrated),
        make_device("AMD or NVIDIA discrete", "00000000000000000000000000000002", GpuKind::Discrete),
        make_device("lavapipe CPU", "00000000000000000000000000000003", GpuKind::Cpu)
    };
    const auto selected = mengine::graphics::select_gpu_device(devices);
    assert(selected && selected->candidate_index == 1);
}

void test_integrated_and_discrete_preferences() {
    std::vector<PhysicalDeviceCandidate> devices{
        make_device("Discrete", "00000000000000000000000000000002", GpuKind::Discrete),
        make_device("Integrated", "00000000000000000000000000000001", GpuKind::Integrated)
    };
    auto integrated = mengine::graphics::select_gpu_device(devices, {GpuPreference::PreferIntegrated, {}});
    auto discrete = mengine::graphics::select_gpu_device(devices, {GpuPreference::PreferDiscrete, {}});
    assert(integrated && integrated->candidate_index == 1);
    assert(discrete && discrete->candidate_index == 0);
}

void test_uuid_overrides_ranking_and_is_not_an_index() {
    std::vector<PhysicalDeviceCandidate> devices{
        make_device("Discrete", "00000000000000000000000000000002", GpuKind::Discrete),
        make_device("Integrated", "00000000000000000000000000000001", GpuKind::Integrated)
    };
    auto explicit_choice = mengine::graphics::select_gpu_device(
        devices, {GpuPreference::Automatic, "00000000000000000000000000000001"});
    assert(explicit_choice && explicit_choice->candidate_index == 1);
    auto missing = mengine::graphics::select_gpu_device(
        devices, {GpuPreference::Automatic, "ffffffffffffffffffffffffffffffff"});
    assert(!missing);
}

void test_incompatible_devices_are_rejected_with_fallback() {
    auto old_device = make_device("Vulkan 1.0", "00000000000000000000000000000001", GpuKind::Discrete);
    old_device.api_version = (1u << 22u);
    auto no_present = make_device("No present", "00000000000000000000000000000002", GpuKind::Discrete);
    no_present.has_presentation_queue = false;
    auto fallback = make_device("Intel fallback", "00000000000000000000000000000003", GpuKind::Integrated);
    const auto selected = mengine::graphics::select_gpu_device({old_device, no_present, fallback});
    assert(selected && selected->candidate_index == 2);
    assert(!mengine::graphics::select_gpu_device({old_device, no_present}));
}

void test_split_graphics_present_queues_are_supported() {
    auto split = make_device("Split queue device", "00000000000000000000000000000004", GpuKind::Integrated);
    split.has_graphics_and_presentation_queue = false;
    const auto selected = mengine::graphics::select_gpu_device({split});
    assert(selected && selected->candidate_index == 0);
}
}

int main() {
    test_automatic_ranking_is_vendor_neutral();
    test_integrated_and_discrete_preferences();
    test_uuid_overrides_ranking_and_is_not_an_index();
    test_incompatible_devices_are_rejected_with_fallback();
    test_split_graphics_present_queues_are_supported();
    std::cout << "synthetic GPU selection policy tests passed\n";
}
