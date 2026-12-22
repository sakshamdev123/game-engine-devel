#include "vulkan_capability_report.hpp"

#include <iomanip>
#include <locale>
#include <sstream>

namespace mengine::graphics::vulkan {
namespace {

std::string quote(const std::string& value) {
    std::ostringstream out;
    out << '"';
    constexpr char hex[] = "0123456789abcdef";
    for (const char raw : value) {
        const auto ch = static_cast<unsigned char>(raw);
        switch (ch) {
        case '"': out << "\\\""; break;
        case '\\': out << "\\\\"; break;
        case '\b': out << "\\b"; break;
        case '\f': out << "\\f"; break;
        case '\n': out << "\\n"; break;
        case '\r': out << "\\r"; break;
        case '\t': out << "\\t"; break;
        default:
            if (ch < 0x20u) {
                out << "\\u00" << hex[(ch >> 4u) & 0x0fu] << hex[ch & 0x0fu];
            } else {
                out << static_cast<char>(ch);
            }
            break;
        }
    }
    out << '"';
    return out.str();
}

template <typename T>
void number_array(std::ostringstream& out, const std::vector<T>& values) {
    out << '[';
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i) out << ',';
        out << values[i];
    }
    out << ']';
}

void string_array(std::ostringstream& out, const std::vector<std::string>& values) {
    out << '[';
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i) out << ',';
        out << quote(values[i]);
    }
    out << ']';
}

void write_surface(std::ostringstream& out, const CapabilitySurface& surface) {
    out << "{\"available\":" << (surface.available ? "true" : "false")
        << ",\"min_image_count\":" << surface.min_image_count
        << ",\"max_image_count\":" << surface.max_image_count
        << ",\"current_extent\":{";
    out << "\"width\":";
    if (surface.current_width) out << *surface.current_width; else out << "null";
    out << ",\"height\":";
    if (surface.current_height) out << *surface.current_height; else out << "null";
    out << "},\"min_extent\":{" << "\"width\":" << surface.min_width
        << ",\"height\":" << surface.min_height << "},\"max_extent\":{"
        << "\"width\":" << surface.max_width << ",\"height\":" << surface.max_height
        << "},\"supported_usages\":";
    string_array(out, surface.supported_usages);
    out << ",\"formats\":[";
    for (std::size_t i = 0; i < surface.formats.size(); ++i) {
        if (i) out << ',';
        const auto& format = surface.formats[i];
        out << "{\"name\":" << quote(format.format_name)
            << ",\"native_format\":" << format.native_format
            << ",\"color_space\":" << quote(format.color_space_name)
            << ",\"native_color_space\":" << format.native_color_space << '}';
    }
    out << "],\"present_modes\":";
    string_array(out, surface.present_modes);
    out << ",\"presentation_queue_families\":";
    number_array(out, surface.presentation_queue_families);
    out << '}';
}

