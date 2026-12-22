#pragma once

#include "mengine/graphics/gpu_selection.hpp"
#include "mengine/rendering/device.hpp"
#include "vulkan_capability_report.hpp"

#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace mengine::rendering { class IPlatformSurface; }

namespace mengine::graphics::vulkan {

enum class ValidationMode : std::uint8_t { Off, IfAvailable, Required };

struct VulkanBackendOptions {
    rendering::IPlatformSurface* surface{}; // non-owning; must outlive backend, physical-device refs and devices
    GpuPreference gpu_preference{GpuPreference::Automatic};
    std::string preferred_device_uuid;
    ValidationMode validation{ValidationMode::IfAvailable};
};

class VulkanBackend final : public rendering::IRenderingBackend {
public:
    [[nodiscard]] static rendering::RhiResult<std::unique_ptr<VulkanBackend>> create(
        const VulkanBackendOptions& options);
    ~VulkanBackend() override;
    VulkanBackend(const VulkanBackend&) = delete;
    VulkanBackend& operator=(const VulkanBackend&) = delete;

    [[nodiscard]] rendering::BackendId backend() const noexcept override;
    [[nodiscard]] rendering::RhiResult<std::vector<std::shared_ptr<rendering::IPhysicalDevice>>>
        enumerate_physical_devices() override;
    [[nodiscard]] rendering::RhiResult<std::unique_ptr<rendering::IRenderDevice>> create_device(
        const rendering::IPhysicalDevice& physical_device,
        const rendering::DeviceRequest& request) override;

    [[nodiscard]] rendering::RhiResult<std::shared_ptr<rendering::IPhysicalDevice>> select_preferred_device(
        const rendering::DeviceRequest& request);
    [[nodiscard]] const VulkanCapabilityReport& report() const noexcept;
    [[nodiscard]] std::string report_json() const;
    void record_device_creation_result(bool success, std::string error = {});
    [[nodiscard]] std::uint64_t validation_warning_count() const noexcept;
    [[nodiscard]] std::uint64_t validation_error_count() const noexcept;

private:
    struct Impl;
    explicit VulkanBackend(std::unique_ptr<Impl> impl);
    [[nodiscard]] rendering::RhiResult<void> initialize(const VulkanBackendOptions& options);
    std::unique_ptr<Impl> impl_;
};

} // namespace mengine::graphics::vulkan
