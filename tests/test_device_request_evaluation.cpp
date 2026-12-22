#include "mengine/rendering/device.hpp"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>

using namespace mengine::rendering;

namespace {
PhysicalDeviceDescription make_device() {
    PhysicalDeviceDescription device;
    device.identity.backend = BackendId::Vulkan;
    device.identity.name = "Synthetic Vulkan device";
    device.identity.api_version = {1, 1, 0};
    device.capabilities.profile.backend = BackendId::Vulkan;
    device.capabilities.profile.api_version = {1, 1, 0};
    device.capabilities.features.push_back({
        FeatureId::Rasterization,
        FeatureSupportLevel::Unsupported,
        false,
        "synthetic test feature unavailable",
        {}
    });
    return device;
}

void test_required_feature_is_a_blocking_rejection() {
    const auto device = make_device();
    DeviceRequest request;
    request.backend = BackendId::Vulkan;
    request.minimum_api_version = {1, 1, 0};
    request.features.push_back({FeatureId::Rasterization, RequirementPriority::Required, "test required"});

    const auto result = evaluate_device_request(device, request);
    assert(!result.accepted);
    assert(result.rejections.size() == 1);
    assert(result.rejections.front().device_name == "Synthetic Vulkan device");
    assert(result.rejections.front().reason.find("synthetic test feature unavailable") != std::string::npos);
}

void test_preferred_and_optional_feature_gaps_do_not_reject_device() {
    const auto device = make_device();
    for (const auto priority : {RequirementPriority::Preferred, RequirementPriority::Optional}) {
        DeviceRequest request;
        request.backend = BackendId::Vulkan;
        request.minimum_api_version = {1, 1, 0};
        request.features.push_back({FeatureId::Rasterization, priority, "non-blocking test"});
        const auto result = evaluate_device_request(device, request);
        assert(result.accepted);
        assert(result.rejections.empty());
        assert(result.feature_validation.unavailable_preferences.size() == 1);
    }
}

void test_backend_api_and_uuid_mismatches_are_blocking() {
    const auto device = make_device();

    DeviceRequest backend_request;
    backend_request.backend = BackendId::WebGPU;
    assert(!evaluate_device_request(device, backend_request).accepted);

    DeviceRequest version_request;
    version_request.backend = BackendId::Vulkan;
    version_request.minimum_api_version = {1, 2, 0};
    assert(!evaluate_device_request(device, version_request).accepted);

    DeviceRequest uuid_request;
    uuid_request.backend = BackendId::Vulkan;
    DeviceUuid required;
    required.available = true;
    required.bytes[0] = 0xAA;
    uuid_request.required_uuid = required;
    assert(!evaluate_device_request(device, uuid_request).accepted);
}
} // namespace

int main() {
    test_required_feature_is_a_blocking_rejection();
    test_preferred_and_optional_feature_gaps_do_not_reject_device();
    test_backend_api_and_uuid_mismatches_are_blocking();
    std::cout << "device request evaluation tests passed\n";
}
