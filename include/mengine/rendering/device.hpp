#pragma once

#include "mengine/rendering/capabilities.hpp"
#include "mengine/rendering/error.hpp"
#include "mengine/rendering/execution.hpp"
#include "mengine/rendering/pipeline.hpp"

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace mengine::rendering {

struct DeviceUuid {
    std::array<std::uint8_t, 16> bytes{};
    bool available{};

    [[nodiscard]] bool valid() const noexcept { return available; }
    friend bool operator==(const DeviceUuid&, const DeviceUuid&) noexcept = default;
};

enum class PhysicalDeviceType : std::uint8_t { Other, Integrated, Discrete, Virtual, Cpu };

struct PhysicalDeviceInfo {
    BackendId backend{BackendId::Unknown};
    std::string name;
    std::uint32_t vendor_id{};
    std::uint32_t device_id{};
    PhysicalDeviceType type{PhysicalDeviceType::Other};
    DeviceUuid uuid{};
    ApiVersion api_version{};
    std::string driver_name;
    std::string driver_version;
    std::string driver_information;
};

struct PhysicalDeviceDescription {
    PhysicalDeviceInfo identity;
    BackendCapabilities capabilities;
};

enum class DevicePreference : std::uint8_t { Automatic, PreferIntegrated, PreferDiscrete, PreferSoftware };

struct DeviceRequest {
    BackendId backend{BackendId::Unknown};
    ApiVersion minimum_api_version{};
    DevicePreference preference{DevicePreference::Automatic};
    std::optional<DeviceUuid> required_uuid;
    std::vector<FeatureRequirement> features;
};

struct DeviceRejection {
    std::string device_name;
    std::string reason;
};

struct DeviceSelectionEvaluation {
    bool accepted{};
    std::vector<DeviceRejection> rejections;
    FeatureValidationResult feature_validation;
};

[[nodiscard]] inline DeviceSelectionEvaluation evaluate_device_request(
    const PhysicalDeviceDescription& device, const DeviceRequest& request) {
    DeviceSelectionEvaluation result;
    const auto reject = [&result, &device](std::string reason) {
        result.rejections.push_back({device.identity.name, std::move(reason)});
    };

    if (request.backend != BackendId::Unknown && device.identity.backend != request.backend) {
        reject("backend identity does not match the requested backend");
    }
    if (request.minimum_api_version.major != 0 &&
        !device.identity.api_version.at_least(request.minimum_api_version)) {
        reject("device API version is below the required minimum");
    }
    if (request.required_uuid.has_value() &&
        (!device.identity.uuid.available || device.identity.uuid != *request.required_uuid)) {
        reject("device UUID does not match the explicit request");
    }

    result.feature_validation = validate_feature_requirements(device.capabilities, request.features);
    for (const auto& feature_rejection : result.feature_validation.rejected) {
        if (feature_rejection.priority == RequirementPriority::Required) {
            reject("required feature unavailable: " + feature_rejection.reason);
        }
    }
    result.accepted = result.rejections.empty();
    return result;
}

class IPlatformSurface;
class IPresentationTarget;

enum class DeviceState : std::uint8_t { Ready, Lost, ShuttingDown, Destroyed };

class IDeviceExtension {
public:
    virtual ~IDeviceExtension() = default;
};

enum class ExtensionId : std::uint16_t {
    QueueTopology,
    AsyncTransferQueue,
    ExplicitSwapchain,
    ComputeCommands,
    GpuTimestampQueries,
    NativeBackendAccess,
    ExternalMemoryInterop,
    PresentationCapabilities
};

// A physical device is an engine-owned description object. Its native handle
// remains private to the backend and is never exposed through this interface.
class IPhysicalDevice {
public:
    virtual ~IPhysicalDevice() = default;
    [[nodiscard]] virtual BackendId backend() const noexcept = 0;
    [[nodiscard]] virtual const PhysicalDeviceDescription& description() const noexcept = 0;
};

// Incremental device contract: only bootstrap/lifecycle semantics are mandatory.
// Resource, command, pipeline and presentation factories are typed optional
// extensions until their corresponding M2 increments are implemented. This
// prevents a backend from advertising fake operations merely to satisfy a
// premature monolithic interface.
class IRenderDevice {
public:
    virtual ~IRenderDevice() = default;
    [[nodiscard]] virtual BackendId backend() const noexcept = 0;
    [[nodiscard]] virtual DeviceState state() const noexcept = 0;
    [[nodiscard]] virtual std::uint64_t device_epoch() const noexcept = 0;
    [[nodiscard]] virtual const PhysicalDeviceDescription& description() const noexcept = 0;
    [[nodiscard]] virtual IDeviceExtension* query_extension(ExtensionId id) noexcept = 0;
    [[nodiscard]] virtual const IDeviceExtension* query_extension(ExtensionId id) const noexcept = 0;
};

class ICommandDevice : public IDeviceExtension {
public:
    [[nodiscard]] virtual ICommandExecutor& command_executor() noexcept = 0;
};

class IResourceFactory : public IDeviceExtension {
public:
    [[nodiscard]] virtual RhiResult<BufferHandle> create_buffer(const BufferDesc& desc) = 0;
    [[nodiscard]] virtual RhiResult<TextureHandle> create_texture(const TextureDesc& desc) = 0;
    [[nodiscard]] virtual RhiResult<TextureViewHandle> create_texture_view(
        TextureHandle texture, const TextureViewDesc& desc) = 0;
    [[nodiscard]] virtual RhiResult<SamplerHandle> create_sampler(const SamplerDesc& desc) = 0;
};

class IPipelineFactory : public IDeviceExtension {
public:
    [[nodiscard]] virtual RhiResult<ShaderHandle> create_shader_module(const ShaderArtifactDesc& desc) = 0;
    [[nodiscard]] virtual RhiResult<BindingGroupLayoutHandle> create_binding_group_layout(
        const BindingGroupLayoutDesc& desc) = 0;
    [[nodiscard]] virtual RhiResult<BindingGroupHandle> create_binding_group(const BindingGroupDesc& desc) = 0;
    [[nodiscard]] virtual RhiResult<PipelineLayoutHandle> create_pipeline_layout(
        const PipelineLayoutDesc& desc) = 0;
    [[nodiscard]] virtual RhiResult<PipelineHandle> create_graphics_pipeline(
        const GraphicsPipelineDesc& desc) = 0;
    [[nodiscard]] virtual RhiResult<RenderPassHandle> create_render_pass(const RenderPassSignature& desc) = 0;
    [[nodiscard]] virtual RhiResult<FramebufferHandle> create_framebuffer(const FramebufferDesc& desc) = 0;
};

class IPresentationFactory : public IDeviceExtension {
public:
    [[nodiscard]] virtual RhiResult<std::shared_ptr<IPresentationTarget>> create_presentation_target(
        IPlatformSurface& surface) = 0;
};

class IRenderingBackend {
public:
    virtual ~IRenderingBackend() = default;
    [[nodiscard]] virtual BackendId backend() const noexcept = 0;
    [[nodiscard]] virtual RhiResult<std::vector<std::shared_ptr<IPhysicalDevice>>> enumerate_physical_devices() = 0;
    [[nodiscard]] virtual RhiResult<std::unique_ptr<IRenderDevice>> create_device(
        const IPhysicalDevice& physical_device, const DeviceRequest& request) = 0;

    // Convenience projection for tools that need serializable descriptions only.
    [[nodiscard]] RhiResult<std::vector<PhysicalDeviceDescription>> enumerate_devices() {
        auto physical = enumerate_physical_devices();
        if (!physical) return RhiResult<std::vector<PhysicalDeviceDescription>>::failure(physical.error());
        std::vector<PhysicalDeviceDescription> descriptions;
        descriptions.reserve(physical.value().size());
        for (const auto& item : physical.value()) descriptions.push_back(item->description());
        return RhiResult<std::vector<PhysicalDeviceDescription>>::success(std::move(descriptions));
    }
};

template <typename Extension>
[[nodiscard]] Extension* query_device_extension(IRenderDevice& device, ExtensionId id) noexcept {
    return dynamic_cast<Extension*>(device.query_extension(id));
}

template <typename Extension>
[[nodiscard]] const Extension* query_device_extension(const IRenderDevice& device, ExtensionId id) noexcept {
    return dynamic_cast<const Extension*>(device.query_extension(id));
}

} // namespace mengine::rendering
