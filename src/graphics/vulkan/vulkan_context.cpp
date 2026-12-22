#include "vulkan_renderer.hpp"

#include "mengine/log.hpp"
#include "mengine/graphics/gpu_selection.hpp"

#include <vulkan/vulkan.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <algorithm>
#include <atomic>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iterator>
#include <sstream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace mengine::graphics::vulkan {
namespace {
constexpr std::uint32_t frames_in_flight = 2;
constexpr std::uint32_t invalid_family = std::numeric_limits<std::uint32_t>::max();
std::atomic_uint64_t g_validation_errors{0};
std::atomic_uint64_t g_validation_warnings{0};

std::string vk_result_name(VkResult result) {
    switch (result) {
    case VK_SUCCESS: return "VK_SUCCESS";
    case VK_NOT_READY: return "VK_NOT_READY";
    case VK_TIMEOUT: return "VK_TIMEOUT";
    case VK_ERROR_OUT_OF_HOST_MEMORY: return "VK_ERROR_OUT_OF_HOST_MEMORY";
    case VK_ERROR_OUT_OF_DEVICE_MEMORY: return "VK_ERROR_OUT_OF_DEVICE_MEMORY";
    case VK_ERROR_INITIALIZATION_FAILED: return "VK_ERROR_INITIALIZATION_FAILED";
    case VK_ERROR_DEVICE_LOST: return "VK_ERROR_DEVICE_LOST";
    case VK_ERROR_MEMORY_MAP_FAILED: return "VK_ERROR_MEMORY_MAP_FAILED";
    case VK_ERROR_LAYER_NOT_PRESENT: return "VK_ERROR_LAYER_NOT_PRESENT";
    case VK_ERROR_EXTENSION_NOT_PRESENT: return "VK_ERROR_EXTENSION_NOT_PRESENT";
    case VK_ERROR_FEATURE_NOT_PRESENT: return "VK_ERROR_FEATURE_NOT_PRESENT";
    case VK_ERROR_INCOMPATIBLE_DRIVER: return "VK_ERROR_INCOMPATIBLE_DRIVER";
    case VK_ERROR_SURFACE_LOST_KHR: return "VK_ERROR_SURFACE_LOST_KHR";
    case VK_ERROR_NATIVE_WINDOW_IN_USE_KHR: return "VK_ERROR_NATIVE_WINDOW_IN_USE_KHR";
    case VK_SUBOPTIMAL_KHR: return "VK_SUBOPTIMAL_KHR";
    case VK_ERROR_OUT_OF_DATE_KHR: return "VK_ERROR_OUT_OF_DATE_KHR";
    default: return "VkResult(" + std::to_string(static_cast<int>(result)) + ")";
    }
}

std::string json_escape(const char* value) {
    std::string output;
    for (const unsigned char ch : std::string(value ? value : "")) {
        switch (ch) {
        case '"': output += "\\\""; break;
        case '\\': output += "\\\\"; break;
        case '\n': output += "\\n"; break;
        case '\r': output += "\\r"; break;
        case '\t': output += "\\t"; break;
        default:
            if (ch < 0x20) output += '?';
            else output += static_cast<char>(ch);
            break;
        }
    }
    return output;
}

bool has_name(const std::vector<VkExtensionProperties>& properties, const char* name) {
    return std::any_of(properties.begin(), properties.end(), [name](const auto& item) {
        return std::strcmp(item.extensionName, name) == 0;
    });
}

bool has_layer(const std::vector<VkLayerProperties>& properties, const char* name) {
    return std::any_of(properties.begin(), properties.end(), [name](const auto& item) {
        return std::strcmp(item.layerName, name) == 0;
    });
}

VKAPI_ATTR VkBool32 VKAPI_CALL debug_callback(
    VkDebugUtilsMessageSeverityFlagBitsEXT severity,
    VkDebugUtilsMessageTypeFlagsEXT,
    const VkDebugUtilsMessengerCallbackDataEXT* data,
    void*) {
    const char* message = (data && data->pMessage) ? data->pMessage : "(no validation message)";
    if ((severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT) != 0) {
        g_validation_errors.fetch_add(1, std::memory_order_relaxed);
        MENGINE_LOG(LogLevel::Error, "vulkan.validation", message);
    } else if ((severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT) != 0) {
        g_validation_warnings.fetch_add(1, std::memory_order_relaxed);
        MENGINE_LOG(LogLevel::Warning, "vulkan.validation", message);
    } else {
        MENGINE_LOG(LogLevel::Debug, "vulkan.validation", message);
    }
    return VK_FALSE;
}

struct Vertex {
    float position[2];
    float color[3];
};

constexpr std::array<Vertex, 3> triangle_vertices{{
    {{ 0.00f, -0.62f}, {1.00f, 0.16f, 0.14f}},
    {{ 0.62f,  0.55f}, {0.12f, 0.82f, 0.30f}},
    {{-0.62f,  0.55f}, {0.15f, 0.40f, 1.00f}}
}};

} // namespace

struct VulkanRenderer::Impl {
    SDL_Window* window{};
    std::string vertex_shader_path;
    std::string fragment_shader_path;
    std::string capability_report_path;
    bool validation_requested{};
    bool validation_enabled{};
    std::uint32_t validation_layer_spec_version{};
    std::uint32_t validation_layer_implementation_version{};
    std::string validation_layer_description{"unavailable"};
    bool resize_pending{};
    bool suspended{};
    bool initialized{};
    std::uint32_t current_frame{};
    std::uint32_t loader_api_version{VK_API_VERSION_1_0};
    ::mengine::graphics::GpuPreference gpu_preference{::mengine::graphics::GpuPreference::Automatic};
    std::string preferred_device_uuid;

    VkInstance instance{VK_NULL_HANDLE};
    VkDebugUtilsMessengerEXT debug_messenger{VK_NULL_HANDLE};
    PFN_vkDestroyDebugUtilsMessengerEXT destroy_debug_messenger{};
    VkSurfaceKHR surface{VK_NULL_HANDLE};
    VkPhysicalDevice physical_device{VK_NULL_HANDLE};
    VkPhysicalDeviceProperties physical_properties{};
    VkPhysicalDeviceMemoryProperties memory_properties{};
    ::mengine::graphics::PhysicalDeviceCandidate selected_device_summary{};
    std::string selected_device_uuid;
    std::string selected_driver_name{"unavailable"};
    std::string selected_driver_info{"unavailable"};
    VkPhysicalDeviceDriverProperties selected_driver_properties{};
    VkSurfaceCapabilitiesKHR selected_surface_capabilities{};
    std::vector<VkSurfaceFormatKHR> selected_surface_formats;
    std::vector<VkPresentModeKHR> selected_present_modes;
    std::vector<VkQueueFamilyProperties> selected_queue_families;
    std::vector<std::string> selected_device_extensions;
    std::vector<std::string> inspection_failures;
    std::uint32_t graphics_family{invalid_family};
    std::uint32_t present_family{invalid_family};
    VkDevice device{VK_NULL_HANDLE};
    VkQueue graphics_queue{VK_NULL_HANDLE};
    VkQueue present_queue{VK_NULL_HANDLE};

    VkSwapchainKHR swapchain{VK_NULL_HANDLE};
    VkFormat swapchain_format{VK_FORMAT_UNDEFINED};
    VkExtent2D swapchain_extent{};
    std::uint64_t swapchain_generation{};
    std::vector<VkImage> swapchain_images;
    std::vector<VkImageView> image_views;
    VkRenderPass render_pass{VK_NULL_HANDLE};
    VkPipelineLayout pipeline_layout{VK_NULL_HANDLE};
    VkPipeline pipeline{VK_NULL_HANDLE};
    std::vector<VkFramebuffer> framebuffers;
    VkCommandPool command_pool{VK_NULL_HANDLE};
    std::vector<VkCommandBuffer> command_buffers;

    VkBuffer vertex_buffer{VK_NULL_HANDLE};
    VkDeviceMemory vertex_memory{VK_NULL_HANDLE};
    bool vertex_memory_coherent{};

    std::array<VkSemaphore, frames_in_flight> image_available{};
    std::array<VkFence, frames_in_flight> in_flight_fences{};
    // A render-finished semaphore is owned by a swapchain image, not a frame slot.
    // Re-acquiring that image establishes that the presentation wait has consumed it.
    std::vector<VkSemaphore> render_finished;
    std::vector<VkFence> images_in_flight;

    Result<void> fail(ErrorCode code, std::string message, const char* source) const {
        return Result<void>::failure({code, std::move(message), source});
    }

    Result<void> check(VkResult result, const char* operation) const {
        if (result == VK_SUCCESS) return Result<void>::success();
        return fail(ErrorCode::GraphicsFailure, std::string(operation) + " failed: " + vk_result_name(result), operation);
    }

