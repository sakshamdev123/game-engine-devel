#include "vulkan_backend.hpp"

#include "mengine/engine.hpp"
#include "mengine/log.hpp"
#include "mengine/rendering/extensions.hpp"
#include "mengine/rendering/presentation.hpp"
#include "vulkan_surface_provider.hpp"

#include <vulkan/vulkan.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <iterator>
#include <limits>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#ifndef MENGINE_BUILD_IDENTITY
#define MENGINE_BUILD_IDENTITY "unknown-build-identity"
#endif

namespace mengine::graphics::vulkan {
namespace {
using namespace mengine::rendering;
constexpr std::uint32_t invalid_family = std::numeric_limits<std::uint32_t>::max();
std::atomic_uint64_t validation_errors{0};
std::atomic_uint64_t validation_warnings{0};

RhiError make_error(RhiErrorCode code, std::string operation, std::string message,
                    std::int64_t native = 0) {
    return {code, BackendId::Vulkan, std::move(operation), std::move(message), {}, native};
}

ApiVersion api_version(std::uint32_t packed) {
    return {static_cast<std::uint16_t>(VK_VERSION_MAJOR(packed)),
            static_cast<std::uint16_t>(VK_VERSION_MINOR(packed)),
            static_cast<std::uint16_t>(VK_VERSION_PATCH(packed))};
}

std::string api_version_string(std::uint32_t packed) {
    return std::to_string(VK_VERSION_MAJOR(packed)) + "." +
           std::to_string(VK_VERSION_MINOR(packed)) + "." +
           std::to_string(VK_VERSION_PATCH(packed));
}

std::string driver_version_string(std::uint32_t raw) {
    // Vulkan driverVersion is vendor-defined; retain the raw number and provide
    // the Vulkan-style bit-field interpretation as a display aid only.
    return std::to_string(VK_VERSION_MAJOR(raw)) + "." +
           std::to_string(VK_VERSION_MINOR(raw)) + "." +
           std::to_string(VK_VERSION_PATCH(raw)) + " (vendor raw=" + std::to_string(raw) + ")";
}

std::string uuid_hex(const std::uint8_t* bytes, std::size_t count) {
    std::ostringstream out;
    out << std::hex << std::setfill('0');
    for (std::size_t i = 0; i < count; ++i) out << std::setw(2) << static_cast<unsigned int>(bytes[i]);
    return out.str();
}

std::string device_type_name(VkPhysicalDeviceType type) {
    switch (type) {
    case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU: return "integrated";
    case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU: return "discrete";
    case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU: return "virtual";
    case VK_PHYSICAL_DEVICE_TYPE_CPU: return "cpu";
    default: return "other";
    }
}

GpuKind gpu_kind(VkPhysicalDeviceType type) {
    switch (type) {
    case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU: return GpuKind::Integrated;
    case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU: return GpuKind::Discrete;
    case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU: return GpuKind::Virtual;
    case VK_PHYSICAL_DEVICE_TYPE_CPU: return GpuKind::Cpu;
    default: return GpuKind::Other;
    }
}

std::string vk_result_string(VkResult result) {
    switch (result) {
    case VK_SUCCESS: return "VK_SUCCESS";
    case VK_INCOMPLETE: return "VK_INCOMPLETE";
    case VK_ERROR_OUT_OF_HOST_MEMORY: return "VK_ERROR_OUT_OF_HOST_MEMORY";
    case VK_ERROR_OUT_OF_DEVICE_MEMORY: return "VK_ERROR_OUT_OF_DEVICE_MEMORY";
    case VK_ERROR_INITIALIZATION_FAILED: return "VK_ERROR_INITIALIZATION_FAILED";
    case VK_ERROR_DEVICE_LOST: return "VK_ERROR_DEVICE_LOST";
    case VK_ERROR_LAYER_NOT_PRESENT: return "VK_ERROR_LAYER_NOT_PRESENT";
    case VK_ERROR_EXTENSION_NOT_PRESENT: return "VK_ERROR_EXTENSION_NOT_PRESENT";
    case VK_ERROR_FEATURE_NOT_PRESENT: return "VK_ERROR_FEATURE_NOT_PRESENT";
    case VK_ERROR_INCOMPATIBLE_DRIVER: return "VK_ERROR_INCOMPATIBLE_DRIVER";
    case VK_ERROR_SURFACE_LOST_KHR: return "VK_ERROR_SURFACE_LOST_KHR";
    default: return "VkResult(" + std::to_string(static_cast<int>(result)) + ")";
    }
}

template <typename Properties>
bool contains_name(const std::vector<Properties>& values, const char* name) {
    return std::any_of(values.begin(), values.end(), [name](const Properties& value) {
        return std::strcmp(value.extensionName, name) == 0;
    });
}

bool contains_layer(const std::vector<VkLayerProperties>& values, const char* name) {
    return std::any_of(values.begin(), values.end(), [name](const auto& value) {
        return std::strcmp(value.layerName, name) == 0;
    });
}

std::string format_name(VkFormat format) {
    switch (format) {
    case VK_FORMAT_R8_UNORM: return "R8_UNORM";
    case VK_FORMAT_R8G8_UNORM: return "RG8_UNORM";
    case VK_FORMAT_R8G8B8A8_UNORM: return "RGBA8_UNORM";
    case VK_FORMAT_R8G8B8A8_SRGB: return "RGBA8_SRGB";
    case VK_FORMAT_B8G8R8A8_UNORM: return "BGRA8_UNORM";
    case VK_FORMAT_B8G8R8A8_SRGB: return "BGRA8_SRGB";
    case VK_FORMAT_R16_SFLOAT: return "R16_SFLOAT";
    case VK_FORMAT_R16G16_SFLOAT: return "RG16_SFLOAT";
    case VK_FORMAT_R16G16B16A16_SFLOAT: return "RGBA16_SFLOAT";
    case VK_FORMAT_R32_SFLOAT: return "R32_SFLOAT";
    case VK_FORMAT_R32G32_SFLOAT: return "RG32_SFLOAT";
    case VK_FORMAT_R32G32B32A32_SFLOAT: return "RGBA32_SFLOAT";
    case VK_FORMAT_D16_UNORM: return "D16_UNORM";
    case VK_FORMAT_D24_UNORM_S8_UINT: return "D24_UNORM_S8_UINT";
    case VK_FORMAT_D32_SFLOAT: return "D32_SFLOAT";
    case VK_FORMAT_D32_SFLOAT_S8_UINT: return "D32_SFLOAT_S8_UINT";
    default: return "VK_FORMAT_" + std::to_string(static_cast<int>(format));
    }
}

std::string color_space_name(VkColorSpaceKHR color_space) {
    switch (color_space) {
    case VK_COLOR_SPACE_SRGB_NONLINEAR_KHR: return "SRGB_NONLINEAR";
#ifdef VK_COLOR_SPACE_DISPLAY_P3_NONLINEAR_EXT
    case VK_COLOR_SPACE_DISPLAY_P3_NONLINEAR_EXT: return "DISPLAY_P3_NONLINEAR";
#endif
#ifdef VK_COLOR_SPACE_EXTENDED_SRGB_LINEAR_EXT
    case VK_COLOR_SPACE_EXTENDED_SRGB_LINEAR_EXT: return "EXTENDED_SRGB_LINEAR";
#endif
    default: return "VkColorSpaceKHR(" + std::to_string(static_cast<int>(color_space)) + ")";
    }
}

std::string present_mode_name(VkPresentModeKHR mode) {
    switch (mode) {
    case VK_PRESENT_MODE_IMMEDIATE_KHR: return "IMMEDIATE";
    case VK_PRESENT_MODE_MAILBOX_KHR: return "MAILBOX";
    case VK_PRESENT_MODE_FIFO_KHR: return "FIFO";
    case VK_PRESENT_MODE_FIFO_RELAXED_KHR: return "FIFO_RELAXED";
    default: return "VkPresentModeKHR(" + std::to_string(static_cast<int>(mode)) + ")";
    }
}

PixelFormat pixel_format(VkFormat format) {
    switch (format) {
    case VK_FORMAT_R8_UNORM: return PixelFormat::R8_UNorm;
    case VK_FORMAT_R8G8_UNORM: return PixelFormat::RG8_UNorm;
    case VK_FORMAT_R8G8B8A8_UNORM: return PixelFormat::RGBA8_UNorm;
    case VK_FORMAT_R8G8B8A8_SRGB: return PixelFormat::RGBA8_sRGB;
    case VK_FORMAT_B8G8R8A8_UNORM: return PixelFormat::BGRA8_UNorm;
    case VK_FORMAT_B8G8R8A8_SRGB: return PixelFormat::BGRA8_sRGB;
    case VK_FORMAT_R16_SFLOAT: return PixelFormat::R16_Float;
    case VK_FORMAT_R16G16_SFLOAT: return PixelFormat::RG16_Float;
    case VK_FORMAT_R16G16B16A16_SFLOAT: return PixelFormat::RGBA16_Float;
    case VK_FORMAT_R32_SFLOAT: return PixelFormat::R32_Float;
    case VK_FORMAT_R32G32_SFLOAT: return PixelFormat::RG32_Float;
    case VK_FORMAT_R32G32B32A32_SFLOAT: return PixelFormat::RGBA32_Float;
    case VK_FORMAT_D16_UNORM: return PixelFormat::D16_UNorm;
    case VK_FORMAT_D24_UNORM_S8_UINT: return PixelFormat::D24_UNorm_S8_UInt;
    case VK_FORMAT_D32_SFLOAT: return PixelFormat::D32_Float;
    case VK_FORMAT_D32_SFLOAT_S8_UINT: return PixelFormat::D32_Float_S8_UInt;
    default: return PixelFormat::Unknown;
    }
}

std::vector<std::uint32_t> sample_count_values(VkSampleCountFlags flags) {
    std::vector<std::uint32_t> result;
    const std::array<std::pair<VkSampleCountFlagBits, std::uint32_t>, 7> values{{
        {VK_SAMPLE_COUNT_1_BIT, 1}, {VK_SAMPLE_COUNT_2_BIT, 2},
        {VK_SAMPLE_COUNT_4_BIT, 4}, {VK_SAMPLE_COUNT_8_BIT, 8},
        {VK_SAMPLE_COUNT_16_BIT, 16}, {VK_SAMPLE_COUNT_32_BIT, 32},
        {VK_SAMPLE_COUNT_64_BIT, 64}}};
    for (const auto& [bit, count] : values) if ((flags & bit) != 0) result.push_back(count);
    return result;
}

std::vector<std::string> rejection_reasons(const PhysicalDeviceCandidate& candidate, bool surface_required) {
    std::vector<std::string> reasons;
    if (candidate.api_version < vulkan_1_1_api_version) reasons.emplace_back("physical-device Vulkan API version is below 1.1");
    if (!candidate.has_graphics_queue) reasons.emplace_back("no graphics-capable queue family");
    if (surface_required) {
        if (!candidate.has_swapchain_extension) reasons.emplace_back("VK_KHR_swapchain is unavailable");
        if (!candidate.has_surface_formats) reasons.emplace_back("surface exposes no supported formats");
        if (!candidate.has_present_modes) reasons.emplace_back("surface exposes no presentation modes");
        if (!candidate.supports_color_attachment) reasons.emplace_back("surface does not support color-attachment usage");
        if (!candidate.has_presentation_queue) reasons.emplace_back("no queue family can present to the supplied surface");
    }
    return reasons;
}

FeatureSupport feature(FeatureId id, bool supported, std::string explanation) {
    return {id, supported ? FeatureSupportLevel::Supported : FeatureSupportLevel::Unsupported,
            false, std::move(explanation), {}};
}

std::string current_utc() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t value = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#if defined(_WIN32)
    gmtime_s(&tm, &value);
#else
    gmtime_r(&value, &tm);
#endif
    std::ostringstream out;
    out << std::put_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
    return out.str();
}

FeatureId feature_from_name(const std::string& name) {
    if (name == "rasterization") return FeatureId::Rasterization;
    if (name == "depth_stencil") return FeatureId::DepthStencil;
    if (name == "texture_sampling") return FeatureId::TextureSampling;
    if (name == "texture_arrays") return FeatureId::TextureArrays;
    if (name == "instanced_drawing") return FeatureId::InstancedDrawing;
    if (name == "independent_blend") return FeatureId::IndependentBlend;
    if (name == "sampler_anisotropy") return FeatureId::SamplerAnisotropy;
    if (name == "compute_commands") return FeatureId::ComputeCommands;
    if (name == "storage_buffers") return FeatureId::StorageBuffers;
    if (name == "storage_images") return FeatureId::StorageImages;
    if (name == "indirect_drawing") return FeatureId::IndirectDrawing;
    if (name == "async_transfer") return FeatureId::AsyncTransfer;
    if (name == "explicit_swapchain") return FeatureId::ExplicitSwapchain;
    if (name == "timestamp_queries") return FeatureId::TimestampQueries;
    if (name == "debug_labels") return FeatureId::DebugLabels;
    if (name == "native_backend_access") return FeatureId::NativeBackendAccess;
    return FeatureId::ExternalMemoryInterop;
}

std::string preference_name(GpuPreference preference) {
    switch (preference) {
    case GpuPreference::PreferIntegrated: return "integrated";
    case GpuPreference::PreferDiscrete: return "discrete";
    case GpuPreference::PreferSoftware: return "software";
    case GpuPreference::Automatic: return "automatic";
    }
    return "automatic";
}

VKAPI_ATTR VkBool32 VKAPI_CALL validation_callback(
    VkDebugUtilsMessageSeverityFlagBitsEXT severity,
    VkDebugUtilsMessageTypeFlagsEXT,
    const VkDebugUtilsMessengerCallbackDataEXT* data, void*) {
    const char* message = data && data->pMessage ? data->pMessage : "(no Vulkan validation message)";
    if ((severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT) != 0) {
        validation_errors.fetch_add(1, std::memory_order_relaxed);
        MENGINE_LOG(mengine::LogLevel::Error, "vulkan.validation", message);
    } else if ((severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT) != 0) {
        validation_warnings.fetch_add(1, std::memory_order_relaxed);
        MENGINE_LOG(mengine::LogLevel::Warning, "vulkan.validation", message);
    } else {
        MENGINE_LOG(mengine::LogLevel::Debug, "vulkan.validation", message);
    }
    return VK_FALSE;
}

struct VulkanBackendState {
    VkInstance instance{VK_NULL_HANDLE};
    VkDebugUtilsMessengerEXT debug_messenger{VK_NULL_HANDLE};
    PFN_vkDestroyDebugUtilsMessengerEXT destroy_debug_messenger{};
    VkSurfaceKHR surface{VK_NULL_HANDLE};
    bool validation_enabled{};
    bool has_surface{};
    std::uint32_t loader_api{VK_API_VERSION_1_0};
    VulkanCapabilityReport report;

