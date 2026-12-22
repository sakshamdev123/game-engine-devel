#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace mengine::graphics::vulkan {

struct CapabilityQueueFamily {
    std::uint32_t index{};
    std::uint32_t queue_count{};
    bool graphics{};
    bool compute{};
    bool transfer{};
    bool sparse_binding{};
    bool presentation{};
    std::uint32_t timestamp_valid_bits{};
    double timestamp_period_nanoseconds{};
    std::optional<std::uint32_t> logical_queue_id;
};

struct CapabilityFormat {
    std::string name;
    std::int32_t native_format{};
    std::vector<std::string> supported_usages;
    std::vector<std::uint32_t> sample_counts;
    std::uint32_t linear_tiling_features_raw{};
    std::uint32_t optimal_tiling_features_raw{};
    std::uint32_t buffer_features_raw{};
};

struct CapabilityMemoryType {
    std::uint32_t index{};
    std::uint32_t heap_index{};
    bool device_local{};
    bool host_visible{};
    bool host_coherent{};
    bool host_cached{};
    bool lazily_allocated{};
};

struct CapabilityMemoryHeap {
    std::uint32_t index{};
    std::uint64_t size_bytes{};
    bool device_local{};
};

struct CapabilityFeature {
    std::string name;
    bool supported{};
    bool requested{};
    bool enabled{};
    std::string explanation;
    std::string support_level{"unsupported"};
};

struct CapabilitySurfaceFormat {
    std::string format_name;
    std::int32_t native_format{};
    std::string color_space_name;
    std::int32_t native_color_space{};
};

struct CapabilitySurface {
    bool available{};
    std::uint32_t min_image_count{};
    std::uint32_t max_image_count{};
    std::optional<std::uint32_t> current_width;
    std::optional<std::uint32_t> current_height;
    std::uint32_t min_width{};
    std::uint32_t min_height{};
    std::uint32_t max_width{};
    std::uint32_t max_height{};
    std::vector<std::string> supported_usages;
    std::vector<CapabilitySurfaceFormat> formats;
    std::vector<std::string> present_modes;
    std::vector<std::uint32_t> presentation_queue_families;
};

struct CapabilityDevice {
    std::string name;
    std::uint32_t vendor_id{};
    std::uint32_t device_id{};
    std::string device_type;
    std::string device_uuid;
    std::uint32_t driver_version{};
    std::string driver_version_text;
    std::string driver_name;
    std::string driver_information;
    std::string api_version;
    std::uint32_t max_image_dimension_1d{};
    std::uint32_t max_image_dimension_2d{};
    std::uint32_t max_image_dimension_3d{};
    std::uint32_t max_image_array_layers{};
    std::uint32_t max_color_attachments{};
    std::uint32_t max_vertex_input_attributes{};
    std::uint32_t max_vertex_input_bindings{};
    std::uint32_t max_bound_descriptor_sets{};
    std::uint32_t max_uniform_buffer_range{};
    std::uint64_t min_uniform_buffer_offset_alignment{};
    std::uint64_t min_storage_buffer_offset_alignment{};
    std::uint64_t max_storage_buffer_range{};
    std::uint64_t min_texel_buffer_offset_alignment{};
    float max_sampler_anisotropy{};
    std::uint32_t color_sample_counts{};
    std::uint32_t depth_sample_counts{};
    std::optional<std::uint32_t> graphics_queue_family;
    std::optional<std::uint32_t> presentation_queue_family;
    std::optional<std::uint32_t> compute_queue_family;
    std::optional<std::uint32_t> transfer_queue_family;
    bool graphics_presentation_queue_alias{};
    std::vector<std::string> supported_extensions;
    std::vector<std::string> enabled_extensions;
    std::vector<CapabilityQueueFamily> queue_families;
    std::vector<CapabilityFormat> formats;
    std::vector<CapabilityMemoryType> memory_types;
    std::vector<CapabilityMemoryHeap> memory_heaps;
    std::vector<CapabilityFeature> features;
    CapabilitySurface surface;
    bool compatible{};
    std::vector<std::string> rejection_reasons;
    bool selected{};
};

struct CapabilityLayer {
    std::string name;
    std::uint32_t spec_version{};
    std::uint32_t implementation_version{};
    std::string description;
};

struct CapabilityPresentationSmoke {
    // created_and_destroyed means a real VkSwapchainKHR was created, its image
    // list queried, and the smoke-test object destroyed without submissions.
    std::string status{"not_requested"};
    std::string error;
    std::optional<std::uint32_t> width;
    std::optional<std::uint32_t> height;
    std::optional<std::uint32_t> image_count;
    std::string image_format;
    std::string color_space;
    std::string present_mode;
};

struct VulkanCapabilityReport {
    std::uint32_t schema_version{1};
    std::string schema_uri{"https://mengine.invalid/schemas/vulkan-capability-report-v1.json"};
    std::string engine_version;
    std::string build_identity;
    std::string run_id;
    std::string generated_at_utc;
    std::string backend{"Vulkan"};
    std::string loader_api_version;
    std::string instance_api_version_requested{"1.1.0"};
    std::vector<std::string> instance_extensions_available;
    std::vector<std::string> instance_extensions_enabled;
    std::vector<CapabilityLayer> validation_layers_available;
    std::vector<std::string> validation_layers_enabled;
    bool validation_enabled{};
    std::string validation_status{"not_requested"};
    bool surface_available{};
    std::string surface_platform;
    std::vector<CapabilityDevice> devices;
    std::optional<std::size_t> selected_device_index;
    std::string selection_preference{"automatic"};
    std::string selection_uuid_request;
    std::string selection_rationale;
    std::string logical_device_creation_status{"not_attempted"};
    std::string logical_device_creation_error;
    CapabilityPresentationSmoke presentation_swapchain_smoke;
    std::vector<std::string> inspection_failures;
};

[[nodiscard]] std::string capability_report_json(const VulkanCapabilityReport& report);

} // namespace mengine::graphics::vulkan