void write_device(std::ostringstream& out, const CapabilityDevice& device) {
    out << "{\"name\":" << quote(device.name)
        << ",\"vendor_id\":" << device.vendor_id
        << ",\"vendor_id_hex\":" << quote([&] { std::ostringstream s; s << "0x" << std::hex << device.vendor_id; return s.str(); }())
        << ",\"device_id\":" << device.device_id
        << ",\"device_id_hex\":" << quote([&] { std::ostringstream s; s << "0x" << std::hex << device.device_id; return s.str(); }())
        << ",\"device_type\":" << quote(device.device_type)
        << ",\"device_uuid\":";
    if (device.device_uuid.empty()) out << "null"; else out << quote(device.device_uuid);
    out << ",\"driver_version_raw\":" << device.driver_version
        << ",\"driver_version\":" << quote(device.driver_version_text)
        << ",\"driver_name\":";
    if (device.driver_name.empty()) out << "null"; else out << quote(device.driver_name);
    out << ",\"driver_information\":";
    if (device.driver_information.empty()) out << "null"; else out << quote(device.driver_information);
    out << ",\"api_version\":" << quote(device.api_version)
        << ",\"compatible\":" << (device.compatible ? "true" : "false")
        << ",\"selected\":" << (device.selected ? "true" : "false")
        << ",\"rejection_reasons\":";
    string_array(out, device.rejection_reasons);
    out << ",\"limits\":{"
        << "\"max_image_dimension_1d\":" << device.max_image_dimension_1d
        << ",\"max_image_dimension_2d\":" << device.max_image_dimension_2d
        << ",\"max_image_dimension_3d\":" << device.max_image_dimension_3d
        << ",\"max_image_array_layers\":" << device.max_image_array_layers
        << ",\"max_color_attachments\":" << device.max_color_attachments
        << ",\"max_vertex_input_attributes\":" << device.max_vertex_input_attributes
        << ",\"max_vertex_input_bindings\":" << device.max_vertex_input_bindings
        << ",\"max_bound_descriptor_sets\":" << device.max_bound_descriptor_sets
        << ",\"max_uniform_buffer_range\":" << device.max_uniform_buffer_range
        << ",\"min_uniform_buffer_offset_alignment\":" << device.min_uniform_buffer_offset_alignment
        << ",\"min_storage_buffer_offset_alignment\":" << device.min_storage_buffer_offset_alignment
        << ",\"max_storage_buffer_range\":" << device.max_storage_buffer_range
        << ",\"min_texel_buffer_offset_alignment\":" << device.min_texel_buffer_offset_alignment
        << ",\"max_sampler_anisotropy\":" << std::setprecision(9) << device.max_sampler_anisotropy
        << ",\"color_sample_counts_raw\":" << device.color_sample_counts
        << ",\"depth_sample_counts_raw\":" << device.depth_sample_counts << "},\"selected_queue_families\":{";
    out << "\"graphics\":";
    if (device.graphics_queue_family) out << *device.graphics_queue_family; else out << "null";
    out << ",\"presentation\":";
    if (device.presentation_queue_family) out << *device.presentation_queue_family; else out << "null";
    out << ",\"compute\":";
    if (device.compute_queue_family) out << *device.compute_queue_family; else out << "null";
    out << ",\"transfer\":";
    if (device.transfer_queue_family) out << *device.transfer_queue_family; else out << "null";
    out << ",\"graphics_presentation_alias\":" << (device.graphics_presentation_queue_alias ? "true" : "false")
        << "},\"extensions\":{";
    out << "\"supported\":";
    string_array(out, device.supported_extensions);
    out << ",\"enabled\":";
    string_array(out, device.enabled_extensions);
    out << "},\"queue_families\":[";
    for (std::size_t i = 0; i < device.queue_families.size(); ++i) {
        if (i) out << ',';
        const auto& queue = device.queue_families[i];
        out << "{\"index\":" << queue.index << ",\"queue_count\":" << queue.queue_count
            << ",\"graphics\":" << (queue.graphics ? "true" : "false")
            << ",\"compute\":" << (queue.compute ? "true" : "false")
            << ",\"transfer\":" << (queue.transfer ? "true" : "false")
            << ",\"sparse_binding\":" << (queue.sparse_binding ? "true" : "false")
            << ",\"presentation\":" << (queue.presentation ? "true" : "false")
            << ",\"timestamp_valid_bits\":" << queue.timestamp_valid_bits
            << ",\"timestamp_period_nanoseconds\":" << std::setprecision(12) << queue.timestamp_period_nanoseconds
            << ",\"logical_queue_id\":";
        if (queue.logical_queue_id) out << *queue.logical_queue_id; else out << "null";
        out << '}';
    }
    out << "],\"formats\":[";
    for (std::size_t i = 0; i < device.formats.size(); ++i) {
        if (i) out << ',';
        const auto& format = device.formats[i];
        out << "{\"name\":" << quote(format.name) << ",\"native_format\":" << format.native_format
            << ",\"supported_usages\":";
        string_array(out, format.supported_usages);
        out << ",\"sample_counts\":";
        number_array(out, format.sample_counts);
        out << ",\"linear_tiling_features_raw\":" << format.linear_tiling_features_raw
            << ",\"optimal_tiling_features_raw\":" << format.optimal_tiling_features_raw
            << ",\"buffer_features_raw\":" << format.buffer_features_raw << '}';
    }
    out << "],\"memory\":{" << "\"types\":[";
    for (std::size_t i = 0; i < device.memory_types.size(); ++i) {
        if (i) out << ',';
        const auto& item = device.memory_types[i];
        out << "{\"index\":" << item.index << ",\"heap_index\":" << item.heap_index
            << ",\"device_local\":" << (item.device_local ? "true" : "false")
            << ",\"host_visible\":" << (item.host_visible ? "true" : "false")
            << ",\"host_coherent\":" << (item.host_coherent ? "true" : "false")
            << ",\"host_cached\":" << (item.host_cached ? "true" : "false")
            << ",\"lazily_allocated\":" << (item.lazily_allocated ? "true" : "false") << '}';
    }
    out << "],\"heaps\":[";
    for (std::size_t i = 0; i < device.memory_heaps.size(); ++i) {
        if (i) out << ',';
        const auto& item = device.memory_heaps[i];
        out << "{\"index\":" << item.index << ",\"size_bytes\":" << item.size_bytes
            << ",\"device_local\":" << (item.device_local ? "true" : "false") << '}';
    }
    out << "]},\"features\":[";
    for (std::size_t i = 0; i < device.features.size(); ++i) {
        if (i) out << ',';
        const auto& feature = device.features[i];
        out << "{\"name\":" << quote(feature.name)
            << ",\"supported\":" << (feature.supported ? "true" : "false")
            << ",\"requested\":" << (feature.requested ? "true" : "false")
            << ",\"enabled\":" << (feature.enabled ? "true" : "false")
            << ",\"support_level\":" << quote(feature.support_level)
            << ",\"explanation\":" << quote(feature.explanation) << '}';
    }
    out << "],\"presentation\":";
    write_surface(out, device.surface);
    out << '}';
}

} // namespace