    ~VulkanBackendState() {
        if (surface != VK_NULL_HANDLE && instance != VK_NULL_HANDLE) {
            // VkSurfaceKHR destruction is a Vulkan-loader operation; do not
            // retain or call back into a possibly already-destroyed SDL window.
            vkDestroySurfaceKHR(instance, surface, nullptr);
            surface = VK_NULL_HANDLE;
        }
        if (debug_messenger != VK_NULL_HANDLE && destroy_debug_messenger && instance != VK_NULL_HANDLE) {
            destroy_debug_messenger(instance, debug_messenger, nullptr);
            debug_messenger = VK_NULL_HANDLE;
        }
        if (instance != VK_NULL_HANDLE) {
            vkDestroyInstance(instance, nullptr);
            instance = VK_NULL_HANDLE;
        }
    }
};

struct QueueFamilyData {
    VkQueueFamilyProperties native{};
    bool presentation{};
};

struct VulkanPhysicalDevice final : IPhysicalDevice {
    std::shared_ptr<VulkanBackendState> state;
    VkPhysicalDevice handle{VK_NULL_HANDLE};
    VkPhysicalDeviceProperties properties{};
    VkPhysicalDeviceMemoryProperties memory_properties{};
    VkPhysicalDeviceFeatures features{};
    VkPhysicalDeviceIDProperties id_properties{};
    VkPhysicalDeviceDriverProperties driver_properties{};
    bool driver_properties_available{};
    std::vector<VkExtensionProperties> extension_properties;
    std::vector<std::string> extension_names;
    std::vector<QueueFamilyData> queue_families;
    mengine::graphics::QueueFamilySelection queues;
    VkSurfaceCapabilitiesKHR surface_capabilities{};
    std::vector<VkSurfaceFormatKHR> surface_formats;
    std::vector<VkPresentModeKHR> present_modes;
    PhysicalDeviceCandidate selection_candidate;
    CapabilityDevice report;
    PhysicalDeviceDescription description_data;