    Result<void> create_instance() {
        const auto enumerate_version = reinterpret_cast<PFN_vkEnumerateInstanceVersion>(
            vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceVersion"));
        if (enumerate_version) {
            const VkResult version_result = enumerate_version(&loader_api_version);
            if (version_result != VK_SUCCESS) return check(version_result, "vkEnumerateInstanceVersion");
        }
        if (VK_VERSION_MAJOR(loader_api_version) < 1 ||
            (VK_VERSION_MAJOR(loader_api_version) == 1 && VK_VERSION_MINOR(loader_api_version) < 1)) {
            return fail(ErrorCode::GraphicsFailure, "The Vulkan loader does not support the required Vulkan 1.1 instance API", "create_instance");
        }
        MENGINE_LOG(LogLevel::Info, "vulkan.loader", "Vulkan loader API " +
            std::to_string(VK_VERSION_MAJOR(loader_api_version)) + "." +
            std::to_string(VK_VERSION_MINOR(loader_api_version)) + "." +
            std::to_string(VK_VERSION_PATCH(loader_api_version)));

        Uint32 sdl_extension_count = 0;
        const char* const* sdl_extensions = SDL_Vulkan_GetInstanceExtensions(&sdl_extension_count);
        if (!sdl_extensions || sdl_extension_count == 0) {
            return fail(ErrorCode::GraphicsFailure, SDL_GetError(), "SDL_Vulkan_GetInstanceExtensions");
        }

        std::uint32_t extension_count = 0;
        VkResult result = vkEnumerateInstanceExtensionProperties(nullptr, &extension_count, nullptr);
        if (result != VK_SUCCESS) return check(result, "vkEnumerateInstanceExtensionProperties(count)");
        std::vector<VkExtensionProperties> available_extensions(extension_count);
        result = vkEnumerateInstanceExtensionProperties(nullptr, &extension_count, available_extensions.data());
        if (result != VK_SUCCESS) return check(result, "vkEnumerateInstanceExtensionProperties(list)");

        std::uint32_t layer_count = 0;
        result = vkEnumerateInstanceLayerProperties(&layer_count, nullptr);
        if (result != VK_SUCCESS) return check(result, "vkEnumerateInstanceLayerProperties(count)");
        std::vector<VkLayerProperties> available_layers(layer_count);
        result = vkEnumerateInstanceLayerProperties(&layer_count, available_layers.data());
        if (result != VK_SUCCESS) return check(result, "vkEnumerateInstanceLayerProperties(list)");

        std::vector<const char*> extensions(sdl_extensions, sdl_extensions + sdl_extension_count);
        for (std::uint32_t i = 0; i < sdl_extension_count; ++i) {
            if (!has_name(available_extensions, sdl_extensions[i])) {
                return fail(ErrorCode::GraphicsFailure,
                    "The Vulkan loader does not expose SDL-required instance extension: " + std::string(sdl_extensions[i]),
                    "create_instance");
            }
        }
        const bool debug_utils_available = has_name(available_extensions, VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        const auto validation_layer = std::find_if(available_layers.begin(), available_layers.end(), [](const VkLayerProperties& layer) {
            return std::strcmp(layer.layerName, "VK_LAYER_KHRONOS_validation") == 0;
        });
        const bool validation_layer_available = validation_layer != available_layers.end();
        if (validation_layer_available) {
            validation_layer_spec_version = validation_layer->specVersion;
            validation_layer_implementation_version = validation_layer->implementationVersion;
            validation_layer_description = validation_layer->description;
            MENGINE_LOG(LogLevel::Info, "vulkan.validation", "Khronos validation layer spec=" +
                std::to_string(VK_VERSION_MAJOR(validation_layer_spec_version)) + "." +
                std::to_string(VK_VERSION_MINOR(validation_layer_spec_version)) + "." +
                std::to_string(VK_VERSION_PATCH(validation_layer_spec_version)) +
                ", implementation=" + std::to_string(validation_layer_implementation_version));
        }
        if (validation_requested && !debug_utils_available) {
            return fail(ErrorCode::GraphicsFailure, "Validation was requested but VK_EXT_debug_utils is unavailable", "create_instance");
        }
        if (validation_requested && !validation_layer_available) {
            return fail(ErrorCode::GraphicsFailure, "Validation was requested but VK_LAYER_KHRONOS_validation is unavailable", "create_instance");
        }
        if (validation_requested) extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        validation_enabled = validation_requested;

        VkApplicationInfo application{};
        application.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        application.pApplicationName = "MEngine M1 Triangle";
        application.applicationVersion = VK_MAKE_VERSION(0, 1, 0);
        application.pEngineName = "MEngine";
        application.engineVersion = VK_MAKE_VERSION(0, 1, 0);
        application.apiVersion = VK_API_VERSION_1_1;

        const char* validation_layer_name = "VK_LAYER_KHRONOS_validation";
        VkDebugUtilsMessengerCreateInfoEXT debug_info{};
        debug_info.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        debug_info.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
        debug_info.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
        debug_info.pfnUserCallback = debug_callback;

        VkInstanceCreateInfo create{};
        create.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        create.pApplicationInfo = &application;
        create.enabledExtensionCount = static_cast<std::uint32_t>(extensions.size());
        create.ppEnabledExtensionNames = extensions.data();
        create.enabledLayerCount = validation_enabled ? 1u : 0u;
        create.ppEnabledLayerNames = validation_enabled ? &validation_layer_name : nullptr;
        create.pNext = (validation_enabled && debug_utils_available) ? &debug_info : nullptr;

        result = vkCreateInstance(&create, nullptr, &instance);
        if (result != VK_SUCCESS) return check(result, "vkCreateInstance");

        if (validation_requested) {
            auto create_messenger = reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT"));
            destroy_debug_messenger = reinterpret_cast<PFN_vkDestroyDebugUtilsMessengerEXT>(vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT"));
            if (!create_messenger || !destroy_debug_messenger) {
                return fail(ErrorCode::GraphicsFailure, "Validation was requested but debug-messenger entry points are unavailable", "create_instance");
            }
            const VkResult messenger_result = create_messenger(instance, &debug_info, nullptr, &debug_messenger);
            if (messenger_result != VK_SUCCESS) {
                return check(messenger_result, "vkCreateDebugUtilsMessengerEXT");
            }
        }
        return Result<void>::success();
    }

    struct InspectedDevice {
        VkPhysicalDevice handle{VK_NULL_HANDLE};
        VkPhysicalDeviceProperties properties{};
        VkPhysicalDeviceMemoryProperties memory_properties{};
        ::mengine::graphics::PhysicalDeviceCandidate policy;
        std::uint32_t graphics_family{invalid_family};
        std::uint32_t present_family{invalid_family};
        VkSurfaceCapabilitiesKHR surface_capabilities{};
        std::vector<VkSurfaceFormatKHR> surface_formats;
        std::vector<VkPresentModeKHR> present_modes;
        std::vector<VkQueueFamilyProperties> queue_families;
        std::vector<std::string> extensions;
        VkPhysicalDeviceDriverProperties driver_properties{};
        bool driver_properties_available{};
    };

    static ::mengine::graphics::GpuKind map_device_kind(VkPhysicalDeviceType kind) noexcept {
        switch (kind) {
        case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU: return ::mengine::graphics::GpuKind::Integrated;
        case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU: return ::mengine::graphics::GpuKind::Discrete;
        case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU: return ::mengine::graphics::GpuKind::Virtual;
        case VK_PHYSICAL_DEVICE_TYPE_CPU: return ::mengine::graphics::GpuKind::Cpu;
        default: return ::mengine::graphics::GpuKind::Other;
        }
    }

    static std::string uuid_to_hex(const std::uint8_t* uuid, std::size_t size) {
        std::ostringstream stream;
        stream << std::hex << std::setfill('0');
        for (std::size_t i = 0; i < size; ++i) stream << std::setw(2) << static_cast<unsigned int>(uuid[i]);
        return stream.str();
    }

    Result<InspectedDevice> inspect_device(VkPhysicalDevice candidate) const {
        InspectedDevice info;
        info.handle = candidate;
        vkGetPhysicalDeviceProperties(candidate, &info.properties);
        vkGetPhysicalDeviceMemoryProperties(candidate, &info.memory_properties);
        info.policy.name = info.properties.deviceName;
        info.policy.vendor_id = info.properties.vendorID;
        info.policy.device_id = info.properties.deviceID;
        info.policy.api_version = info.properties.apiVersion;
        info.policy.kind = map_device_kind(info.properties.deviceType);
        info.policy.max_image_dimension_2d = info.properties.limits.maxImageDimension2D;

        std::uint32_t extension_count = 0;
        VkResult result = vkEnumerateDeviceExtensionProperties(candidate, nullptr, &extension_count, nullptr);
        if (result != VK_SUCCESS) return Result<InspectedDevice>::failure({ErrorCode::GraphicsFailure, "vkEnumerateDeviceExtensionProperties(count) failed: " + vk_result_name(result), "inspect_device"});
        std::vector<VkExtensionProperties> extension_properties(extension_count);
        result = vkEnumerateDeviceExtensionProperties(candidate, nullptr, &extension_count, extension_properties.data());
        if (result != VK_SUCCESS) return Result<InspectedDevice>::failure({ErrorCode::GraphicsFailure, "vkEnumerateDeviceExtensionProperties(list) failed: " + vk_result_name(result), "inspect_device"});
        info.policy.has_swapchain_extension = has_name(extension_properties, VK_KHR_SWAPCHAIN_EXTENSION_NAME);
        for (const auto& extension : extension_properties) info.extensions.emplace_back(extension.extensionName);

        std::uint32_t family_count = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(candidate, &family_count, nullptr);
        info.queue_families.resize(family_count);
        vkGetPhysicalDeviceQueueFamilyProperties(candidate, &family_count, info.queue_families.data());
        std::uint32_t first_graphics_family = invalid_family;
        std::uint32_t first_present_family = invalid_family;
        std::uint32_t combined_graphics_present_family = invalid_family;
        for (std::uint32_t i = 0; i < family_count; ++i) {
            if (info.queue_families[i].queueCount == 0) continue;
            const bool graphics = (info.queue_families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0;
            VkBool32 present = VK_FALSE;
            result = vkGetPhysicalDeviceSurfaceSupportKHR(candidate, i, surface, &present);
            const bool can_present = result == VK_SUCCESS && present == VK_TRUE;
            if (graphics && first_graphics_family == invalid_family) first_graphics_family = i;
            if (can_present && first_present_family == invalid_family) first_present_family = i;
            if (graphics && can_present && combined_graphics_present_family == invalid_family) {
                combined_graphics_present_family = i;
            }
        }
        // Prefer one queue family for both operations when available. Otherwise
        // retain the independently discovered graphics/present families.
        if (combined_graphics_present_family != invalid_family) {
            info.graphics_family = combined_graphics_present_family;
            info.present_family = combined_graphics_present_family;
        } else {
            info.graphics_family = first_graphics_family;
            info.present_family = first_present_family;
        }
        info.policy.has_graphics_queue = info.graphics_family != invalid_family;
        info.policy.has_presentation_queue = info.present_family != invalid_family;
        info.policy.has_graphics_and_presentation_queue = info.graphics_family != invalid_family && info.graphics_family == info.present_family;

        result = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(candidate, surface, &info.surface_capabilities);
        if (result != VK_SUCCESS) {
            return Result<InspectedDevice>::failure({ErrorCode::GraphicsFailure, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR failed: " + vk_result_name(result), "inspect_device"});
        }
        info.policy.supports_color_attachment = (info.surface_capabilities.supportedUsageFlags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) != 0;

        std::uint32_t format_count = 0;
        result = vkGetPhysicalDeviceSurfaceFormatsKHR(candidate, surface, &format_count, nullptr);
        if (result == VK_SUCCESS && format_count != 0) {
            info.surface_formats.resize(format_count);
            result = vkGetPhysicalDeviceSurfaceFormatsKHR(candidate, surface, &format_count, info.surface_formats.data());
            if (result != VK_SUCCESS) info.surface_formats.clear();
        }
        info.policy.has_surface_formats = !info.surface_formats.empty();

        std::uint32_t mode_count = 0;
        result = vkGetPhysicalDeviceSurfacePresentModesKHR(candidate, surface, &mode_count, nullptr);
        if (result == VK_SUCCESS && mode_count != 0) {
            info.present_modes.resize(mode_count);
            result = vkGetPhysicalDeviceSurfacePresentModesKHR(candidate, surface, &mode_count, info.present_modes.data());
            if (result != VK_SUCCESS) info.present_modes.clear();
        }
        info.policy.has_present_modes = !info.present_modes.empty();

        if (VK_VERSION_MAJOR(info.properties.apiVersion) > 1 ||
            (VK_VERSION_MAJOR(info.properties.apiVersion) == 1 && VK_VERSION_MINOR(info.properties.apiVersion) >= 1)) {
            VkPhysicalDeviceIDProperties id_properties{};
            id_properties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES;
            info.driver_properties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES;
            const bool driver_ext = has_name(extension_properties, VK_KHR_DRIVER_PROPERTIES_EXTENSION_NAME) ||
                (VK_VERSION_MAJOR(info.properties.apiVersion) > 1 ||
                 (VK_VERSION_MAJOR(info.properties.apiVersion) == 1 && VK_VERSION_MINOR(info.properties.apiVersion) >= 2));
            id_properties.pNext = driver_ext ? &info.driver_properties : nullptr;
            VkPhysicalDeviceProperties2 properties2{};
            properties2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
            properties2.pNext = &id_properties;
            vkGetPhysicalDeviceProperties2(candidate, &properties2);
            if (std::any_of(std::begin(id_properties.deviceUUID), std::end(id_properties.deviceUUID), [](std::uint8_t value) { return value != 0; })) {
                info.policy.device_uuid = uuid_to_hex(id_properties.deviceUUID, VK_UUID_SIZE);
            }
            if (driver_ext) {
                info.driver_properties_available = true;
                info.policy.driver_name = info.driver_properties.driverName;
                info.policy.driver_info = info.driver_properties.driverInfo;
            }
        }
        if (info.policy.driver_name.empty()) info.policy.driver_name = "unavailable";
        if (info.policy.driver_info.empty()) info.policy.driver_info = "unavailable";
        return Result<InspectedDevice>::success(std::move(info));
    }

    Result<void> select_physical_device() {
        std::uint32_t count = 0;
        VkResult result = vkEnumeratePhysicalDevices(instance, &count, nullptr);
        if (result != VK_SUCCESS) return check(result, "vkEnumeratePhysicalDevices(count)");
        if (count == 0) return fail(ErrorCode::GraphicsFailure, "No Vulkan physical devices were found", "select_physical_device");
        std::vector<VkPhysicalDevice> handles(count);
        result = vkEnumeratePhysicalDevices(instance, &count, handles.data());
        if (result != VK_SUCCESS) return check(result, "vkEnumeratePhysicalDevices(list)");

        std::vector<InspectedDevice> inspected;
        inspected.reserve(handles.size());
        std::vector<::mengine::graphics::PhysicalDeviceCandidate> policy_candidates;
        policy_candidates.reserve(handles.size());
        inspection_failures.clear();
        for (VkPhysicalDevice handle : handles) {
            VkPhysicalDeviceProperties candidate_properties{};
            vkGetPhysicalDeviceProperties(handle, &candidate_properties);
            auto info_result = inspect_device(handle);
            if (!info_result) {
                const std::string failure = std::string(candidate_properties.deviceName) + ": " + info_result.error().message;
                inspection_failures.push_back(failure);
                MENGINE_LOG(LogLevel::Warning, "vulkan.gpu", failure);
                continue;
            }
            inspected.push_back(std::move(info_result).value());
            policy_candidates.push_back(inspected.back().policy);
        }

        const ::mengine::graphics::GpuSelectionOptions options{gpu_preference, preferred_device_uuid};
        const auto selection = ::mengine::graphics::select_gpu_device(policy_candidates, options);
        if (!selection) {
            const std::string message = preferred_device_uuid.empty()
                ? "No enumerated Vulkan device satisfies Vulkan 1.1, VK_KHR_swapchain, presentation, formats, modes and color-attachment requirements"
                : "Requested Vulkan device UUID is not present or is incompatible: " + preferred_device_uuid;
            return fail(ErrorCode::GraphicsFailure, message, "select_physical_device");
        }

        auto& selected = inspected[selection->candidate_index];
        physical_device = selected.handle;
        physical_properties = selected.properties;
        memory_properties = selected.memory_properties;
        graphics_family = selected.graphics_family;
        present_family = selected.present_family;
        selected_device_summary = selected.policy;
        selected_device_uuid = selected.policy.device_uuid;
        selected_driver_name = selected.policy.driver_name;
        selected_driver_info = selected.policy.driver_info;
        selected_driver_properties = selected.driver_properties;
        selected_surface_capabilities = selected.surface_capabilities;
        selected_surface_formats = selected.surface_formats;
        selected_present_modes = selected.present_modes;
        selected_queue_families = selected.queue_families;
        selected_device_extensions = selected.extensions;

        for (std::size_t i = 0; i < policy_candidates.size(); ++i) {
            const auto& item = policy_candidates[i];
            MENGINE_LOG(LogLevel::Info, "vulkan.gpu", item.name + ": " +
                (::mengine::graphics::gpu_candidate_compatible(item) ? "compatible" : "rejected") +
                (i == selection->candidate_index ? " [selected]" : ""));
        }
        MENGINE_LOG(LogLevel::Info, "vulkan.gpu", "GPU decision: " + selection->decision +
            "; UUID=" + (selected_device_uuid.empty() ? std::string("unavailable") : selected_device_uuid) +
            "; graphics queue=" + std::to_string(graphics_family) +
            "; present queue=" + std::to_string(present_family));
        return write_capability_report(inspected, selection->candidate_index, selection->decision);
    }

    static std::vector<std::string> compatibility_reasons(
        const ::mengine::graphics::PhysicalDeviceCandidate& candidate) {
        std::vector<std::string> reasons;
        if (candidate.api_version < ::mengine::graphics::vulkan_1_1_api_version) reasons.emplace_back("Vulkan API version is below 1.1");
        if (!candidate.has_swapchain_extension) reasons.emplace_back("VK_KHR_swapchain is unavailable");
        if (!candidate.has_surface_formats) reasons.emplace_back("SDL surface exposes no supported formats");
        if (!candidate.has_present_modes) reasons.emplace_back("SDL surface exposes no presentation modes");
        if (!candidate.supports_color_attachment) reasons.emplace_back("surface does not support color-attachment usage");
        if (!candidate.has_graphics_queue) reasons.emplace_back("no graphics-capable queue family");
        if (!candidate.has_presentation_queue) reasons.emplace_back("no queue family can present to the SDL surface");
        return reasons;
    }

    Result<void> write_capability_report(const std::vector<InspectedDevice>& devices,
                                         std::size_t selected_index,
                                         const std::string& decision) const {
        std::ofstream output(capability_report_path, std::ios::binary | std::ios::trunc);
        if (!output) return fail(ErrorCode::IoFailure, "Could not open Vulkan capability report: " + capability_report_path, "write_capability_report");
        output << "{\n  \"loader_api_version\": \"" << VK_VERSION_MAJOR(loader_api_version) << '.'
               << VK_VERSION_MINOR(loader_api_version) << '.' << VK_VERSION_PATCH(loader_api_version) << "\",\n"
               << "  \"selected_device\": {\n"
               << "    \"device_name\": \"" << json_escape(physical_properties.deviceName) << "\",\n"
               << "    \"vendor_id\": " << physical_properties.vendorID << ",\n"
               << "    \"device_id\": " << physical_properties.deviceID << ",\n"
               << "    \"device_type\": " << static_cast<int>(physical_properties.deviceType) << ",\n"
               << "    \"driver_version\": " << physical_properties.driverVersion << ",\n"
               << "    \"device_uuid\": \"" << json_escape(selected_device_uuid.c_str()) << "\",\n"
               << "    \"driver_name\": \"" << json_escape(selected_driver_name.c_str()) << "\",\n"
               << "    \"driver_info\": \"" << json_escape(selected_driver_info.c_str()) << "\",\n"
               << "    \"api_version\": \"" << VK_VERSION_MAJOR(physical_properties.apiVersion) << '.'
               << VK_VERSION_MINOR(physical_properties.apiVersion) << '.' << VK_VERSION_PATCH(physical_properties.apiVersion) << "\",\n"
               << "    \"graphics_queue_family\": " << graphics_family << ",\n"
               << "    \"present_queue_family\": " << present_family << ",\n"
               << "    \"selection_decision\": \"" << json_escape(decision.c_str()) << "\",\n"
               << "    \"gpu_preference\": \"" << (gpu_preference == ::mengine::graphics::GpuPreference::PreferIntegrated ? "integrated" : gpu_preference == ::mengine::graphics::GpuPreference::PreferDiscrete ? "discrete" : "automatic") << "\",\n"
               << "    \"max_image_dimension_2d\": " << physical_properties.limits.maxImageDimension2D << ",\n"
               << "    \"max_vertex_input_attributes\": " << physical_properties.limits.maxVertexInputAttributes << ",\n"
               << "    \"max_uniform_buffer_range\": " << physical_properties.limits.maxUniformBufferRange << ",\n"
               << "    \"surface_min_image_count\": " << selected_surface_capabilities.minImageCount << ",\n"
               << "    \"surface_max_image_count\": " << selected_surface_capabilities.maxImageCount << ",\n"
               << "    \"surface_current_extent\": [" << selected_surface_capabilities.currentExtent.width << ", " << selected_surface_capabilities.currentExtent.height << "],\n"
               << "    \"validation_layer_enabled\": " << (validation_enabled ? "true" : "false") << ",\n"
               << "    \"validation_layer_name\": \"" << (validation_enabled ? "VK_LAYER_KHRONOS_validation" : "unavailable") << "\",\n"
               << "    \"validation_layer_spec_version\": \"" << VK_VERSION_MAJOR(validation_layer_spec_version) << '.'
               << VK_VERSION_MINOR(validation_layer_spec_version) << '.' << VK_VERSION_PATCH(validation_layer_spec_version) << "\",\n"
               << "    \"validation_layer_implementation_version\": " << validation_layer_implementation_version << ",\n"
               << "    \"validation_layer_description\": \"" << json_escape(validation_layer_description.c_str()) << "\"\n  },\n"
               << "  \"required_device_extensions\": [\"VK_KHR_swapchain\"],\n"
               << "  \"optional_device_features_required\": [],\n"
               << "  \"enumerated_devices\": [\n";
        for (std::size_t index = 0; index < devices.size(); ++index) {
            const auto& item = devices[index];
            const bool compatible = ::mengine::graphics::gpu_candidate_compatible(item.policy);
            output << "    {\"name\": \"" << json_escape(item.properties.deviceName) << "\", \"vendor_id\": "
                   << item.properties.vendorID << ", \"device_id\": " << item.properties.deviceID
                   << ", \"device_type\": " << static_cast<int>(item.properties.deviceType)
                   << ", \"driver_version\": " << item.properties.driverVersion
                   << ", \"api_version\": \"" << VK_VERSION_MAJOR(item.properties.apiVersion) << '.'
                   << VK_VERSION_MINOR(item.properties.apiVersion) << '.' << VK_VERSION_PATCH(item.properties.apiVersion)
                   << "\", \"uuid\": \"" << json_escape(item.policy.device_uuid.c_str())
                   << "\", \"driver_name\": \"" << json_escape(item.policy.driver_name.c_str())
                   << "\", \"driver_info\": \"" << json_escape(item.policy.driver_info.c_str())
                   << "\", \"compatible\": " << (compatible ? "true" : "false")
                   << ", \"selection_status\": \"" << (index == selected_index ? "selected" : compatible ? "eligible_not_selected" : "rejected") << "\""
                   << ", \"rejection_reasons\": [";
            const auto reasons = compatibility_reasons(item.policy);
            for (std::size_t reason_index = 0; reason_index < reasons.size(); ++reason_index) {
                if (reason_index) output << ", ";
                output << "\"" << json_escape(reasons[reason_index].c_str()) << "\"";
            }
            output << "], \"graphics_queue_family\": " << item.graphics_family
                   << ", \"present_queue_family\": " << item.present_family
                   << ", \"max_image_dimension_2d\": " << item.properties.limits.maxImageDimension2D
                   << ", \"max_vertex_input_attributes\": " << item.properties.limits.maxVertexInputAttributes
                   << ", \"max_uniform_buffer_range\": " << item.properties.limits.maxUniformBufferRange
                   << ", \"surface_capabilities\": {\"min_image_count\": " << item.surface_capabilities.minImageCount
                   << ", \"max_image_count\": " << item.surface_capabilities.maxImageCount
                   << ", \"supported_usage_flags\": " << item.surface_capabilities.supportedUsageFlags
                   << ", \"supported_transforms\": " << item.surface_capabilities.supportedTransforms
                   << ", \"supported_composite_alpha\": " << item.surface_capabilities.supportedCompositeAlpha
                   << "}, \"surface_formats\": [";
            for (std::size_t j = 0; j < item.surface_formats.size(); ++j) {
                if (j) output << ", ";
                output << "{\"format\": " << static_cast<int>(item.surface_formats[j].format)
                       << ", \"color_space\": " << static_cast<int>(item.surface_formats[j].colorSpace) << "}";
            }
            output << "], \"present_modes\": [";
            for (std::size_t j = 0; j < item.present_modes.size(); ++j) {
                if (j) output << ", ";
                output << static_cast<int>(item.present_modes[j]);
            }
            output << "], \"queue_families\": [";
            for (std::size_t j = 0; j < item.queue_families.size(); ++j) {
                if (j) output << ", ";
                const auto& family = item.queue_families[j];
                VkBool32 supports_present = VK_FALSE;
                (void)vkGetPhysicalDeviceSurfaceSupportKHR(item.handle, static_cast<std::uint32_t>(j), surface, &supports_present);
                output << "{\"index\": " << j << ", \"queue_count\": " << family.queueCount
                       << ", \"flags\": " << family.queueFlags
                       << ", \"presentation\": " << (supports_present ? "true" : "false") << "}";
            }
            output << "], \"required_features\": \"none (Vulkan 1.1 triangle uses no optional physical-device features)\", \"device_extensions\": [";
            for (std::size_t j = 0; j < item.extensions.size(); ++j) {
                if (j) output << ", ";
                output << "\"" << json_escape(item.extensions[j].c_str()) << "\"";
            }
            output << "]}" << (index + 1 == devices.size() ? "\n" : ",\n");
        }
        output << "  ],\n  \"inspection_failures\": [";
        for (std::size_t i = 0; i < inspection_failures.size(); ++i) {
            if (i) output << ", ";
            output << "\"" << json_escape(inspection_failures[i].c_str()) << "\"";
        }
        output << "]\n}\n";
        if (!output) return fail(ErrorCode::IoFailure, "Failed while writing Vulkan capability report: " + capability_report_path, "write_capability_report");
        return Result<void>::success();
    }

    Result<void> create_logical_device() {
        std::vector<std::uint32_t> unique_families{graphics_family};
        if (present_family != graphics_family) unique_families.push_back(present_family);
        const float priority = 1.0f;
        std::vector<VkDeviceQueueCreateInfo> queue_infos;
        queue_infos.reserve(unique_families.size());
        for (std::uint32_t family : unique_families) {
            VkDeviceQueueCreateInfo queue{};
            queue.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queue.queueFamilyIndex = family;
            queue.queueCount = 1;
            queue.pQueuePriorities = &priority;
            queue_infos.push_back(queue);
        }
        const char* extension = VK_KHR_SWAPCHAIN_EXTENSION_NAME;
        VkPhysicalDeviceFeatures features{};
        VkDeviceCreateInfo create{};
        create.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        create.queueCreateInfoCount = static_cast<std::uint32_t>(queue_infos.size());
        create.pQueueCreateInfos = queue_infos.data();
        create.pEnabledFeatures = &features;
        create.enabledExtensionCount = 1;
        create.ppEnabledExtensionNames = &extension;
        const VkResult result = vkCreateDevice(physical_device, &create, nullptr, &device);
        if (result != VK_SUCCESS) return check(result, "vkCreateDevice");
        vkGetDeviceQueue(device, graphics_family, 0, &graphics_queue);
        vkGetDeviceQueue(device, present_family, 0, &present_queue);
        return Result<void>::success();
    }

    Result<std::vector<std::uint32_t>> read_spirv(const std::string& path) const {
        std::ifstream file(path, std::ios::binary | std::ios::ate);
        if (!file) return Result<std::vector<std::uint32_t>>::failure({ErrorCode::IoFailure, "Cannot open SPIR-V shader: " + path, "read_spirv"});
        const std::streamsize bytes = file.tellg();
        if (bytes <= 0 || (bytes % 4) != 0) return Result<std::vector<std::uint32_t>>::failure({ErrorCode::IoFailure, "SPIR-V file has an invalid byte length: " + path, "read_spirv"});
        std::vector<std::uint32_t> words(static_cast<std::size_t>(bytes) / sizeof(std::uint32_t));
        file.seekg(0, std::ios::beg);
        if (!file.read(reinterpret_cast<char*>(words.data()), bytes)) return Result<std::vector<std::uint32_t>>::failure({ErrorCode::IoFailure, "Failed reading SPIR-V shader: " + path, "read_spirv"});
        return Result<std::vector<std::uint32_t>>::success(std::move(words));
    }

    Result<VkShaderModule> create_shader_module(const std::vector<std::uint32_t>& code, const char* name) const {
        VkShaderModuleCreateInfo create{};
        create.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        create.codeSize = code.size() * sizeof(std::uint32_t);
        create.pCode = code.data();
        VkShaderModule module{VK_NULL_HANDLE};
        const VkResult result = vkCreateShaderModule(device, &create, nullptr, &module);
        if (result != VK_SUCCESS) return Result<VkShaderModule>::failure({ErrorCode::GraphicsFailure, std::string(name) + " failed: " + vk_result_name(result), name});
        return Result<VkShaderModule>::success(module);
    }

    std::uint32_t find_memory_type(std::uint32_t type_filter, VkMemoryPropertyFlags properties) const {
        for (std::uint32_t i = 0; i < memory_properties.memoryTypeCount; ++i) {
            if ((type_filter & (1u << i)) != 0 && (memory_properties.memoryTypes[i].propertyFlags & properties) == properties) return i;
        }
        return invalid_family;
    }

    Result<void> create_vertex_buffer() {
        VkBufferCreateInfo buffer_info{};
        buffer_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        buffer_info.size = sizeof(triangle_vertices);
        buffer_info.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
        buffer_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        VkResult result = vkCreateBuffer(device, &buffer_info, nullptr, &vertex_buffer);
        if (result != VK_SUCCESS) return check(result, "vkCreateBuffer(vertex)");

        VkMemoryRequirements requirements{};
        vkGetBufferMemoryRequirements(device, vertex_buffer, &requirements);
        std::uint32_t memory_type = find_memory_type(requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        if (memory_type != invalid_family) {
            vertex_memory_coherent = true;
        } else {
            memory_type = find_memory_type(requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);
            vertex_memory_coherent = false;
        }
        if (memory_type == invalid_family) return fail(ErrorCode::GraphicsFailure, "No host-visible memory type is available for the triangle vertex buffer", "create_vertex_buffer");

        VkMemoryAllocateInfo allocation{};
        allocation.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocation.allocationSize = requirements.size;
        allocation.memoryTypeIndex = memory_type;
        result = vkAllocateMemory(device, &allocation, nullptr, &vertex_memory);
        if (result != VK_SUCCESS) return check(result, "vkAllocateMemory(vertex)");
        result = vkBindBufferMemory(device, vertex_buffer, vertex_memory, 0);
        if (result != VK_SUCCESS) return check(result, "vkBindBufferMemory(vertex)");
        void* mapped = nullptr;
        result = vkMapMemory(device, vertex_memory, 0, VK_WHOLE_SIZE, 0, &mapped);
        if (result != VK_SUCCESS) return check(result, "vkMapMemory(vertex)");
        std::memcpy(mapped, triangle_vertices.data(), sizeof(triangle_vertices));
        if (!vertex_memory_coherent) {
            VkMappedMemoryRange flush{};
            flush.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
            flush.memory = vertex_memory;
            flush.offset = 0;
            flush.size = VK_WHOLE_SIZE;
            result = vkFlushMappedMemoryRanges(device, 1, &flush);
            if (result != VK_SUCCESS) {
                vkUnmapMemory(device, vertex_memory);
                return check(result, "vkFlushMappedMemoryRanges(vertex)");
            }
        }
        vkUnmapMemory(device, vertex_memory);
        return Result<void>::success();
    }

    Result<void> create_image_views() {
        image_views.resize(swapchain_images.size(), VK_NULL_HANDLE);
        for (std::size_t i = 0; i < swapchain_images.size(); ++i) {
            VkImageViewCreateInfo create{};
            create.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            create.image = swapchain_images[i];
            create.viewType = VK_IMAGE_VIEW_TYPE_2D;
            create.format = swapchain_format;
            create.components = {VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY};
            create.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            create.subresourceRange.baseMipLevel = 0;
            create.subresourceRange.levelCount = 1;
            create.subresourceRange.baseArrayLayer = 0;
            create.subresourceRange.layerCount = 1;
            const VkResult result = vkCreateImageView(device, &create, nullptr, &image_views[i]);
            if (result != VK_SUCCESS) return check(result, "vkCreateImageView");
        }
        return Result<void>::success();
    }

    Result<void> create_render_pass() {
        VkAttachmentDescription color{};
        color.format = swapchain_format;
        color.samples = VK_SAMPLE_COUNT_1_BIT;
        color.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        color.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        color.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        color.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        color.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        color.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkAttachmentReference color_reference{};
        color_reference.attachment = 0;
        color_reference.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkSubpassDescription subpass{};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &color_reference;

        VkSubpassDependency dependency{};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

        VkRenderPassCreateInfo create{};
        create.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        create.attachmentCount = 1;
        create.pAttachments = &color;
        create.subpassCount = 1;
        create.pSubpasses = &subpass;
        create.dependencyCount = 1;
        create.pDependencies = &dependency;
        return check(vkCreateRenderPass(device, &create, nullptr, &render_pass), "vkCreateRenderPass");
    }

    Result<void> create_graphics_pipeline() {
        auto vertex_code = read_spirv(vertex_shader_path);
        if (!vertex_code) return Result<void>::failure(vertex_code.error());
        auto fragment_code = read_spirv(fragment_shader_path);
        if (!fragment_code) return Result<void>::failure(fragment_code.error());
        auto vertex_shader = create_shader_module(vertex_code.value(), "vkCreateShaderModule(vertex)");
        if (!vertex_shader) return Result<void>::failure(vertex_shader.error());
        auto fragment_shader = create_shader_module(fragment_code.value(), "vkCreateShaderModule(fragment)");
        if (!fragment_shader) {
            vkDestroyShaderModule(device, vertex_shader.value(), nullptr);
            return Result<void>::failure(fragment_shader.error());
        }

        VkPipelineShaderStageCreateInfo vertex_stage{};
        vertex_stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        vertex_stage.stage = VK_SHADER_STAGE_VERTEX_BIT;
        vertex_stage.module = vertex_shader.value();
        vertex_stage.pName = "main";
        VkPipelineShaderStageCreateInfo fragment_stage{};
        fragment_stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        fragment_stage.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        fragment_stage.module = fragment_shader.value();
        fragment_stage.pName = "main";
        const std::array<VkPipelineShaderStageCreateInfo, 2> stages{vertex_stage, fragment_stage};

        VkVertexInputBindingDescription binding{};
        binding.binding = 0;
        binding.stride = sizeof(Vertex);
        binding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        std::array<VkVertexInputAttributeDescription, 2> attributes{};
        attributes[0] = {0, 0, VK_FORMAT_R32G32_SFLOAT, static_cast<std::uint32_t>(offsetof(Vertex, position))};
        attributes[1] = {1, 0, VK_FORMAT_R32G32B32_SFLOAT, static_cast<std::uint32_t>(offsetof(Vertex, color))};
        VkPipelineVertexInputStateCreateInfo vertex_input{};
        vertex_input.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        vertex_input.vertexBindingDescriptionCount = 1;
        vertex_input.pVertexBindingDescriptions = &binding;
        vertex_input.vertexAttributeDescriptionCount = static_cast<std::uint32_t>(attributes.size());
        vertex_input.pVertexAttributeDescriptions = attributes.data();

        VkPipelineInputAssemblyStateCreateInfo assembly{};
        assembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        assembly.primitiveRestartEnable = VK_FALSE;

        VkPipelineViewportStateCreateInfo viewport{};
        viewport.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewport.viewportCount = 1;
        viewport.scissorCount = 1;

        VkPipelineRasterizationStateCreateInfo raster{};
        raster.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        raster.depthClampEnable = VK_FALSE;
        raster.rasterizerDiscardEnable = VK_FALSE;
        raster.polygonMode = VK_POLYGON_MODE_FILL;
        raster.lineWidth = 1.0f;
        raster.cullMode = VK_CULL_MODE_NONE;
        raster.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
        raster.depthBiasEnable = VK_FALSE;

        VkPipelineMultisampleStateCreateInfo multisample{};
        multisample.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        multisample.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

        VkPipelineColorBlendAttachmentState blend_attachment{};
        blend_attachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        blend_attachment.blendEnable = VK_FALSE;
        VkPipelineColorBlendStateCreateInfo blend{};
        blend.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        blend.logicOpEnable = VK_FALSE;
        blend.attachmentCount = 1;
        blend.pAttachments = &blend_attachment;

        const std::array<VkDynamicState, 2> dynamic_states{VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
        VkPipelineDynamicStateCreateInfo dynamic{};
        dynamic.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        dynamic.dynamicStateCount = static_cast<std::uint32_t>(dynamic_states.size());
        dynamic.pDynamicStates = dynamic_states.data();

        VkPipelineLayoutCreateInfo layout{};
        layout.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        VkResult result = vkCreatePipelineLayout(device, &layout, nullptr, &pipeline_layout);
        if (result != VK_SUCCESS) {
            vkDestroyShaderModule(device, fragment_shader.value(), nullptr);
            vkDestroyShaderModule(device, vertex_shader.value(), nullptr);
            return check(result, "vkCreatePipelineLayout");
        }

        VkGraphicsPipelineCreateInfo create{};
        create.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        create.stageCount = static_cast<std::uint32_t>(stages.size());
        create.pStages = stages.data();
        create.pVertexInputState = &vertex_input;
        create.pInputAssemblyState = &assembly;
        create.pViewportState = &viewport;
        create.pRasterizationState = &raster;
        create.pMultisampleState = &multisample;
        create.pColorBlendState = &blend;
        create.pDynamicState = &dynamic;
        create.layout = pipeline_layout;
        create.renderPass = render_pass;
        create.subpass = 0;
        result = vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &create, nullptr, &pipeline);
        vkDestroyShaderModule(device, fragment_shader.value(), nullptr);
        vkDestroyShaderModule(device, vertex_shader.value(), nullptr);
        if (result != VK_SUCCESS) return check(result, "vkCreateGraphicsPipelines");
        return Result<void>::success();
    }

    Result<void> create_framebuffers() {
        framebuffers.resize(image_views.size(), VK_NULL_HANDLE);
        for (std::size_t i = 0; i < image_views.size(); ++i) {
            VkFramebufferCreateInfo create{};
            create.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
            create.renderPass = render_pass;
            create.attachmentCount = 1;
            create.pAttachments = &image_views[i];
            create.width = swapchain_extent.width;
            create.height = swapchain_extent.height;
            create.layers = 1;
            const VkResult result = vkCreateFramebuffer(device, &create, nullptr, &framebuffers[i]);
            if (result != VK_SUCCESS) return check(result, "vkCreateFramebuffer");
        }
        return Result<void>::success();
    }

    Result<void> create_command_buffers() {
        VkCommandPoolCreateInfo pool{};
        pool.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        pool.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        pool.queueFamilyIndex = graphics_family;
        VkResult result = vkCreateCommandPool(device, &pool, nullptr, &command_pool);
        if (result != VK_SUCCESS) return check(result, "vkCreateCommandPool");

        command_buffers.resize(framebuffers.size(), VK_NULL_HANDLE);
        VkCommandBufferAllocateInfo allocate{};
        allocate.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocate.commandPool = command_pool;
        allocate.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocate.commandBufferCount = static_cast<std::uint32_t>(command_buffers.size());
        result = vkAllocateCommandBuffers(device, &allocate, command_buffers.data());
        if (result != VK_SUCCESS) {
            command_buffers.clear();
            return check(result, "vkAllocateCommandBuffers");
        }
        return Result<void>::success();
    }

    Result<void> create_swapchain_semaphores() {
        render_finished.resize(swapchain_images.size(), VK_NULL_HANDLE);
        for (auto& semaphore : render_finished) {
            VkSemaphoreCreateInfo create{};
            create.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
            const VkResult result = vkCreateSemaphore(device, &create, nullptr, &semaphore);
            if (result != VK_SUCCESS) return check(result, "vkCreateSemaphore(render-finished)");
        }
        images_in_flight.assign(swapchain_images.size(), VK_NULL_HANDLE);
        return Result<void>::success();
    }

    Result<void> create_frame_sync() {
        VkSemaphoreCreateInfo semaphore{};
        semaphore.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        VkFenceCreateInfo fence{};
        fence.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fence.flags = VK_FENCE_CREATE_SIGNALED_BIT;
        for (std::uint32_t i = 0; i < frames_in_flight; ++i) {
            VkResult result = vkCreateSemaphore(device, &semaphore, nullptr, &image_available[i]);
            if (result != VK_SUCCESS) return check(result, "vkCreateSemaphore(image-available)");
            result = vkCreateFence(device, &fence, nullptr, &in_flight_fences[i]);
            if (result != VK_SUCCESS) return check(result, "vkCreateFence(in-flight)");
        }
        return Result<void>::success();
    }

    Result<void> record_command_buffer(std::uint32_t image_index) {
        VkCommandBuffer command = command_buffers[image_index];
        VkResult result = vkResetCommandBuffer(command, 0);
        if (result != VK_SUCCESS) return check(result, "vkResetCommandBuffer");
        VkCommandBufferBeginInfo begin{};
        begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        result = vkBeginCommandBuffer(command, &begin);
        if (result != VK_SUCCESS) return check(result, "vkBeginCommandBuffer");

        VkClearValue clear{};
        clear.color = {{0.035f, 0.045f, 0.075f, 1.0f}};
        VkRenderPassBeginInfo render{};
        render.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        render.renderPass = render_pass;
        render.framebuffer = framebuffers[image_index];
        render.renderArea.offset = {0, 0};
        render.renderArea.extent = swapchain_extent;
        render.clearValueCount = 1;
        render.pClearValues = &clear;
        vkCmdBeginRenderPass(command, &render, VK_SUBPASS_CONTENTS_INLINE);
        vkCmdBindPipeline(command, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        VkViewport viewport{};
        viewport.x = 0.0f;
        viewport.y = 0.0f;
        viewport.width = static_cast<float>(swapchain_extent.width);
        viewport.height = static_cast<float>(swapchain_extent.height);
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;
        vkCmdSetViewport(command, 0, 1, &viewport);
        VkRect2D scissor{};
        scissor.offset = {0, 0};
        scissor.extent = swapchain_extent;
        vkCmdSetScissor(command, 0, 1, &scissor);
        const VkDeviceSize offset = 0;
        vkCmdBindVertexBuffers(command, 0, 1, &vertex_buffer, &offset);
        vkCmdDraw(command, static_cast<std::uint32_t>(triangle_vertices.size()), 1, 0, 0);
        vkCmdEndRenderPass(command);
        result = vkEndCommandBuffer(command);
        if (result != VK_SUCCESS) return check(result, "vkEndCommandBuffer");
        return Result<void>::success();
    }

    void destroy_swapchain_resources() noexcept {
        if (device == VK_NULL_HANDLE) return;
        if (!command_buffers.empty() && command_pool != VK_NULL_HANDLE) {
            vkFreeCommandBuffers(device, command_pool, static_cast<std::uint32_t>(command_buffers.size()), command_buffers.data());
            command_buffers.clear();
        }
        if (command_pool != VK_NULL_HANDLE) {
            vkDestroyCommandPool(device, command_pool, nullptr);
            command_pool = VK_NULL_HANDLE;
        }
        for (VkFramebuffer framebuffer : framebuffers) if (framebuffer != VK_NULL_HANDLE) vkDestroyFramebuffer(device, framebuffer, nullptr);
        framebuffers.clear();
        if (pipeline != VK_NULL_HANDLE) { vkDestroyPipeline(device, pipeline, nullptr); pipeline = VK_NULL_HANDLE; }
        if (pipeline_layout != VK_NULL_HANDLE) { vkDestroyPipelineLayout(device, pipeline_layout, nullptr); pipeline_layout = VK_NULL_HANDLE; }
        if (render_pass != VK_NULL_HANDLE) { vkDestroyRenderPass(device, render_pass, nullptr); render_pass = VK_NULL_HANDLE; }
        for (VkImageView view : image_views) if (view != VK_NULL_HANDLE) vkDestroyImageView(device, view, nullptr);
        image_views.clear();
        for (VkSemaphore semaphore : render_finished) if (semaphore != VK_NULL_HANDLE) vkDestroySemaphore(device, semaphore, nullptr);
        render_finished.clear();
        images_in_flight.clear();
        if (swapchain != VK_NULL_HANDLE) { vkDestroySwapchainKHR(device, swapchain, nullptr); swapchain = VK_NULL_HANDLE; }
        swapchain_images.clear();
    }

    Result<void> create_swapchain_resources() {
        VkSurfaceCapabilitiesKHR capabilities{};
        VkResult result = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physical_device, surface, &capabilities);
        if (result != VK_SUCCESS) return check(result, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
        if ((capabilities.supportedUsageFlags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) == 0) {
            return fail(ErrorCode::GraphicsFailure, "The presentation surface cannot be used as a color attachment", "create_swapchain_resources");
        }

        std::uint32_t format_count = 0;
        result = vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device, surface, &format_count, nullptr);
        if (result != VK_SUCCESS) return check(result, "vkGetPhysicalDeviceSurfaceFormatsKHR(count)");
        if (format_count == 0) return fail(ErrorCode::GraphicsFailure, "The presentation surface exposes no formats", "create_swapchain_resources");
        std::vector<VkSurfaceFormatKHR> formats(format_count);
        result = vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device, surface, &format_count, formats.data());
        if (result != VK_SUCCESS) return check(result, "vkGetPhysicalDeviceSurfaceFormatsKHR(list)");

        std::uint32_t mode_count = 0;
        result = vkGetPhysicalDeviceSurfacePresentModesKHR(physical_device, surface, &mode_count, nullptr);
        if (result != VK_SUCCESS) return check(result, "vkGetPhysicalDeviceSurfacePresentModesKHR(count)");
        std::vector<VkPresentModeKHR> modes(mode_count);
        result = vkGetPhysicalDeviceSurfacePresentModesKHR(physical_device, surface, &mode_count, modes.data());
        if (result != VK_SUCCESS) return check(result, "vkGetPhysicalDeviceSurfacePresentModesKHR(list)");

        VkSurfaceFormatKHR selected_format = formats.front();
        if (formats.size() == 1 && formats.front().format == VK_FORMAT_UNDEFINED) {
            selected_format = {VK_FORMAT_B8G8R8A8_SRGB, formats.front().colorSpace};
        } else {
            const auto preferred = std::find_if(formats.begin(), formats.end(), [](const auto& format) {
                return format.format == VK_FORMAT_B8G8R8A8_SRGB && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
            });
            if (preferred != formats.end()) selected_format = *preferred;
        }
        VkPresentModeKHR present_mode = VK_PRESENT_MODE_FIFO_KHR;
        if (std::find(modes.begin(), modes.end(), VK_PRESENT_MODE_MAILBOX_KHR) != modes.end()) present_mode = VK_PRESENT_MODE_MAILBOX_KHR;

        int drawable_width = 0;
        int drawable_height = 0;
        (void)SDL_GetWindowSizeInPixels(window, &drawable_width, &drawable_height);
        if (drawable_width <= 0 || drawable_height <= 0) {
            suspended = true;
            return Result<void>::success();
        }
        VkExtent2D extent{};
        if (capabilities.currentExtent.width != std::numeric_limits<std::uint32_t>::max()) {
            extent = capabilities.currentExtent;
        } else {
            extent.width = std::clamp(static_cast<std::uint32_t>(drawable_width), capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
            extent.height = std::clamp(static_cast<std::uint32_t>(drawable_height), capabilities.minImageExtent.height, capabilities.maxImageExtent.height);
        }
        // Some window systems report a zero currentExtent while minimizing even
        // when the last SDL drawable query still returned a non-zero size.
        if (extent.width == 0 || extent.height == 0) {
            suspended = true;
            resize_pending = true;
            return Result<void>::success();
        }

        std::uint32_t image_count = capabilities.minImageCount + 1;
        if (capabilities.maxImageCount > 0 && image_count > capabilities.maxImageCount) image_count = capabilities.maxImageCount;
        VkCompositeAlphaFlagBitsKHR composite = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        if ((capabilities.supportedCompositeAlpha & composite) == 0) {
            constexpr std::array<VkCompositeAlphaFlagBitsKHR, 3> alternatives{
                VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR,
                VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR,
                VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR
            };
            for (const auto option : alternatives) {
                if ((capabilities.supportedCompositeAlpha & option) != 0) { composite = option; break; }
            }
        }

        const std::array<std::uint32_t, 2> queue_families{graphics_family, present_family};
        VkSwapchainCreateInfoKHR create{};
        create.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        create.surface = surface;
        create.minImageCount = image_count;
        create.imageFormat = selected_format.format;
        create.imageColorSpace = selected_format.colorSpace;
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
        create.preTransform = capabilities.currentTransform;
        create.compositeAlpha = composite;
        create.presentMode = present_mode;
        create.clipped = VK_TRUE;
        result = vkCreateSwapchainKHR(device, &create, nullptr, &swapchain);
        if (result != VK_SUCCESS) return check(result, "vkCreateSwapchainKHR");
        swapchain_format = selected_format.format;
        swapchain_extent = extent;

        std::uint32_t actual_image_count = 0;
        result = vkGetSwapchainImagesKHR(device, swapchain, &actual_image_count, nullptr);
        if (result != VK_SUCCESS) return check(result, "vkGetSwapchainImagesKHR(count)");
        swapchain_images.resize(actual_image_count);
        result = vkGetSwapchainImagesKHR(device, swapchain, &actual_image_count, swapchain_images.data());
        if (result != VK_SUCCESS) return check(result, "vkGetSwapchainImagesKHR(list)");
        const char* present_mode_name = present_mode == VK_PRESENT_MODE_MAILBOX_KHR ? "MAILBOX" : "FIFO";
        MENGINE_LOG(LogLevel::Info, "vulkan.swapchain", "Created swapchain format=" +
            std::to_string(static_cast<int>(selected_format.format)) + ", colorSpace=" +
            std::to_string(static_cast<int>(selected_format.colorSpace)) + ", presentMode=" + present_mode_name +
            ", extent=" + std::to_string(extent.width) + "x" + std::to_string(extent.height) +
            ", images=" + std::to_string(actual_image_count));

        auto step = create_image_views(); if (!step) return step;
        step = create_render_pass(); if (!step) return step;
        step = create_graphics_pipeline(); if (!step) return step;
        step = create_framebuffers(); if (!step) return step;
        step = create_command_buffers(); if (!step) return step;
        step = create_swapchain_semaphores(); if (!step) return step;
        suspended = false;
        resize_pending = false;
        ++swapchain_generation;
        MENGINE_LOG(LogLevel::Info, "vulkan", "Swapchain and Vulkan 1.1 render-pass resources created; generation=" +
            std::to_string(swapchain_generation));
        return Result<void>::success();
    }

    Result<void> recreate_swapchain() {
        int width = 0;
        int height = 0;
        (void)SDL_GetWindowSizeInPixels(window, &width, &height);
        if (width <= 0 || height <= 0) {
            suspended = true;
            resize_pending = true;
            return Result<void>::success();
        }
        // Deliberate safe point: all resources referenced by the old swapchain are
        // destroyed synchronously here. Normal frame pacing uses per-frame fences.
        VkResult result = vkDeviceWaitIdle(device);
        if (result != VK_SUCCESS) return check(result, "vkDeviceWaitIdle(swapchain recreation)");
        destroy_swapchain_resources();
        auto created = create_swapchain_resources();
        if (!created) return created;
        return Result<void>::success();
    }

    Result<void> initialize(SDL_Window* native_window, const EngineConfig& config) {
        window = native_window;
        swapchain_generation = 0;
        vertex_shader_path = config.vertex_shader_path;
        fragment_shader_path = config.fragment_shader_path;
        capability_report_path = config.capability_report_path;
        validation_requested = config.validation;
        gpu_preference = config.gpu_preference;
        preferred_device_uuid = config.preferred_device_uuid;
        if (validation_requested) {
            g_validation_errors.store(0, std::memory_order_relaxed);
            g_validation_warnings.store(0, std::memory_order_relaxed);
        }
        if (!window) return fail(ErrorCode::InvalidArgument, "A live SDL3 Vulkan window is required", "VulkanRenderer::initialize");
        if (vertex_shader_path.empty() || fragment_shader_path.empty()) return fail(ErrorCode::InvalidArgument, "Both compiled SPIR-V shader paths must be configured", "VulkanRenderer::initialize");

        auto step = create_instance(); if (!step) return step;
        const bool surface_created = SDL_Vulkan_CreateSurface(window, instance, nullptr, &surface);
        if (!surface_created) return fail(ErrorCode::GraphicsFailure, SDL_GetError(), "SDL_Vulkan_CreateSurface");
        step = select_physical_device(); if (!step) return step;
        step = create_logical_device(); if (!step) return step;
        step = create_vertex_buffer(); if (!step) return step;
        step = create_frame_sync(); if (!step) return step;
        step = create_swapchain_resources(); if (!step) return step;
        initialized = true;
        return Result<void>::success();
    }

    Result<void> render_frame() {
        if (!initialized) return fail(ErrorCode::NotInitialized, "Vulkan renderer is not initialized", "render_frame");
        int width = 0;
        int height = 0;
        (void)SDL_GetWindowSizeInPixels(window, &width, &height);
        if (width <= 0 || height <= 0) {
            suspended = true;
            resize_pending = true;
            return Result<void>::success();
        }
        if (resize_pending || swapchain == VK_NULL_HANDLE) {
            auto recreated = recreate_swapchain();
            if (!recreated || suspended) return recreated;
        }

        VkResult result = vkWaitForFences(device, 1, &in_flight_fences[current_frame], VK_TRUE, UINT64_MAX);
        if (result != VK_SUCCESS) return check(result, "vkWaitForFences(frame)");
        std::uint32_t image_index = 0;
        result = vkAcquireNextImageKHR(device, swapchain, UINT64_MAX, image_available[current_frame], VK_NULL_HANDLE, &image_index);
        if (result == VK_ERROR_OUT_OF_DATE_KHR) return recreate_swapchain();
        if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) return check(result, "vkAcquireNextImageKHR");
        const bool acquire_suboptimal = result == VK_SUBOPTIMAL_KHR;

        if (images_in_flight[image_index] != VK_NULL_HANDLE) {
            result = vkWaitForFences(device, 1, &images_in_flight[image_index], VK_TRUE, UINT64_MAX);
            if (result != VK_SUCCESS) return check(result, "vkWaitForFences(swapchain image)");
        }
        images_in_flight[image_index] = in_flight_fences[current_frame];
        auto recorded = record_command_buffer(image_index);
        if (!recorded) return recorded;

        const VkPipelineStageFlags wait_stage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        VkSubmitInfo submit{};
        submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submit.waitSemaphoreCount = 1;
        submit.pWaitSemaphores = &image_available[current_frame];
        submit.pWaitDstStageMask = &wait_stage;
        submit.commandBufferCount = 1;
        submit.pCommandBuffers = &command_buffers[image_index];
        submit.signalSemaphoreCount = 1;
        submit.pSignalSemaphores = &render_finished[image_index];
        result = vkResetFences(device, 1, &in_flight_fences[current_frame]);
        if (result != VK_SUCCESS) return check(result, "vkResetFences(frame)");
        result = vkQueueSubmit(graphics_queue, 1, &submit, in_flight_fences[current_frame]);
        if (result != VK_SUCCESS) return check(result, "vkQueueSubmit");

        VkPresentInfoKHR present{};
        present.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        present.waitSemaphoreCount = 1;
        present.pWaitSemaphores = &render_finished[image_index];
        present.swapchainCount = 1;
        present.pSwapchains = &swapchain;
        present.pImageIndices = &image_index;
        result = vkQueuePresentKHR(present_queue, &present);
        const bool recreate = acquire_suboptimal || result == VK_SUBOPTIMAL_KHR || result == VK_ERROR_OUT_OF_DATE_KHR || resize_pending;
        if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR && result != VK_ERROR_OUT_OF_DATE_KHR) return check(result, "vkQueuePresentKHR");
        current_frame = (current_frame + 1) % frames_in_flight;
        if (recreate) return recreate_swapchain();
        return Result<void>::success();
    }

    void shutdown() noexcept {
        if (device != VK_NULL_HANDLE) {
            // Shutdown is an intentional global retirement point: no command may
            // outlive the instance-owned objects destroyed below.
            (void)vkDeviceWaitIdle(device);
            destroy_swapchain_resources();
            if (vertex_buffer != VK_NULL_HANDLE) vkDestroyBuffer(device, vertex_buffer, nullptr);
            if (vertex_memory != VK_NULL_HANDLE) vkFreeMemory(device, vertex_memory, nullptr);
            vertex_buffer = VK_NULL_HANDLE;
            vertex_memory = VK_NULL_HANDLE;
            for (VkSemaphore semaphore : image_available) if (semaphore != VK_NULL_HANDLE) vkDestroySemaphore(device, semaphore, nullptr);
            for (VkFence fence : in_flight_fences) if (fence != VK_NULL_HANDLE) vkDestroyFence(device, fence, nullptr);
            image_available.fill(VK_NULL_HANDLE);
            in_flight_fences.fill(VK_NULL_HANDLE);
            vkDestroyDevice(device, nullptr);
            device = VK_NULL_HANDLE;
        }
        if (surface != VK_NULL_HANDLE && instance != VK_NULL_HANDLE) {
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
        physical_device = VK_NULL_HANDLE;
        graphics_queue = present_queue = VK_NULL_HANDLE;
        initialized = false;
        validation_enabled = false;
        suspended = false;
        resize_pending = false;
    }
};

VulkanRenderer::VulkanRenderer() : impl_(new Impl) {}
VulkanRenderer::~VulkanRenderer() { shutdown(); delete impl_; }

Result<void> VulkanRenderer::initialize(SDL_Window* window, const EngineConfig& config) {
    if (!impl_) return Result<void>::failure({ErrorCode::Internal, "Renderer implementation is unavailable", "VulkanRenderer::initialize"});
    if (impl_->instance != VK_NULL_HANDLE) return Result<void>::failure({ErrorCode::InvalidArgument, "Renderer has already been initialized", "VulkanRenderer::initialize"});
    auto result = impl_->initialize(window, config);
    if (!result) impl_->shutdown();
    return result;
}

Result<void> VulkanRenderer::render_frame() {
    if (!impl_) return Result<void>::failure({ErrorCode::Internal, "Renderer implementation is unavailable", "VulkanRenderer::render_frame"});
    return impl_->render_frame();
}

void VulkanRenderer::notify_resize() noexcept { if (impl_) impl_->resize_pending = true; }
std::uint64_t VulkanRenderer::swapchain_generation() const noexcept { return impl_ ? impl_->swapchain_generation : 0; }
bool VulkanRenderer::validation_enabled() const noexcept { return impl_ && impl_->validation_enabled; }
std::uint64_t VulkanRenderer::validation_error_count() const noexcept { return g_validation_errors.load(std::memory_order_relaxed); }
std::uint64_t VulkanRenderer::validation_warning_count() const noexcept { return g_validation_warnings.load(std::memory_order_relaxed); }
void VulkanRenderer::shutdown() noexcept { if (impl_) impl_->shutdown(); }

} // namespace mengine::graphics::vulkan