std::string capability_report_json(const VulkanCapabilityReport& report) {
    std::ostringstream out;
    // JSON numeric syntax is locale-independent (decimal point is always '.').
    out.imbue(std::locale::classic());
    out << "{\n\"schema_version\":" << report.schema_version
        << ",\"schema_uri\":" << quote(report.schema_uri)
        << ",\"metadata\":{" << "\"engine_version\":" << quote(report.engine_version)
        << ",\"build_identity\":" << quote(report.build_identity)
        << ",\"run_id\":" << quote(report.run_id)
        << ",\"generated_at_utc\":" << quote(report.generated_at_utc)
        << ",\"backend\":" << quote(report.backend) << "},\n\"instance\":{"
        << "\"loader_api_version\":" << quote(report.loader_api_version)
        << ",\"requested_api_version\":" << quote(report.instance_api_version_requested)
        << ",\"extensions_available\":";
    string_array(out, report.instance_extensions_available);
    out << ",\"extensions_enabled\":";
    string_array(out, report.instance_extensions_enabled);
    out << ",\"validation_layers_available\":[";
    for (std::size_t i = 0; i < report.validation_layers_available.size(); ++i) {
        if (i) out << ',';
        const auto& layer = report.validation_layers_available[i];
        out << "{\"name\":" << quote(layer.name) << ",\"spec_version_raw\":" << layer.spec_version
            << ",\"implementation_version\":" << layer.implementation_version
            << ",\"description\":" << quote(layer.description) << '}';
    }
    out << "],\"validation_layers_enabled\":";
    string_array(out, report.validation_layers_enabled);
    out << ",\"validation_enabled\":" << (report.validation_enabled ? "true" : "false")
        << ",\"validation_status\":" << quote(report.validation_status) << "},\n\"surface\":{"
        << "\"available\":" << (report.surface_available ? "true" : "false")
        << ",\"platform\":";
    if (report.surface_platform.empty()) out << "null"; else out << quote(report.surface_platform);
    out << "},\n\"selection\":{" << "\"preference\":" << quote(report.selection_preference)
        << ",\"requested_uuid\":";
    if (report.selection_uuid_request.empty()) out << "null"; else out << quote(report.selection_uuid_request);
    out << ",\"selected_device_index\":";
    if (report.selected_device_index) out << *report.selected_device_index; else out << "null";
    out << ",\"rationale\":";
    if (report.selection_rationale.empty()) out << "null"; else out << quote(report.selection_rationale);
    out << ",\"logical_device_creation_status\":" << quote(report.logical_device_creation_status)
        << ",\"logical_device_creation_error\":";
    if (report.logical_device_creation_error.empty()) out << "null"; else out << quote(report.logical_device_creation_error);
    out << "},\n\"presentation_swapchain_smoke\":{";
    const auto& smoke = report.presentation_swapchain_smoke;
    out << "\"status\":" << quote(smoke.status) << ",\"error\":";
    if (smoke.error.empty()) out << "null"; else out << quote(smoke.error);
    out << ",\"width\":";
    if (smoke.width) out << *smoke.width; else out << "null";
    out << ",\"height\":";
    if (smoke.height) out << *smoke.height; else out << "null";
    out << ",\"image_count\":";
    if (smoke.image_count) out << *smoke.image_count; else out << "null";
    out << ",\"image_format\":";
    if (smoke.image_format.empty()) out << "null"; else out << quote(smoke.image_format);
    out << ",\"color_space\":";
    if (smoke.color_space.empty()) out << "null"; else out << quote(smoke.color_space);
    out << ",\"present_mode\":";
    if (smoke.present_mode.empty()) out << "null"; else out << quote(smoke.present_mode);
    out << "},\n\"devices\":[";
    for (std::size_t i = 0; i < report.devices.size(); ++i) {
        if (i) out << ',';
        write_device(out, report.devices[i]);
    }
    out << "],\n\"inspection_failures\":";
    string_array(out, report.inspection_failures);
    out << "}\n";
    return out.str();
}

} // namespace mengine::graphics::vulkan