    BackendId backend() const noexcept override { return BackendId::Vulkan; }
    const PhysicalDeviceDescription& description() const noexcept override { return description_data; }
};

struct VulkanLogicalQueue {
    std::uint32_t logical_id{};
    std::uint32_t family_index{};
    VkQueue queue{VK_NULL_HANDLE};
};

class VulkanRenderDevice final : public IRenderDevice, public IQueueTopology, public IPresentationCapabilities {
public:
    VulkanRenderDevice(std::shared_ptr<VulkanBackendState> state,
                       std::shared_ptr<VulkanPhysicalDevice> physical,
                       VkDevice device,
                       std::vector<VulkanLogicalQueue> logical_queues,
                       std::vector<QueueDescription> queue_descriptions,
                       PresentationSurfaceCapabilities presentation,
                       PhysicalDeviceDescription description)
        : state_(std::move(state)), physical_(std::move(physical)), device_(device),
          logical_queues_(std::move(logical_queues)), queue_descriptions_(std::move(queue_descriptions)),
          presentation_(std::move(presentation)), description_(std::move(description)) {
        for (const auto& item : logical_queues_) native_queues_.push_back(item.queue);
    }
    ~VulkanRenderDevice() override {
        if (device_ != VK_NULL_HANDLE) {
            // Increment 2 does not submit work yet. This wait is teardown-only,
            // not a substitute for Increment 5 completion tracking.
            (void)vkDeviceWaitIdle(device_);
            vkDestroyDevice(device_, nullptr);
            device_ = VK_NULL_HANDLE;
        }
    }
    BackendId backend() const noexcept override { return BackendId::Vulkan; }
    DeviceState state() const noexcept override { return state_value_; }
    std::uint64_t device_epoch() const noexcept override { return epoch_; }
    const PhysicalDeviceDescription& description() const noexcept override { return description_; }
    IDeviceExtension* query_extension(ExtensionId id) noexcept override {
        if (id == ExtensionId::QueueTopology) return static_cast<IQueueTopology*>(this);
        if (id == ExtensionId::PresentationCapabilities && presentation_.available) return static_cast<IPresentationCapabilities*>(this);
        return nullptr;
    }
    const IDeviceExtension* query_extension(ExtensionId id) const noexcept override {
        if (id == ExtensionId::QueueTopology) return static_cast<const IQueueTopology*>(this);
        if (id == ExtensionId::PresentationCapabilities && presentation_.available) return static_cast<const IPresentationCapabilities*>(this);
        return nullptr;
    }
    const std::vector<QueueDescription>& queues() const noexcept override { return queue_descriptions_; }
    bool can_submit_independently(std::uint32_t first, std::uint32_t second) const noexcept override {
        if (first >= native_queues_.size() || second >= native_queues_.size()) return false;
        return first != second && native_queues_[first] != native_queues_[second];
    }
    const PresentationSurfaceCapabilities& surface_capabilities() const noexcept override { return presentation_; }
    VkDevice native_device() const noexcept { return device_; }
private:
    std::shared_ptr<VulkanBackendState> state_;
    std::shared_ptr<VulkanPhysicalDevice> physical_;
    VkDevice device_{VK_NULL_HANDLE};
    DeviceState state_value_{DeviceState::Ready};
    std::uint64_t epoch_{1};
    std::vector<VulkanLogicalQueue> logical_queues_;
    std::vector<QueueDescription> queue_descriptions_;
    std::vector<VkQueue> native_queues_;
    PresentationSurfaceCapabilities presentation_;
    PhysicalDeviceDescription description_;
};

void run_presentation_swapchain_smoke(
    VkDevice logical_device,
    const VulkanPhysicalDevice& physical,
    const VulkanSurfaceProvider* surface_provider,
    CapabilityPresentationSmoke& report) {
    if (!physical.state->has_surface) {
        report.status = "not_requested";
        return;
    }
    if (logical_device == VK_NULL_HANDLE || !surface_provider ||
        physical.surface_formats.empty() || physical.present_modes.empty() ||
        (physical.surface_capabilities.supportedUsageFlags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) == 0) {
        report.status = "failed";
        report.error = "logical device, SDL drawable, surface formats/modes or color-attachment usage unavailable";
        return;
    }

    std::uint32_t drawable_width = 0;
    std::uint32_t drawable_height = 0;
    surface_provider->drawable_size_pixels(drawable_width, drawable_height);
    VkExtent2D extent{};
    if (physical.surface_capabilities.currentExtent.width != std::numeric_limits<std::uint32_t>::max()) {
        extent = physical.surface_capabilities.currentExtent;
    } else {
        if (drawable_width == 0 || drawable_height == 0) {
            report.status = "capability_limited";
            report.error = "SDL drawable has zero extent (window minimized or not drawable); swapchain smoke test not attempted";
            return;
        }
        extent.width = std::clamp(drawable_width,
            physical.surface_capabilities.minImageExtent.width,
            physical.surface_capabilities.maxImageExtent.width);
        extent.height = std::clamp(drawable_height,
            physical.surface_capabilities.minImageExtent.height,
            physical.surface_capabilities.maxImageExtent.height);
    }
    if (extent.width == 0 || extent.height == 0) {
        report.status = "capability_limited";
        report.error = "surface reports a zero-sized current extent; swapchain smoke test not attempted";
        return;
    }

    VkSurfaceFormatKHR chosen_format = physical.surface_formats.front();
    const auto prefer_format = [&](VkFormat format, VkColorSpaceKHR color_space) {
        const auto it = std::find_if(physical.surface_formats.begin(), physical.surface_formats.end(),
            [&](const VkSurfaceFormatKHR& candidate) {
                return candidate.format == format && candidate.colorSpace == color_space;
            });
        if (it != physical.surface_formats.end()) chosen_format = *it;
    };
    if (physical.surface_formats.size() == 1 && physical.surface_formats.front().format == VK_FORMAT_UNDEFINED) {
        // The application may choose a concrete format, but must preserve the
        // color space advertised for this surface.
        chosen_format.format = VK_FORMAT_B8G8R8A8_UNORM;
    } else {
        prefer_format(VK_FORMAT_B8G8R8A8_SRGB, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR);
        if (chosen_format.format != VK_FORMAT_B8G8R8A8_SRGB) {
            prefer_format(VK_FORMAT_R8G8B8A8_SRGB, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR);
        }
        if (chosen_format.format != VK_FORMAT_B8G8R8A8_SRGB &&
            chosen_format.format != VK_FORMAT_R8G8B8A8_SRGB) {
            prefer_format(VK_FORMAT_B8G8R8A8_UNORM, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR);
        }
    }

    if (std::find(physical.present_modes.begin(), physical.present_modes.end(), VK_PRESENT_MODE_FIFO_KHR) ==
        physical.present_modes.end()) {
        report.status = "failed";
        report.error = "surface does not expose the Vulkan-required FIFO presentation mode";
        return;
    }
    std::uint32_t image_count = physical.surface_capabilities.minImageCount + 1;
    if (physical.surface_capabilities.maxImageCount != 0) {
        image_count = std::min(image_count, physical.surface_capabilities.maxImageCount);
    }
    image_count = std::max(image_count, physical.surface_capabilities.minImageCount);

    constexpr std::array<VkCompositeAlphaFlagBitsKHR, 4> alpha_preferences{{
        VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR,
        VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR,
        VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR}};
    VkCompositeAlphaFlagBitsKHR composite_alpha{};
    bool alpha_found = false;
    for (const auto candidate : alpha_preferences) {
        if ((physical.surface_capabilities.supportedCompositeAlpha & candidate) != 0) {
            composite_alpha = candidate;
            alpha_found = true;
            break;
        }
    }
    if (!alpha_found) {
        report.status = "failed";
        report.error = "surface exposes no supported composite-alpha mode";
        return;
    }

    const std::uint32_t graphics_family = *physical.queues.graphics_family;
    const std::uint32_t present_family = *physical.queues.presentation_family;
    const std::array<std::uint32_t, 2> queue_families{{graphics_family, present_family}};
    VkSwapchainCreateInfoKHR create{};
    create.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    create.surface = physical.state->surface;
    create.minImageCount = image_count;
    create.imageFormat = chosen_format.format;
    create.imageColorSpace = chosen_format.colorSpace;
    create.imageExtent = extent;
    create.imageArrayLayers = 1;
    create.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    if (graphics_family != present_family) {
        create.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        create.queueFamilyIndexCount = static_cast<std::uint32_t>(queue_families.size());
        create.pQueueFamilyIndices = queue_families.data();
    } else {
        create.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }
    create.preTransform = physical.surface_capabilities.currentTransform;
    create.compositeAlpha = composite_alpha;
    create.presentMode = VK_PRESENT_MODE_FIFO_KHR;
    create.clipped = VK_TRUE;
    create.oldSwapchain = VK_NULL_HANDLE;

    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    const VkResult create_result = vkCreateSwapchainKHR(logical_device, &create, nullptr, &swapchain);
    if (create_result != VK_SUCCESS) {
        report.status = "failed";
        report.error = "vkCreateSwapchainKHR: " + vk_result_string(create_result);
        return;
    }

    std::uint32_t actual_image_count = 0;
    VkResult image_result = vkGetSwapchainImagesKHR(logical_device, swapchain, &actual_image_count, nullptr);
    if (image_result == VK_SUCCESS && actual_image_count > 0) {
        std::vector<VkImage> images(actual_image_count);
        image_result = vkGetSwapchainImagesKHR(logical_device, swapchain, &actual_image_count, images.data());
        if (image_result == VK_SUCCESS && actual_image_count > 0) {
            report.status = "created_and_destroyed";
            report.width = extent.width;
            report.height = extent.height;
            report.image_count = actual_image_count;
            report.image_format = format_name(chosen_format.format);
            report.color_space = color_space_name(chosen_format.colorSpace);
            report.present_mode = present_mode_name(VK_PRESENT_MODE_FIFO_KHR);
        }
    }
    vkDestroySwapchainKHR(logical_device, swapchain, nullptr);
    if (report.status != "created_and_destroyed") {
        report.status = "failed";
        report.error = "vkGetSwapchainImagesKHR: " + vk_result_string(image_result);
    }
}

CapabilitySurface make_surface_report(const VulkanPhysicalDevice& device) {
    CapabilitySurface result;
    if (!device.state->has_surface) return result;
    result.available = true;
    result.min_image_count = device.surface_capabilities.minImageCount;
    result.max_image_count = device.surface_capabilities.maxImageCount;
    if (device.surface_capabilities.currentExtent.width != std::numeric_limits<std::uint32_t>::max()) {
        result.current_width = device.surface_capabilities.currentExtent.width;
        result.current_height = device.surface_capabilities.currentExtent.height;
    }
    result.min_width = device.surface_capabilities.minImageExtent.width;
    result.min_height = device.surface_capabilities.minImageExtent.height;
    result.max_width = device.surface_capabilities.maxImageExtent.width;
    result.max_height = device.surface_capabilities.maxImageExtent.height;
    const auto usage = device.surface_capabilities.supportedUsageFlags;
    if ((usage & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) != 0) result.supported_usages.emplace_back("color_attachment");
    if ((usage & VK_IMAGE_USAGE_TRANSFER_SRC_BIT) != 0) result.supported_usages.emplace_back("transfer_source");
    if ((usage & VK_IMAGE_USAGE_TRANSFER_DST_BIT) != 0) result.supported_usages.emplace_back("transfer_destination");
    for (const auto& format : device.surface_formats) {
        result.formats.push_back({format_name(format.format), static_cast<std::int32_t>(format.format),
                                  color_space_name(format.colorSpace), static_cast<std::int32_t>(format.colorSpace)});
    }
    for (const auto mode : device.present_modes) result.present_modes.push_back(present_mode_name(mode));
    for (const auto& family : device.queue_families) if (family.presentation) result.presentation_queue_families.push_back(
        static_cast<std::uint32_t>(&family - device.queue_families.data()));
    return result;
}

PresentationSurfaceCapabilities make_portable_surface_caps(const VulkanPhysicalDevice& device,
                                                             const std::vector<VulkanLogicalQueue>& queues) {
    PresentationSurfaceCapabilities result;
    if (!device.state->has_surface) return result;
    result.available = true;
    result.min_image_count = device.surface_capabilities.minImageCount;
    result.max_image_count = device.surface_capabilities.maxImageCount;
    if (device.surface_capabilities.currentExtent.width != std::numeric_limits<std::uint32_t>::max()) {
        result.current_width = device.surface_capabilities.currentExtent.width;
        result.current_height = device.surface_capabilities.currentExtent.height;
    }
    result.min_width = device.surface_capabilities.minImageExtent.width;
    result.min_height = device.surface_capabilities.minImageExtent.height;
    result.max_width = device.surface_capabilities.maxImageExtent.width;
    result.max_height = device.surface_capabilities.maxImageExtent.height;
    result.color_attachment_usage = (device.surface_capabilities.supportedUsageFlags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) != 0;
    for (const auto& format : device.surface_formats) {
        result.formats.push_back({pixel_format(format.format), color_space_name(format.colorSpace)});
    }
    for (const auto mode : device.present_modes) result.present_modes.push_back(present_mode_name(mode));
    for (const auto& queue : queues) {
        if (queue.family_index < device.queue_families.size() && device.queue_families[queue.family_index].presentation) {
            result.presentation_queue_logical_ids.push_back(queue.logical_id);
        }
    }
    return result;
}

void populate_formats(VulkanPhysicalDevice& device) {
    struct Entry { VkFormat vk; const char* name; };
    constexpr std::array<Entry, 16> formats{{
        {VK_FORMAT_R8_UNORM, "R8_UNORM"}, {VK_FORMAT_R8G8_UNORM, "RG8_UNORM"},
        {VK_FORMAT_R8G8B8A8_UNORM, "RGBA8_UNORM"}, {VK_FORMAT_R8G8B8A8_SRGB, "RGBA8_SRGB"},
        {VK_FORMAT_B8G8R8A8_UNORM, "BGRA8_UNORM"}, {VK_FORMAT_B8G8R8A8_SRGB, "BGRA8_SRGB"},
        {VK_FORMAT_R16_SFLOAT, "R16_SFLOAT"}, {VK_FORMAT_R16G16_SFLOAT, "RG16_SFLOAT"},
        {VK_FORMAT_R16G16B16A16_SFLOAT, "RGBA16_SFLOAT"}, {VK_FORMAT_R32_SFLOAT, "R32_SFLOAT"},
        {VK_FORMAT_R32G32_SFLOAT, "RG32_SFLOAT"}, {VK_FORMAT_R32G32B32A32_SFLOAT, "RGBA32_SFLOAT"},
        {VK_FORMAT_D16_UNORM, "D16_UNORM"}, {VK_FORMAT_D24_UNORM_S8_UINT, "D24_UNORM_S8_UINT"},
        {VK_FORMAT_D32_SFLOAT, "D32_SFLOAT"}, {VK_FORMAT_D32_SFLOAT_S8_UINT, "D32_SFLOAT_S8_UINT"}}};
    for (const auto& entry : formats) {
        VkFormatProperties properties{};
        vkGetPhysicalDeviceFormatProperties(device.handle, entry.vk, &properties);
        const VkFormatFeatureFlags flags = properties.optimalTilingFeatures;
        std::vector<std::string> usages;
        VkImageUsageFlags image_usage = 0;
        if ((flags & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT) != 0) { usages.emplace_back("sampled"); image_usage |= VK_IMAGE_USAGE_SAMPLED_BIT; }
        if ((flags & VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT) != 0) { usages.emplace_back("color_attachment"); image_usage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT; }
        if ((flags & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT) != 0) { usages.emplace_back("depth_stencil_attachment"); image_usage |= VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT; }
        if ((flags & VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT) != 0) { usages.emplace_back("storage"); image_usage |= VK_IMAGE_USAGE_STORAGE_BIT; }
        if ((flags & VK_FORMAT_FEATURE_TRANSFER_SRC_BIT) != 0) { usages.emplace_back("transfer_source"); image_usage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT; }
        if ((flags & VK_FORMAT_FEATURE_TRANSFER_DST_BIT) != 0) { usages.emplace_back("transfer_destination"); image_usage |= VK_IMAGE_USAGE_TRANSFER_DST_BIT; }
        std::vector<std::uint32_t> samples;
        if (image_usage != 0) {
            VkImageFormatProperties image_properties{};
            const VkResult result = vkGetPhysicalDeviceImageFormatProperties(
                device.handle, entry.vk, VK_IMAGE_TYPE_2D, VK_IMAGE_TILING_OPTIMAL,
                image_usage, 0, &image_properties);
            if (result == VK_SUCCESS) samples = sample_count_values(image_properties.sampleCounts);
        }
        if (!usages.empty()) {
            CapabilityFormat format_report;
            format_report.name = entry.name;
            format_report.native_format = static_cast<std::int32_t>(entry.vk);
            format_report.supported_usages = usages;
            format_report.sample_counts = samples;
            format_report.linear_tiling_features_raw = static_cast<std::uint32_t>(properties.linearTilingFeatures);
            format_report.optimal_tiling_features_raw = static_cast<std::uint32_t>(properties.optimalTilingFeatures);
            format_report.buffer_features_raw = static_cast<std::uint32_t>(properties.bufferFeatures);
            device.report.formats.push_back(std::move(format_report));
            FormatUsageSupport portable;
            portable.format = pixel_format(entry.vk);
            for (const auto& usage : usages) {
                if (usage == "sampled") portable.usages = portable.usages | TextureUsage::Sampled;
                else if (usage == "color_attachment") portable.usages = portable.usages | TextureUsage::ColorAttachment;
                else if (usage == "depth_stencil_attachment") portable.usages = portable.usages | TextureUsage::DepthStencilAttachment;
                else if (usage == "storage") portable.usages = portable.usages | TextureUsage::Storage;
                else if (usage == "transfer_source") portable.usages = portable.usages | TextureUsage::TransferSource;
                else if (usage == "transfer_destination") portable.usages = portable.usages | TextureUsage::TransferDestination;
            }
            portable.sample_counts = samples;
            device.description_data.capabilities.formats.push_back(std::move(portable));
        }
    }
}

void populate_memory(VulkanPhysicalDevice& device) {
    const auto& memory = device.memory_properties;
    for (std::uint32_t i = 0; i < memory.memoryTypeCount; ++i) {
        const auto flags = memory.memoryTypes[i].propertyFlags;
        device.report.memory_types.push_back({i, memory.memoryTypes[i].heapIndex,
            (flags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT) != 0,
            (flags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) != 0,
            (flags & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT) != 0,
            (flags & VK_MEMORY_PROPERTY_HOST_CACHED_BIT) != 0,
            (flags & VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT) != 0});
    }
    for (std::uint32_t i = 0; i < memory.memoryHeapCount; ++i) {
        const auto flags = memory.memoryHeaps[i].flags;
        device.report.memory_heaps.push_back({i, memory.memoryHeaps[i].size,
            (flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) != 0});
    }
}

void populate_limits(VulkanPhysicalDevice& device) {
    const auto& limits = device.properties.limits;
    auto& report = device.report;
    report.max_image_dimension_1d = limits.maxImageDimension1D;
    report.max_image_dimension_2d = limits.maxImageDimension2D;
    report.max_image_dimension_3d = limits.maxImageDimension3D;
    report.max_image_array_layers = limits.maxImageArrayLayers;
    report.max_color_attachments = limits.maxColorAttachments;
    report.max_vertex_input_attributes = limits.maxVertexInputAttributes;
    report.max_vertex_input_bindings = limits.maxVertexInputBindings;
    report.max_bound_descriptor_sets = limits.maxBoundDescriptorSets;
    report.max_uniform_buffer_range = limits.maxUniformBufferRange;
    report.min_uniform_buffer_offset_alignment = limits.minUniformBufferOffsetAlignment;
    report.min_storage_buffer_offset_alignment = limits.minStorageBufferOffsetAlignment;
    report.max_storage_buffer_range = limits.maxStorageBufferRange;
    report.min_texel_buffer_offset_alignment = limits.minTexelBufferOffsetAlignment;
    report.max_sampler_anisotropy = device.features.samplerAnisotropy == VK_TRUE ? limits.maxSamplerAnisotropy : 1.0F;
    report.color_sample_counts = static_cast<std::uint32_t>(limits.framebufferColorSampleCounts);
    report.depth_sample_counts = static_cast<std::uint32_t>(limits.framebufferDepthSampleCounts);
    report.graphics_queue_family = device.queues.graphics_family;
    report.presentation_queue_family = device.queues.presentation_family;
    report.compute_queue_family = device.queues.compute_family;
    report.transfer_queue_family = device.queues.transfer_family;
    report.graphics_presentation_queue_alias = device.queues.graphics_and_presentation_alias;
    auto& portable = device.description_data.capabilities.limits;
    portable.max_texture_dimension_1d = limits.maxImageDimension1D;
    portable.max_texture_dimension_2d = limits.maxImageDimension2D;
    portable.max_texture_dimension_3d = limits.maxImageDimension3D;
    portable.max_texture_array_layers = limits.maxImageArrayLayers;
    portable.max_color_attachments = limits.maxColorAttachments;
    portable.max_vertex_attributes = limits.maxVertexInputAttributes;
    portable.max_vertex_bindings = limits.maxVertexInputBindings;
    portable.max_bind_groups = limits.maxBoundDescriptorSets;
    // Vulkan 1.1 has no direct equivalent of a backend-neutral maximum number
    // of bindings in one group/set. Preserve the exact native descriptor limits
    // in the detailed report instead of manufacturing a portable equivalence.
    portable.max_bindings_per_group = 0;
    portable.min_uniform_buffer_offset_alignment = limits.minUniformBufferOffsetAlignment;
    portable.min_storage_buffer_offset_alignment = limits.minStorageBufferOffsetAlignment;
    // maxStorageBufferRange is not a generic buffer-size limit. The report
    // retains it separately; zero here means no portable generic limit mapped.
    portable.max_buffer_size = 0;
}

void populate_features(VulkanPhysicalDevice& device) {
    const auto has_format_usage = [&device](TextureUsage usage) {
        return std::any_of(device.description_data.capabilities.formats.begin(), device.description_data.capabilities.formats.end(),
            [usage](const FormatUsageSupport& item) { return contains(item.usages, usage); });
    };
    const bool graphics = device.queues.graphics_family.has_value();
    const bool compute = std::any_of(device.queue_families.begin(), device.queue_families.end(),
        [](const QueueFamilyData& q) { return q.native.queueCount > 0 && (q.native.queueFlags & VK_QUEUE_COMPUTE_BIT) != 0; });
    const bool transfer = device.queues.transfer_family.has_value() &&
        (!device.queues.graphics_family || device.queues.transfer_family != device.queues.graphics_family);
    const bool timestamps = std::any_of(device.queue_families.begin(), device.queue_families.end(),
        [](const QueueFamilyData& q) { return q.native.queueCount > 0 && q.native.timestampValidBits > 0; });
    const bool swapchain = device.state->has_surface &&
        contains_name(device.extension_properties, VK_KHR_SWAPCHAIN_EXTENSION_NAME) &&
        device.queues.valid_for_presentation() && !device.surface_formats.empty() &&
        !device.present_modes.empty() &&
        (device.surface_capabilities.supportedUsageFlags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) != 0;
    const bool debug_labels = std::find(device.state->report.instance_extensions_enabled.begin(),
        device.state->report.instance_extensions_enabled.end(), VK_EXT_DEBUG_UTILS_EXTENSION_NAME) !=
        device.state->report.instance_extensions_enabled.end();
    auto& features = device.description_data.capabilities.features;
    features = {
        feature(FeatureId::Rasterization, graphics, graphics ? "graphics queue is available" : "no graphics queue family"),
        feature(FeatureId::DepthStencil, has_format_usage(TextureUsage::DepthStencilAttachment), "depth/stencil format attachment support queried from Vulkan"),
        feature(FeatureId::TextureSampling, has_format_usage(TextureUsage::Sampled), "sampled-image format support queried from Vulkan"),
        feature(FeatureId::TextureArrays, device.properties.limits.maxImageArrayLayers > 1, "maxImageArrayLayers queried from physical-device limits"),
        feature(FeatureId::InstancedDrawing, graphics, "Vulkan core instanced draw commands are available on a graphics queue"),
        feature(FeatureId::IndependentBlend, device.features.independentBlend == VK_TRUE, "VkPhysicalDeviceFeatures::independentBlend"),
        feature(FeatureId::SamplerAnisotropy, device.features.samplerAnisotropy == VK_TRUE, "VkPhysicalDeviceFeatures::samplerAnisotropy"),
        feature(FeatureId::ComputeCommands, compute, "a compute-capable queue family is available; command submission/dispatch API is deferred to Increment 5"),
        feature(FeatureId::StorageBuffers, true, "storage buffers are part of the Vulkan 1.1 core baseline"),
        feature(FeatureId::StorageImages, has_format_usage(TextureUsage::Storage), "storage-image format support queried from Vulkan"),
        feature(FeatureId::IndirectDrawing, graphics, "Vulkan core indirect draw commands are available on a graphics queue"),
        FeatureSupport{FeatureId::AsyncTransfer, transfer ? FeatureSupportLevel::Conditional : FeatureSupportLevel::Unsupported, false, "a separate transfer-capable queue family is available; async submission is not implemented in Increment 2", {}},
        feature(FeatureId::ExplicitSwapchain, swapchain && !device.surface_formats.empty() && !device.present_modes.empty(), "requires SDL surface, VK_KHR_swapchain, formats and present modes"),
        feature(FeatureId::TimestampQueries, timestamps, "queue timestampValidBits and physical-device timestampPeriod were queried"),
        feature(FeatureId::DebugLabels, debug_labels, "VK_EXT_debug_utils enabled on the Vulkan instance"),
        feature(FeatureId::NativeBackendAccess, false, "public typed native-device lease is not implemented in Increment 2"),
        feature(FeatureId::ExternalMemoryInterop, false, "external-memory interop is outside the Increment 2 adapter scope")
    };
    const auto feature_name = [](FeatureId id) -> const char* {
        switch (id) {
        case FeatureId::Rasterization: return "rasterization";
        case FeatureId::DepthStencil: return "depth_stencil";
        case FeatureId::TextureSampling: return "texture_sampling";
        case FeatureId::TextureArrays: return "texture_arrays";
        case FeatureId::InstancedDrawing: return "instanced_drawing";
        case FeatureId::IndependentBlend: return "independent_blend";
        case FeatureId::SamplerAnisotropy: return "sampler_anisotropy";
        case FeatureId::ComputeCommands: return "compute_commands";
        case FeatureId::StorageBuffers: return "storage_buffers";
        case FeatureId::StorageImages: return "storage_images";
        case FeatureId::IndirectDrawing: return "indirect_drawing";
        case FeatureId::AsyncTransfer: return "async_transfer";
        case FeatureId::ExplicitSwapchain: return "explicit_swapchain";
        case FeatureId::TimestampQueries: return "timestamp_queries";
        case FeatureId::DebugLabels: return "debug_labels";
        case FeatureId::NativeBackendAccess: return "native_backend_access";
        case FeatureId::ExternalMemoryInterop: return "external_memory_interop";
        }
        return "unknown";
    };
    device.report.features.clear();
    for (const auto& item : features) {
        const char* level = "unsupported";
        if (item.level == FeatureSupportLevel::Supported) level = "supported";
        else if (item.level == FeatureSupportLevel::Conditional) level = "conditional";
        device.report.features.push_back(
            {feature_name(item.feature), item.supported(), false, false, item.explanation, level});
    }
}

} // namespace

