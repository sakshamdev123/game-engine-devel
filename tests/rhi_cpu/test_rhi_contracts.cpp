#include "mengine/rendering/rhi.hpp"

#include <array>
#include <cstdlib>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace mengine::rendering;

#define CHECK(condition) do { \
    if (!(condition)) { \
        std::cerr << "CHECK failed at " << __FILE__ << ':' << __LINE__ \
                  << ": " #condition << '\n'; \
        std::abort(); \
    } \
} while (false)

namespace {

BackendCapabilities make_test_capabilities() {
    BackendCapabilities caps;
    caps.profile = {BackendId::Vulkan, {1, 1, 0}, "spirv-vulkan1.1"};
    caps.features = {
        {FeatureId::Rasterization, FeatureSupportLevel::Supported, true, "core rasterization", {}},
        {FeatureId::DepthStencil, FeatureSupportLevel::Supported, true, "depth/stencil attachment", {}},
        {FeatureId::AsyncTransfer, FeatureSupportLevel::Conditional, false,
            "no independently ordered transfer queue", {"queue topology"}},
        {FeatureId::TimestampQueries, FeatureSupportLevel::Unsupported, false,
            "selected queue reports zero timestamp valid bits", {}}
    };
    caps.queues = {{0, QueueCapability::Graphics | QueueCapability::Presentation, false, 0, 0.0}};
    caps.formats = {{PixelFormat::RGBA8_UNorm,
                     TextureUsage::Sampled | TextureUsage::ColorAttachment |
                         TextureUsage::TransferDestination,
                     {1, 2, 4}}};
    caps.limits.max_texture_dimension_2d = 8192;
    caps.limits.max_color_attachments = 4;
    return caps;
}

void test_backend_identities_are_distinct() {
    CHECK(BackendId::OpenGL46 != BackendId::OpenGLES3);
    CHECK(BackendId::OpenGLES3 != BackendId::WebGL2);
    CHECK(BackendId::WebGL2 != BackendId::WebGPU);
    CHECK(backend_name(BackendId::Vulkan) == "Vulkan");
    CHECK(backend_name(BackendId::OpenGL46) == "Desktop OpenGL 4.6");
}

void test_api_version_comparison() {
    CHECK((ApiVersion{1, 1, 0}.at_least({1, 1, 0})));
    CHECK((ApiVersion{1, 4, 370}.at_least({1, 1, 0})));
    CHECK(!(ApiVersion{1, 0, 99}.at_least({1, 1, 0})));
}

void test_capability_feature_validation() {
    const auto caps = make_test_capabilities();
    CHECK(caps.supports(FeatureId::Rasterization));
    CHECK(!caps.supports(FeatureId::AsyncTransfer));
    CHECK(!caps.supports(FeatureId::TimestampQueries));
    auto supported_but_not_enabled = caps;
    supported_but_not_enabled.features.front().enabled = false;
    CHECK(supported_but_not_enabled.supports(FeatureId::Rasterization));
    CHECK(!supported_but_not_enabled.is_enabled(FeatureId::Rasterization));

    const std::vector<FeatureRequirement> required{
        {FeatureId::Rasterization, RequirementPriority::Required, "M2 raster baseline"},
        {FeatureId::AsyncTransfer, RequirementPriority::Required, "must not silently downgrade"}
    };
    const auto required_result = validate_feature_requirements(caps, required);
    CHECK(!required_result.requirements_satisfied());
    CHECK(required_result.rejected.size() == 1);

    const std::vector<FeatureRequirement> preferred{
        {FeatureId::AsyncTransfer, RequirementPriority::Preferred, "optional queue optimization"}
    };
    const auto preferred_result = validate_feature_requirements(caps, preferred);
    CHECK(preferred_result.requirements_satisfied());
    CHECK(preferred_result.unavailable_preferences.size() == 1);
}

void test_device_request_validation() {
    PhysicalDeviceDescription device;
    device.identity.backend = BackendId::Vulkan;
    device.identity.name = "Synthetic Vulkan Device";
    device.identity.api_version = {1, 1, 0};
    device.capabilities = make_test_capabilities();

    DeviceRequest request;
    request.backend = BackendId::Vulkan;
    request.minimum_api_version = {1, 1, 0};
    request.features.push_back({FeatureId::Rasterization, RequirementPriority::Required, "raster"});
    CHECK(evaluate_device_request(device, request).accepted);

    request.minimum_api_version = {1, 2, 0};
    const auto rejected = evaluate_device_request(device, request);
    CHECK(!rejected.accepted);
    CHECK(rejected.rejections.size() == 1);
}

void test_resource_identity_and_epochs() {
    const BufferHandle buffer{7, 3, 11};
    CHECK(buffer.valid());
    CHECK(buffer.id().kind == ResourceKind::Buffer);
    CHECK(buffer.id().slot == 7);
    CHECK(buffer.id().generation == 3);
    CHECK(buffer.id().device_epoch == 11);

    const BufferHandle invalid{};
    CHECK(!invalid.valid());
    CHECK(buffer.id() != (ResourceId{7, 3, 12, ResourceKind::Buffer}));
    CHECK(buffer.id() != (ResourceId{7, 4, 11, ResourceKind::Buffer}));
}

void test_resource_descriptor_validation() {
    BufferDesc buffer;
    buffer.size_bytes = 4096;
    buffer.usage = BufferUsage::Vertex | BufferUsage::TransferDestination;
    CHECK(validate_buffer_desc(buffer).valid);
    buffer.required_alignment = 0;
    CHECK(!validate_buffer_desc(buffer).valid);

    TextureDesc texture;
    texture.width = 256;
    texture.height = 256;
    texture.format = PixelFormat::RGBA8_UNorm;
    texture.usage = TextureUsage::Sampled | TextureUsage::ColorAttachment;
    CHECK(validate_texture_desc(texture).valid);

    auto caps = make_test_capabilities();
    CHECK(validate_texture_capabilities(texture, caps).valid);
    texture.sample_count = 8;
    CHECK(!validate_texture_capabilities(texture, caps).valid);
    texture.sample_count = 1;
    texture.mip_levels = 10;
    CHECK(!validate_texture_desc(texture).valid);
    texture.mip_levels = 1;
    texture.usage = TextureUsage::Storage;
    CHECK(!validate_texture_capabilities(texture, caps).valid);

    texture.usage = TextureUsage::Sampled;
    texture.mip_levels = 4;
    TextureViewDesc view;
    view.format = texture.format;
    view.base_mip_level = 2;
    view.mip_level_count = 2;
    CHECK(validate_texture_view_desc(texture, view).valid);
    view.base_mip_level = 3;
    CHECK(!validate_texture_view_desc(texture, view).valid);
}

void test_structured_result() {
    auto ok = RhiResult<std::uint32_t>::success(42);
    CHECK(ok.has_value() && ok.value() == 42);

    auto failure = RhiResult<std::uint32_t>::failure(
        {RhiErrorCode::UnsupportedFeature, BackendId::Vulkan, "create_device",
         "required feature unavailable", "RHI-TEST-001", -7});
    CHECK(!failure.has_value());
    CHECK(failure.error().backend == BackendId::Vulkan);
    CHECK(failure.error().diagnostic_id == "RHI-TEST-001");

    auto void_ok = RhiResult<void>::success();
    CHECK(void_ok.has_value());
    auto void_failure = RhiResult<void>::failure(
        {RhiErrorCode::DeviceLost, BackendId::Vulkan, "submit", "device lost", {}, -4});
    CHECK(!void_failure.has_value());
}

} // namespace

int main() {
    test_backend_identities_are_distinct();
    test_api_version_comparison();
    test_capability_feature_validation();
    test_device_request_validation();
    test_resource_identity_and_epochs();
    test_resource_descriptor_validation();
    test_structured_result();
    std::cout << "RHI portable contract tests passed (7 groups)\n";
    return 0;
}