struct VulkanBackend::Impl {
    VulkanBackendOptions options;
    std::shared_ptr<VulkanBackendState> state{std::make_shared<VulkanBackendState>()};
    std::vector<std::shared_ptr<VulkanPhysicalDevice>> physical_devices;
    VulkanSurfaceProvider* surface_provider{}; // non-owning; caller keeps IPlatformSurface alive through backend calls
    std::string selection_rationale;
    std::optional<std::size_t> selected_index;

    RhiResult<void> initialize_instance() {
        auto enumerate_version = reinterpret_cast<PFN_vkEnumerateInstanceVersion>(
            vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceVersion"));
        if (!enumerate_version) return RhiResult<void>::failure(make_error(RhiErrorCode::UnsupportedFeature,
            "vkEnumerateInstanceVersion", "Vulkan loader does not expose Vulkan 1.1 instance version enumeration"));
        VkResult vk = enumerate_version(&state->loader_api);
        if (vk != VK_SUCCESS) return RhiResult<void>::failure(make_error(RhiErrorCode::BackendFailure,
            "vkEnumerateInstanceVersion", vk_result_string(vk), vk));
        if (VK_VERSION_MAJOR(state->loader_api) < 1 ||
            (VK_VERSION_MAJOR(state->loader_api) == 1 && VK_VERSION_MINOR(state->loader_api) < 1)) {
            return RhiResult<void>::failure(make_error(RhiErrorCode::UnsupportedFeature,
                "VulkanBackend::initialize", "Vulkan 1.1 runtime loader is required"));
        }
        state->report.loader_api_version = api_version_string(state->loader_api);
        state->report.instance_api_version_requested = "1.1.0";
        state->report.engine_version = mengine::version_string();
        state->report.build_identity = MENGINE_BUILD_IDENTITY;
        state->report.generated_at_utc = current_utc();
        state->report.run_id = state->report.generated_at_utc;
        state->report.selection_preference = preference_name(options.gpu_preference);
        state->report.selection_uuid_request = options.preferred_device_uuid;
        if (options.surface) {
            if (!options.surface->supports_backend(BackendId::Vulkan)) {
                return RhiResult<void>::failure(make_error(RhiErrorCode::PlatformFailure,
                    "VulkanBackend::initialize", "platform surface does not support Vulkan"));
            }
            auto* provider = dynamic_cast<VulkanSurfaceProvider*>(options.surface);
            if (!provider) return RhiResult<void>::failure(make_error(RhiErrorCode::PlatformFailure,
                "VulkanBackend::initialize", "platform surface does not provide the internal SDL/Vulkan bridge"));
            surface_provider = provider;
            state->report.surface_available = true;
            state->report.surface_platform = std::string(options.surface->platform_id());
        }

        std::vector<std::string> required_extensions;
        if (surface_provider) {
            std::string error;
            if (!surface_provider->vulkan_instance_extensions(required_extensions, error)) {
                return RhiResult<void>::failure(make_error(RhiErrorCode::PlatformFailure,
                    "VulkanSurfaceProvider::vulkan_instance_extensions", std::move(error)));
            }
        }
        std::sort(required_extensions.begin(), required_extensions.end());
        required_extensions.erase(std::unique(required_extensions.begin(), required_extensions.end()), required_extensions.end());

        std::uint32_t extension_count = 0;
        vk = vkEnumerateInstanceExtensionProperties(nullptr, &extension_count, nullptr);
        if (vk != VK_SUCCESS) return RhiResult<void>::failure(make_error(RhiErrorCode::BackendFailure,
            "vkEnumerateInstanceExtensionProperties(count)", vk_result_string(vk), vk));
        std::vector<VkExtensionProperties> extension_properties(extension_count);
        vk = vkEnumerateInstanceExtensionProperties(nullptr, &extension_count, extension_properties.data());
        if (vk != VK_SUCCESS) return RhiResult<void>::failure(make_error(RhiErrorCode::BackendFailure,
            "vkEnumerateInstanceExtensionProperties(list)", vk_result_string(vk), vk));
        for (const auto& extension : extension_properties) state->report.instance_extensions_available.emplace_back(extension.extensionName);
        std::sort(state->report.instance_extensions_available.begin(), state->report.instance_extensions_available.end());
        for (const auto& required : required_extensions) {
            if (!contains_name(extension_properties, required.c_str())) {
                return RhiResult<void>::failure(make_error(RhiErrorCode::UnsupportedFeature,
                    "VulkanBackend::initialize", "SDL-required instance extension is unavailable: " + required));
            }
        }

        std::uint32_t layer_count = 0;
        vk = vkEnumerateInstanceLayerProperties(&layer_count, nullptr);
        if (vk != VK_SUCCESS) return RhiResult<void>::failure(make_error(RhiErrorCode::BackendFailure,
            "vkEnumerateInstanceLayerProperties(count)", vk_result_string(vk), vk));
        std::vector<VkLayerProperties> layers(layer_count);
        vk = vkEnumerateInstanceLayerProperties(&layer_count, layers.data());
        if (vk != VK_SUCCESS) return RhiResult<void>::failure(make_error(RhiErrorCode::BackendFailure,
            "vkEnumerateInstanceLayerProperties(list)", vk_result_string(vk), vk));
        for (const auto& layer : layers) {
            state->report.validation_layers_available.push_back({layer.layerName, layer.specVersion,
                layer.implementationVersion, layer.description});
        }
        std::sort(state->report.validation_layers_available.begin(), state->report.validation_layers_available.end(),
            [](const auto& a, const auto& b) { return a.name < b.name; });

        const bool validation_layer = contains_layer(layers, "VK_LAYER_KHRONOS_validation");
        const bool debug_utils = contains_name(extension_properties, VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        if (options.validation == ValidationMode::Required && (!validation_layer || !debug_utils)) {
            return RhiResult<void>::failure(make_error(RhiErrorCode::UnsupportedFeature,
                "VulkanBackend::initialize", "required validation layer/debug-utils extension is unavailable"));
        }
        state->validation_enabled = options.validation != ValidationMode::Off && validation_layer && debug_utils;
        state->report.validation_enabled = state->validation_enabled;
        if (state->validation_enabled) {
            state->report.validation_status = "enabled";
            state->report.validation_layers_enabled.emplace_back("VK_LAYER_KHRONOS_validation");
        } else if (options.validation == ValidationMode::Off) {
            state->report.validation_status = "disabled_by_request";
        } else {
            state->report.validation_status = "unavailable_continued_without_validation";
        }

        std::vector<const char*> extension_names;
        extension_names.reserve(required_extensions.size() + 1);
        for (const auto& name : required_extensions) extension_names.push_back(name.c_str());
        if (state->validation_enabled && std::find(required_extensions.begin(), required_extensions.end(), VK_EXT_DEBUG_UTILS_EXTENSION_NAME) == required_extensions.end()) {
            extension_names.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
            state->report.instance_extensions_enabled.emplace_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        }
        for (const auto& name : required_extensions) state->report.instance_extensions_enabled.push_back(name);
        std::sort(state->report.instance_extensions_enabled.begin(), state->report.instance_extensions_enabled.end());

        const char* validation_name = "VK_LAYER_KHRONOS_validation";
        VkApplicationInfo app{};
        app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        app.pApplicationName = "MEngine GPU Capability Report";
        app.applicationVersion = VK_MAKE_VERSION(0, 2, 0);
        app.pEngineName = "MEngine";
        app.engineVersion = VK_MAKE_VERSION(0, 1, 0);
        app.apiVersion = VK_API_VERSION_1_1;
        VkDebugUtilsMessengerCreateInfoEXT debug_info{};
        debug_info.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        debug_info.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
        debug_info.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
        debug_info.pfnUserCallback = validation_callback;
        VkInstanceCreateInfo create{};
        create.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        create.pApplicationInfo = &app;
        create.enabledExtensionCount = static_cast<std::uint32_t>(extension_names.size());
        create.ppEnabledExtensionNames = extension_names.data();
        create.enabledLayerCount = state->validation_enabled ? 1u : 0u;
        create.ppEnabledLayerNames = state->validation_enabled ? &validation_name : nullptr;
        create.pNext = state->validation_enabled ? &debug_info : nullptr;
        vk = vkCreateInstance(&create, nullptr, &state->instance);
        if (vk != VK_SUCCESS) return RhiResult<void>::failure(make_error(RhiErrorCode::BackendFailure,
            "vkCreateInstance", vk_result_string(vk), vk));

        if (state->validation_enabled) {
            auto create_messenger = reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(
                vkGetInstanceProcAddr(state->instance, "vkCreateDebugUtilsMessengerEXT"));
            state->destroy_debug_messenger = reinterpret_cast<PFN_vkDestroyDebugUtilsMessengerEXT>(
                vkGetInstanceProcAddr(state->instance, "vkDestroyDebugUtilsMessengerEXT"));
            if (!create_messenger || !state->destroy_debug_messenger) {
                return RhiResult<void>::failure(make_error(RhiErrorCode::BackendFailure,
                    "vkGetInstanceProcAddr", "debug-utils entry points unavailable after enabling extension"));
            }
            vk = create_messenger(state->instance, &debug_info, nullptr, &state->debug_messenger);
            if (vk != VK_SUCCESS) return RhiResult<void>::failure(make_error(RhiErrorCode::BackendFailure,
                "vkCreateDebugUtilsMessengerEXT", vk_result_string(vk), vk));
        }
        if (surface_provider) {
            std::string error;
            if (!surface_provider->create_vulkan_surface(state->instance, state->surface, error)) {
                return RhiResult<void>::failure(make_error(RhiErrorCode::PlatformFailure,
                    "SDL_Vulkan_CreateSurface", std::move(error)));
            }
            state->has_surface = state->surface != VK_NULL_HANDLE;
        }
        return RhiResult<void>::success();
    }

    RhiResult<std::shared_ptr<VulkanPhysicalDevice>> inspect(VkPhysicalDevice handle) {
        auto device = std::make_shared<VulkanPhysicalDevice>();
        device->state = state;
        device->handle = handle;
        vkGetPhysicalDeviceProperties(handle, &device->properties);
        vkGetPhysicalDeviceMemoryProperties(handle, &device->memory_properties);
        vkGetPhysicalDeviceFeatures(handle, &device->features);

        std::uint32_t extension_count = 0;
        VkResult vk = vkEnumerateDeviceExtensionProperties(handle, nullptr, &extension_count, nullptr);
        if (vk != VK_SUCCESS) return RhiResult<std::shared_ptr<VulkanPhysicalDevice>>::failure(make_error(
            RhiErrorCode::BackendFailure, "vkEnumerateDeviceExtensionProperties(count)", vk_result_string(vk), vk));
        device->extension_properties.resize(extension_count);
        vk = vkEnumerateDeviceExtensionProperties(handle, nullptr, &extension_count, device->extension_properties.data());
        if (vk != VK_SUCCESS) return RhiResult<std::shared_ptr<VulkanPhysicalDevice>>::failure(make_error(
            RhiErrorCode::BackendFailure, "vkEnumerateDeviceExtensionProperties(list)", vk_result_string(vk), vk));
        for (const auto& extension : device->extension_properties) device->extension_names.emplace_back(extension.extensionName);
        std::sort(device->extension_names.begin(), device->extension_names.end());

        VkPhysicalDeviceDriverProperties driver{};
        driver.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES;
        VkPhysicalDeviceIDProperties id{};
        id.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES;
        const bool driver_properties = contains_name(device->extension_properties, VK_KHR_DRIVER_PROPERTIES_EXTENSION_NAME) ||
            VK_VERSION_MAJOR(device->properties.apiVersion) > 1 ||
            (VK_VERSION_MAJOR(device->properties.apiVersion) == 1 && VK_VERSION_MINOR(device->properties.apiVersion) >= 2);
        id.pNext = driver_properties ? &driver : nullptr;
        VkPhysicalDeviceProperties2 properties2{};
        properties2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
        properties2.pNext = &id;
        vkGetPhysicalDeviceProperties2(handle, &properties2);
        device->id_properties = id;
        device->id_properties.pNext = nullptr;
        if (driver_properties) {
            device->driver_properties = driver;
            device->driver_properties.pNext = nullptr;
            device->driver_properties_available = true;
        }

        std::uint32_t family_count = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(handle, &family_count, nullptr);
        std::vector<VkQueueFamilyProperties> native_families(family_count);
        vkGetPhysicalDeviceQueueFamilyProperties(handle, &family_count, native_families.data());
        std::vector<QueueFamilyCandidate> queue_candidates;
        queue_candidates.reserve(family_count);
        device->queue_families.reserve(family_count);
        for (std::uint32_t i = 0; i < family_count; ++i) {
            const auto& q = native_families[i];
            VkBool32 present = VK_FALSE;
            if (state->has_surface && q.queueCount > 0) {
                vk = vkGetPhysicalDeviceSurfaceSupportKHR(handle, i, state->surface, &present);
                if (vk != VK_SUCCESS) return RhiResult<std::shared_ptr<VulkanPhysicalDevice>>::failure(make_error(
                    RhiErrorCode::BackendFailure, "vkGetPhysicalDeviceSurfaceSupportKHR", vk_result_string(vk), vk));
            }
            const bool graphics = (q.queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0;
            const bool compute = (q.queueFlags & VK_QUEUE_COMPUTE_BIT) != 0;
            // Vulkan graphics/compute queues support transfer operations even if
            // a driver does not redundantly set VK_QUEUE_TRANSFER_BIT.
            const bool transfer = (q.queueFlags & VK_QUEUE_TRANSFER_BIT) != 0 || graphics || compute;
            const bool sparse = (q.queueFlags & VK_QUEUE_SPARSE_BINDING_BIT) != 0;
            device->queue_families.push_back({q, present == VK_TRUE});
            queue_candidates.push_back({i, q.queueCount, graphics, compute, transfer, present == VK_TRUE, q.timestampValidBits});
            CapabilityQueueFamily report_queue;
            report_queue.index = i;
            report_queue.queue_count = q.queueCount;
            report_queue.graphics = graphics;
            report_queue.compute = compute;
            report_queue.transfer = transfer;
            report_queue.sparse_binding = sparse;
            report_queue.presentation = present == VK_TRUE;
            report_queue.timestamp_valid_bits = q.timestampValidBits;
            report_queue.timestamp_period_nanoseconds = q.timestampValidBits ? device->properties.limits.timestampPeriod : 0.0;
            device->report.queue_families.push_back(report_queue);
        }
        device->queues = mengine::graphics::select_queue_families(queue_candidates);
        // Queue-family indices are Vulkan-native identifiers and stay in the
        // backend-private capability report. The portable QueueDescription
        // vector describes logical queues, which do not exist until
        // vkCreateDevice succeeds and the backend assigns engine-owned IDs.
        device->description_data.capabilities.queues.clear();

        if (state->has_surface) {
            vk = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(handle, state->surface, &device->surface_capabilities);
            if (vk != VK_SUCCESS) return RhiResult<std::shared_ptr<VulkanPhysicalDevice>>::failure(make_error(
                RhiErrorCode::BackendFailure, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR", vk_result_string(vk), vk));
            std::uint32_t count = 0;
            vk = vkGetPhysicalDeviceSurfaceFormatsKHR(handle, state->surface, &count, nullptr);
            if (vk != VK_SUCCESS) return RhiResult<std::shared_ptr<VulkanPhysicalDevice>>::failure(make_error(
                RhiErrorCode::BackendFailure, "vkGetPhysicalDeviceSurfaceFormatsKHR(count)", vk_result_string(vk), vk));
            device->surface_formats.resize(count);
            if (count) {
                vk = vkGetPhysicalDeviceSurfaceFormatsKHR(handle, state->surface, &count, device->surface_formats.data());
                if (vk != VK_SUCCESS) return RhiResult<std::shared_ptr<VulkanPhysicalDevice>>::failure(make_error(
                    RhiErrorCode::BackendFailure, "vkGetPhysicalDeviceSurfaceFormatsKHR(list)", vk_result_string(vk), vk));
            }
            count = 0;
            vk = vkGetPhysicalDeviceSurfacePresentModesKHR(handle, state->surface, &count, nullptr);
            if (vk != VK_SUCCESS) return RhiResult<std::shared_ptr<VulkanPhysicalDevice>>::failure(make_error(
                RhiErrorCode::BackendFailure, "vkGetPhysicalDeviceSurfacePresentModesKHR(count)", vk_result_string(vk), vk));
            device->present_modes.resize(count);
            if (count) {
                vk = vkGetPhysicalDeviceSurfacePresentModesKHR(handle, state->surface, &count, device->present_modes.data());
                if (vk != VK_SUCCESS) return RhiResult<std::shared_ptr<VulkanPhysicalDevice>>::failure(make_error(
                    RhiErrorCode::BackendFailure, "vkGetPhysicalDeviceSurfacePresentModesKHR(list)", vk_result_string(vk), vk));
            }
        }

        auto& identity = device->description_data.identity;
        identity.backend = BackendId::Vulkan;
        identity.name = device->properties.deviceName;
        identity.vendor_id = device->properties.vendorID;
        identity.device_id = device->properties.deviceID;
        switch (device->properties.deviceType) {
        case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU: identity.type = PhysicalDeviceType::Integrated; break;
        case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU: identity.type = PhysicalDeviceType::Discrete; break;
        case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU: identity.type = PhysicalDeviceType::Virtual; break;
        case VK_PHYSICAL_DEVICE_TYPE_CPU: identity.type = PhysicalDeviceType::Cpu; break;
        default: identity.type = PhysicalDeviceType::Other; break;
        }
        if (std::any_of(std::begin(device->id_properties.deviceUUID), std::end(device->id_properties.deviceUUID),
                        [](std::uint8_t value) { return value != 0; })) {
            identity.uuid.available = true;
            std::copy(std::begin(device->id_properties.deviceUUID), std::end(device->id_properties.deviceUUID), identity.uuid.bytes.begin());
        }
        identity.api_version = api_version(device->properties.apiVersion);
        identity.driver_version = driver_version_string(device->properties.driverVersion);
        if (device->driver_properties_available) {
            identity.driver_name = device->driver_properties.driverName;
            identity.driver_information = device->driver_properties.driverInfo;
        }
        device->selection_candidate.name = identity.name;
        device->selection_candidate.vendor_id = identity.vendor_id;
        device->selection_candidate.device_id = identity.device_id;
        device->selection_candidate.kind = gpu_kind(device->properties.deviceType);
        device->selection_candidate.api_version = device->properties.apiVersion;
        device->selection_candidate.device_uuid = identity.uuid.available ? uuid_hex(identity.uuid.bytes.data(), identity.uuid.bytes.size()) : std::string{};
        device->selection_candidate.driver_name = identity.driver_name;
        device->selection_candidate.driver_info = identity.driver_information;
        device->selection_candidate.presentation_required = state->has_surface;
        device->selection_candidate.has_swapchain_extension = contains_name(device->extension_properties, VK_KHR_SWAPCHAIN_EXTENSION_NAME);
        device->selection_candidate.has_surface_formats = !device->surface_formats.empty();
        device->selection_candidate.has_present_modes = !device->present_modes.empty();
        device->selection_candidate.supports_color_attachment = state->has_surface &&
            (device->surface_capabilities.supportedUsageFlags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) != 0;
        device->selection_candidate.has_graphics_queue = device->queues.graphics_family.has_value();
        device->selection_candidate.has_presentation_queue = device->queues.presentation_family.has_value();
        device->selection_candidate.has_graphics_and_presentation_queue = device->queues.graphics_and_presentation_alias;
        device->selection_candidate.max_image_dimension_2d = device->properties.limits.maxImageDimension2D;

        device->description_data.capabilities.profile = {BackendId::Vulkan, identity.api_version, "spirv-vulkan1.1"};
        device->description_data.capabilities.capability_source = "runtime Vulkan queries";
        device->description_data.capabilities.supports_separate_graphics_and_present =
            device->queues.graphics_family && device->queues.presentation_family &&
            device->queues.graphics_family != device->queues.presentation_family;
        device->description_data.capabilities.supports_independent_queue_submission = false;
        populate_limits(*device);
        populate_formats(*device);
        populate_features(*device);
        device->report.name = identity.name;
        device->report.vendor_id = identity.vendor_id;
        device->report.device_id = identity.device_id;
        device->report.device_type = device_type_name(device->properties.deviceType);
        device->report.device_uuid = device->selection_candidate.device_uuid;
        device->report.driver_version = device->properties.driverVersion;
        device->report.driver_version_text = identity.driver_version;
        device->report.driver_name = identity.driver_name;
        device->report.driver_information = identity.driver_information;
        device->report.api_version = api_version_string(device->properties.apiVersion);
        device->report.supported_extensions = device->extension_names;
        populate_memory(*device);
        device->report.surface = make_surface_report(*device);
        return RhiResult<std::shared_ptr<VulkanPhysicalDevice>>::success(std::move(device));
    }

    RhiResult<void> enumerate() {
        std::uint32_t count = 0;
        VkResult vk = vkEnumeratePhysicalDevices(state->instance, &count, nullptr);
        if (vk != VK_SUCCESS) return RhiResult<void>::failure(make_error(RhiErrorCode::BackendFailure,
            "vkEnumeratePhysicalDevices(count)", vk_result_string(vk), vk));
        if (count == 0) {
            state->report.inspection_failures.emplace_back("Vulkan loader reported no physical devices");
            return RhiResult<void>::success();
        }
        std::vector<VkPhysicalDevice> handles(count);
        vk = vkEnumeratePhysicalDevices(state->instance, &count, handles.data());
        if (vk != VK_SUCCESS) return RhiResult<void>::failure(make_error(RhiErrorCode::BackendFailure,
            "vkEnumeratePhysicalDevices(list)", vk_result_string(vk), vk));
        for (VkPhysicalDevice handle : handles) {
            auto inspected = inspect(handle);
            if (!inspected) {
                state->report.inspection_failures.push_back(inspected.error().message);
                continue;
            }
            physical_devices.push_back(std::move(inspected).value());
        }
        std::sort(physical_devices.begin(), physical_devices.end(), [](const auto& a, const auto& b) {
            const auto& x = a->description_data.identity;
            const auto& y = b->description_data.identity;
            if (x.vendor_id != y.vendor_id) return x.vendor_id < y.vendor_id;
            if (x.device_id != y.device_id) return x.device_id < y.device_id;
            if (x.name != y.name) return x.name < y.name;
            return x.uuid.bytes < y.uuid.bytes;
        });
        state->report.devices.clear();
        for (const auto& device : physical_devices) {
            device->report.rejection_reasons = rejection_reasons(device->selection_candidate, state->has_surface);
            device->report.compatible = device->report.rejection_reasons.empty();
            state->report.devices.push_back(device->report);
        }
        return RhiResult<void>::success();
    }
};

VulkanBackend::VulkanBackend(std::unique_ptr<Impl> impl) : impl_(std::move(impl)) {}
VulkanBackend::~VulkanBackend() = default;

RhiResult<std::unique_ptr<VulkanBackend>> VulkanBackend::create(const VulkanBackendOptions& options) {
    auto backend = std::unique_ptr<VulkanBackend>(new VulkanBackend(std::make_unique<Impl>()));
    backend->impl_->options = options;
    auto initialized = backend->initialize(options);
    if (!initialized) return RhiResult<std::unique_ptr<VulkanBackend>>::failure(initialized.error());
    return RhiResult<std::unique_ptr<VulkanBackend>>::success(std::move(backend));
}

RhiResult<void> VulkanBackend::initialize(const VulkanBackendOptions&) {
    auto instance = impl_->initialize_instance();
    if (!instance) return instance;
    return impl_->enumerate();
}

BackendId VulkanBackend::backend() const noexcept { return BackendId::Vulkan; }

RhiResult<std::vector<std::shared_ptr<IPhysicalDevice>>> VulkanBackend::enumerate_physical_devices() {
    std::vector<std::shared_ptr<IPhysicalDevice>> result;
    result.reserve(impl_->physical_devices.size());
    for (const auto& item : impl_->physical_devices) result.push_back(item);
    return RhiResult<std::vector<std::shared_ptr<IPhysicalDevice>>>::success(std::move(result));
}

RhiResult<std::shared_ptr<IPhysicalDevice>> VulkanBackend::select_preferred_device(const DeviceRequest& request) {
    GpuSelectionOptions options;
    switch (request.preference) {
    case DevicePreference::PreferIntegrated: options.preference = GpuPreference::PreferIntegrated; break;
    case DevicePreference::PreferDiscrete: options.preference = GpuPreference::PreferDiscrete; break;
    case DevicePreference::PreferSoftware: options.preference = GpuPreference::PreferSoftware; break;
    case DevicePreference::Automatic: options.preference = impl_->options.gpu_preference; break;
    }
    if (request.required_uuid && request.required_uuid->available) {
        options.preferred_device_uuid = uuid_hex(request.required_uuid->bytes.data(), request.required_uuid->bytes.size());
    } else {
        options.preferred_device_uuid = impl_->options.preferred_device_uuid;
    }

    // Apply the complete portable DeviceRequest before ranking. A device that
    // lacks a required feature must not win the ranking and prevent a lower-
    // ranked compatible device from being considered.
    std::vector<PhysicalDeviceCandidate> eligible_candidates;
    std::vector<std::size_t> original_indices;
    eligible_candidates.reserve(impl_->physical_devices.size());
    original_indices.reserve(impl_->physical_devices.size());
    for (std::size_t i = 0; i < impl_->physical_devices.size(); ++i) {
        const auto& physical = impl_->physical_devices[i];
        auto reasons = rejection_reasons(physical->selection_candidate, impl_->state->has_surface);
        const auto evaluation = evaluate_device_request(physical->description_data, request);
        // DeviceRejection is intentionally a normalized, blocking rejection
        // record (device_name + reason). evaluate_device_request() only emits
        // records for hard failures: backend/API/UUID mismatches and missing
        // Required features. Preferred/Optional feature gaps are retained in
        // feature_validation.unavailable_preferences and must not reject a GPU.
        for (const auto& rejection : evaluation.rejections) {
            if (std::find(reasons.begin(), reasons.end(), rejection.reason) == reasons.end()) {
                reasons.push_back(rejection.reason);
            }
        }
        for (auto& feature_report : physical->report.features) {
            const auto requested = std::find_if(request.features.begin(), request.features.end(), [&](const auto& item) {
                return item.feature == feature_from_name(feature_report.name);
            });
            feature_report.requested = requested != request.features.end();
            if (requested != request.features.end() && !feature_report.supported) {
                feature_report.explanation += "; requested priority=";
                switch (requested->priority) {
                case RequirementPriority::Required: feature_report.explanation += "required"; break;
                case RequirementPriority::Preferred: feature_report.explanation += "preferred"; break;
                case RequirementPriority::Optional: feature_report.explanation += "optional"; break;
                }
            }
        }
        physical->report.rejection_reasons = reasons;
        physical->report.compatible = reasons.empty() && gpu_candidate_compatible(physical->selection_candidate);
        if (physical->report.compatible) {
            auto candidate = physical->selection_candidate;
            for (const auto& feature_request : request.features) {
                if (feature_request.priority != RequirementPriority::Preferred) continue;
                const auto* support = physical->description_data.capabilities.find_feature(feature_request.feature);
                if (support && support->supported()) ++candidate.preferred_feature_score;
            }
            eligible_candidates.push_back(std::move(candidate));
            original_indices.push_back(i);
        }
    }

    const auto selected = graphics::select_gpu_device(eligible_candidates, options);
    if (!selected || selected->candidate_index >= original_indices.size()) {
        impl_->selection_rationale = options.preferred_device_uuid.empty()
            ? "no enumerated device satisfies the Vulkan 1.1, queue, surface and requested-feature requirements"
            : "requested UUID is absent or incompatible with the Vulkan 1.1, surface or feature requirements: " + options.preferred_device_uuid;
        impl_->state->report.selection_rationale = impl_->selection_rationale;
        impl_->state->report.selected_device_index.reset();
        for (std::size_t i = 0; i < impl_->state->report.devices.size(); ++i) {
            impl_->state->report.devices[i] = impl_->physical_devices[i]->report;
            impl_->state->report.devices[i].selected = false;
        }
        return RhiResult<std::shared_ptr<IPhysicalDevice>>::failure(make_error(
            RhiErrorCode::UnsupportedFeature, "select_preferred_device", impl_->selection_rationale));
    }

    const std::size_t selected_index = original_indices[selected->candidate_index];
    impl_->selected_index = selected_index;
    impl_->selection_rationale = selected->decision;
    if (eligible_candidates[selected->candidate_index].preferred_feature_score > 0) {
        impl_->selection_rationale += "; selected device satisfies " +
            std::to_string(eligible_candidates[selected->candidate_index].preferred_feature_score) +
            " preferred feature requirement(s)";
    }
    if (!impl_->state->has_surface) {
        impl_->selection_rationale += "; graphics-only selection (presentation compatibility was not queried because no surface was supplied)";
    }
    impl_->state->report.selected_device_index = selected_index;
    impl_->state->report.selection_rationale = impl_->selection_rationale;
    for (std::size_t i = 0; i < impl_->physical_devices.size(); ++i) {
        impl_->state->report.devices[i] = impl_->physical_devices[i]->report;
        impl_->state->report.devices[i].selected = i == selected_index;
    }
    return RhiResult<std::shared_ptr<IPhysicalDevice>>::success(impl_->physical_devices[selected_index]);
}

RhiResult<std::unique_ptr<IRenderDevice>> VulkanBackend::create_device(
    const IPhysicalDevice& physical_device, const DeviceRequest& request) {
    auto* native = dynamic_cast<const VulkanPhysicalDevice*>(&physical_device);
    if (!native || native->state.get() != impl_->state.get()) {
        return RhiResult<std::unique_ptr<IRenderDevice>>::failure(make_error(
            RhiErrorCode::InvalidArgument, "VulkanBackend::create_device", "physical device does not belong to this Vulkan backend instance"));
    }
    if (!native->description_data.identity.api_version.at_least({1, 1, 0})) {
        return RhiResult<std::unique_ptr<IRenderDevice>>::failure(make_error(
            RhiErrorCode::UnsupportedFeature, "VulkanBackend::create_device", "Vulkan 1.1 is the mandatory runtime baseline"));
    }
    const auto evaluation = evaluate_device_request(native->description_data, request);
    if (!evaluation.accepted) {
        std::ostringstream reason;
        for (std::size_t i = 0; i < evaluation.rejections.size(); ++i) {
            if (i) reason << "; ";
            reason << evaluation.rejections[i].reason;
        }
        return RhiResult<std::unique_ptr<IRenderDevice>>::failure(make_error(
            RhiErrorCode::UnsupportedFeature, "VulkanBackend::create_device", reason.str()));
    }
    if (!native->queues.graphics_family) {
        return RhiResult<std::unique_ptr<IRenderDevice>>::failure(make_error(
            RhiErrorCode::UnsupportedFeature, "VulkanBackend::create_device", "no graphics queue family"));
    }
    if (impl_->state->has_surface && (!native->queues.presentation_family ||
        !native->selection_candidate.has_swapchain_extension)) {
        return RhiResult<std::unique_ptr<IRenderDevice>>::failure(make_error(
            RhiErrorCode::UnsupportedFeature, "VulkanBackend::create_device", "surface requires VK_KHR_swapchain and a compatible presentation queue"));
    }

    std::vector<std::uint32_t> requested_families;
    const auto add_family = [&requested_families](const std::optional<std::uint32_t>& value) {
        if (value && std::find(requested_families.begin(), requested_families.end(), *value) == requested_families.end()) {
            requested_families.push_back(*value);
        }
    };
    add_family(native->queues.graphics_family);
    add_family(native->queues.presentation_family);
    add_family(native->queues.compute_family);
    add_family(native->queues.transfer_family);
    std::sort(requested_families.begin(), requested_families.end());

    constexpr float queue_priority = 1.0F;
    std::vector<VkDeviceQueueCreateInfo> queue_create_infos;
    queue_create_infos.reserve(requested_families.size());
    for (const std::uint32_t family : requested_families) {
        VkDeviceQueueCreateInfo queue{};
        queue.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queue.queueFamilyIndex = family;
        queue.queueCount = 1;
        queue.pQueuePriorities = &queue_priority;
        queue_create_infos.push_back(queue);
    }
    VkPhysicalDeviceFeatures enabled_features{};
    const auto is_requested = [&request](FeatureId id) {
        return std::any_of(request.features.begin(), request.features.end(), [id](const FeatureRequirement& item) { return item.feature == id; });
    };
    const auto support = [&native](FeatureId id) -> const FeatureSupport* { return native->description_data.capabilities.find_feature(id); };
    if (is_requested(FeatureId::SamplerAnisotropy) && support(FeatureId::SamplerAnisotropy) && support(FeatureId::SamplerAnisotropy)->supported()) enabled_features.samplerAnisotropy = VK_TRUE;
    if (is_requested(FeatureId::IndependentBlend) && support(FeatureId::IndependentBlend) && support(FeatureId::IndependentBlend)->supported()) enabled_features.independentBlend = VK_TRUE;

    std::vector<const char*> device_extensions;
    if (impl_->state->has_surface) device_extensions.push_back(VK_KHR_SWAPCHAIN_EXTENSION_NAME);
    VkDeviceCreateInfo create{};
    create.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    create.queueCreateInfoCount = static_cast<std::uint32_t>(queue_create_infos.size());
    create.pQueueCreateInfos = queue_create_infos.data();
    create.enabledExtensionCount = static_cast<std::uint32_t>(device_extensions.size());
    create.ppEnabledExtensionNames = device_extensions.data();
    create.pEnabledFeatures = &enabled_features;
    VkDevice device = VK_NULL_HANDLE;
    const VkResult vk = vkCreateDevice(native->handle, &create, nullptr, &device);
    if (vk != VK_SUCCESS) {
        impl_->state->report.logical_device_creation_status = "failed";
        impl_->state->report.logical_device_creation_error = vk_result_string(vk);
        return RhiResult<std::unique_ptr<IRenderDevice>>::failure(make_error(
            vk == VK_ERROR_DEVICE_LOST ? RhiErrorCode::DeviceLost : RhiErrorCode::BackendFailure,
            "vkCreateDevice", vk_result_string(vk), vk));
    }

    std::vector<VulkanLogicalQueue> logical_queues;
    std::vector<QueueDescription> queue_descriptions;
    for (const auto family_index : requested_families) {
        VkQueue queue = VK_NULL_HANDLE;
        vkGetDeviceQueue(device, family_index, 0, &queue);
        if (queue == VK_NULL_HANDLE) {
            vkDestroyDevice(device, nullptr);
            return RhiResult<std::unique_ptr<IRenderDevice>>::failure(make_error(
                RhiErrorCode::BackendFailure, "vkGetDeviceQueue", "Vulkan returned a null queue handle for a created queue family"));
        }
        const auto& family = native->queue_families[family_index];
        QueueCapability capabilities = QueueCapability::None;
        if ((family.native.queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0) capabilities = capabilities | QueueCapability::Graphics;
        if ((family.native.queueFlags & VK_QUEUE_COMPUTE_BIT) != 0) capabilities = capabilities | QueueCapability::Compute;
        if ((family.native.queueFlags & VK_QUEUE_TRANSFER_BIT) != 0 ||
            (family.native.queueFlags & (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT)) != 0)
            capabilities = capabilities | QueueCapability::Transfer;
        if (family.presentation) capabilities = capabilities | QueueCapability::Presentation;
        if (family.native.timestampValidBits > 0) capabilities = capabilities | QueueCapability::TimestampQueries;
        const std::uint32_t logical_id = static_cast<std::uint32_t>(logical_queues.size());
        logical_queues.push_back({logical_id, family_index, queue});
        queue_descriptions.push_back({logical_id, capabilities, logical_queues.size() > 1,
            family.native.timestampValidBits, family.native.timestampValidBits ? native->properties.limits.timestampPeriod : 0.0});
    }

    if (queue_descriptions.size() > 1) {
        for (auto& queue_description : queue_descriptions) queue_description.independently_ordered = true;
    }

    PhysicalDeviceDescription enabled_description = native->description_data;
    enabled_description.capabilities.queues = queue_descriptions;
    enabled_description.capabilities.supports_independent_queue_submission = queue_descriptions.size() > 1;
    for (auto& item : enabled_description.capabilities.features) {
        item.enabled = false;
        switch (item.feature) {
        case FeatureId::Rasterization:
        case FeatureId::DepthStencil:
        case FeatureId::TextureSampling:
        case FeatureId::TextureArrays:
        case FeatureId::InstancedDrawing:
        case FeatureId::StorageBuffers:
        case FeatureId::IndirectDrawing:
            item.enabled = item.supported(); break; // Vulkan 1.1 core semantics; no feature bit to toggle.
        case FeatureId::ComputeCommands:
            item.enabled = false; break; // Queue support is reported; command execution is not exposed until Increment 5.
        case FeatureId::StorageImages: item.enabled = item.supported(); break;
        case FeatureId::SamplerAnisotropy: item.enabled = enabled_features.samplerAnisotropy == VK_TRUE; break;
        case FeatureId::IndependentBlend: item.enabled = enabled_features.independentBlend == VK_TRUE; break;
        case FeatureId::ExplicitSwapchain: item.enabled = impl_->state->has_surface; break;
        case FeatureId::DebugLabels: item.enabled = impl_->state->validation_enabled; break;
        default: break;
        }
    }
    auto owner_it = std::find_if(impl_->physical_devices.begin(), impl_->physical_devices.end(),
        [native](const auto& item) { return item.get() == native; });
    if (owner_it == impl_->physical_devices.end()) {
        vkDestroyDevice(device, nullptr);
        return RhiResult<std::unique_ptr<IRenderDevice>>::failure(make_error(
            RhiErrorCode::InvalidArgument, "VulkanBackend::create_device", "physical-device owner was not found"));
    }
    auto owned_physical = *owner_it;
    for (auto& feature_report : owned_physical->report.features) {
        FeatureId id = FeatureId::Rasterization;
        if (feature_report.name == "depth_stencil") id = FeatureId::DepthStencil;
        else if (feature_report.name == "texture_sampling") id = FeatureId::TextureSampling;
        else if (feature_report.name == "texture_arrays") id = FeatureId::TextureArrays;
        else if (feature_report.name == "instanced_drawing") id = FeatureId::InstancedDrawing;
        else if (feature_report.name == "independent_blend") id = FeatureId::IndependentBlend;
        else if (feature_report.name == "sampler_anisotropy") id = FeatureId::SamplerAnisotropy;
        else if (feature_report.name == "compute_commands") id = FeatureId::ComputeCommands;
        else if (feature_report.name == "storage_buffers") id = FeatureId::StorageBuffers;
        else if (feature_report.name == "storage_images") id = FeatureId::StorageImages;
        else if (feature_report.name == "indirect_drawing") id = FeatureId::IndirectDrawing;
        else if (feature_report.name == "async_transfer") id = FeatureId::AsyncTransfer;
        else if (feature_report.name == "explicit_swapchain") id = FeatureId::ExplicitSwapchain;
        else if (feature_report.name == "timestamp_queries") id = FeatureId::TimestampQueries;
        else if (feature_report.name == "debug_labels") id = FeatureId::DebugLabels;
        else if (feature_report.name == "native_backend_access") id = FeatureId::NativeBackendAccess;
        else if (feature_report.name == "external_memory_interop") id = FeatureId::ExternalMemoryInterop;
        feature_report.requested = is_requested(id);
        if (feature_report.name == "sampler_anisotropy") feature_report.enabled = enabled_features.samplerAnisotropy == VK_TRUE;
        else if (feature_report.name == "independent_blend") feature_report.enabled = enabled_features.independentBlend == VK_TRUE;
        else if (feature_report.name == "storage_images") feature_report.enabled = feature_report.supported;
        else if (feature_report.name == "compute_commands") feature_report.enabled = false; // Queue support is not a command-execution API.
        else if (feature_report.name == "explicit_swapchain") feature_report.enabled = impl_->state->has_surface;
        else if (feature_report.name == "debug_labels") feature_report.enabled = impl_->state->validation_enabled;
        else if (feature_report.name == "async_transfer") feature_report.enabled = false; // queue topology is exposed; transfer submission is Increment 5.
        else if (feature_report.name == "timestamp_queries") feature_report.enabled = false; // query execution is a later increment.
        else if (feature_report.name != "external_memory_interop") feature_report.enabled = feature_report.supported;
    }
    owned_physical->report.enabled_extensions.clear();
    for (const char* extension : device_extensions) owned_physical->report.enabled_extensions.emplace_back(extension);
    std::sort(owned_physical->report.enabled_extensions.begin(), owned_physical->report.enabled_extensions.end());
    for (auto& family_report : owned_physical->report.queue_families) {
        family_report.logical_queue_id.reset();
        const auto it = std::find_if(logical_queues.begin(), logical_queues.end(), [&family_report](const auto& queue) {
            return queue.family_index == family_report.index;
        });
        if (it != logical_queues.end()) family_report.logical_queue_id = it->logical_id;
    }
    auto presentation = make_portable_surface_caps(*native, logical_queues);
    owned_physical->report.selected = true;
    impl_->state->report.selected_device_index.reset();
    for (std::size_t i = 0; i < impl_->physical_devices.size(); ++i) {
        if (impl_->physical_devices[i].get() == native) {
            impl_->state->report.selected_device_index = i;
            impl_->state->report.devices[i] = owned_physical->report;
            break;
        }
    }
    run_presentation_swapchain_smoke(device, *native, impl_->surface_provider,
                                     impl_->state->report.presentation_swapchain_smoke);
    impl_->state->report.logical_device_creation_status = "created";
    impl_->state->report.logical_device_creation_error.clear();
    return RhiResult<std::unique_ptr<IRenderDevice>>::success(
        std::make_unique<VulkanRenderDevice>(impl_->state, std::move(owned_physical),
            device, std::move(logical_queues), std::move(queue_descriptions), std::move(presentation),
            std::move(enabled_description)));
}

const VulkanCapabilityReport& VulkanBackend::report() const noexcept { return impl_->state->report; }
std::string VulkanBackend::report_json() const { return capability_report_json(impl_->state->report); }
void VulkanBackend::record_device_creation_result(bool success, std::string error) {
    impl_->state->report.logical_device_creation_status = success ? "created" : "failed";
    impl_->state->report.logical_device_creation_error = success ? std::string{} : std::move(error);
}
std::uint64_t VulkanBackend::validation_warning_count() const noexcept { return validation_warnings.load(std::memory_order_relaxed); }
std::uint64_t VulkanBackend::validation_error_count() const noexcept { return validation_errors.load(std::memory_order_relaxed); }

} // namespace mengine::graphics::vulkan
