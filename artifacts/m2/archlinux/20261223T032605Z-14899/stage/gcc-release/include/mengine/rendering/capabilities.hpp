#pragma once

#include "mengine/rendering/backend.hpp"

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

namespace mengine::rendering {

enum class FeatureId : std::uint16_t {
    Rasterization,
    DepthStencil,
    TextureSampling,
    TextureArrays,
    InstancedDrawing,
    IndependentBlend,
    SamplerAnisotropy,
    ComputeCommands,
    StorageBuffers,
    StorageImages,
    IndirectDrawing,
    AsyncTransfer,
    ExplicitSwapchain,
    TimestampQueries,
    DebugLabels,
    NativeBackendAccess,
    ExternalMemoryInterop
};

enum class FeatureSupportLevel : std::uint8_t {
    Unsupported,
    Conditional,
    Supported
};

struct FeatureSupport {
    FeatureId feature{FeatureId::Rasterization};
    FeatureSupportLevel level{FeatureSupportLevel::Unsupported};
    bool enabled{};
    std::string explanation;
    std::vector<std::string> dependencies;

    // Support is a physical/backend capability. Enablement is a logical-device
    // decision made only after a DeviceRequest is evaluated and a device is created.
    [[nodiscard]] bool supported() const noexcept {
        return level == FeatureSupportLevel::Supported;
    }
    [[nodiscard]] bool usable() const noexcept { return supported() && enabled; }
};

enum class PixelFormat : std::uint16_t {
    Unknown,
    R8_UNorm,
    RG8_UNorm,
    RGBA8_UNorm,
    RGBA8_sRGB,
    BGRA8_UNorm,
    BGRA8_sRGB,
    R16_Float,
    RG16_Float,
    RGBA16_Float,
    R32_Float,
    RG32_Float,
    RGBA32_Float,
    D16_UNorm,
    D24_UNorm_S8_UInt,
    D32_Float,
    D32_Float_S8_UInt
};

enum class TextureUsage : std::uint32_t {
    None = 0,
    Sampled = 1u << 0u,
    ColorAttachment = 1u << 1u,
    DepthStencilAttachment = 1u << 2u,
    Storage = 1u << 3u,
    TransferSource = 1u << 4u,
    TransferDestination = 1u << 5u
};

[[nodiscard]] constexpr TextureUsage operator|(TextureUsage lhs, TextureUsage rhs) noexcept {
    return static_cast<TextureUsage>(static_cast<std::uint32_t>(lhs) | static_cast<std::uint32_t>(rhs));
}
[[nodiscard]] constexpr TextureUsage operator&(TextureUsage lhs, TextureUsage rhs) noexcept {
    return static_cast<TextureUsage>(static_cast<std::uint32_t>(lhs) & static_cast<std::uint32_t>(rhs));
}
[[nodiscard]] constexpr bool contains(TextureUsage set, TextureUsage value) noexcept {
    return (static_cast<std::uint32_t>(set) & static_cast<std::uint32_t>(value)) ==
           static_cast<std::uint32_t>(value);
}

enum class QueueIntent : std::uint8_t { Graphics, Compute, Transfer, Present };

enum class QueueCapability : std::uint8_t {
    None = 0,
    Graphics = 1u << 0u,
    Compute = 1u << 1u,
    Transfer = 1u << 2u,
    Presentation = 1u << 3u,
    TimestampQueries = 1u << 4u
};

[[nodiscard]] constexpr QueueCapability operator|(QueueCapability lhs, QueueCapability rhs) noexcept {
    return static_cast<QueueCapability>(static_cast<std::uint8_t>(lhs) | static_cast<std::uint8_t>(rhs));
}
[[nodiscard]] constexpr bool contains(QueueCapability set, QueueCapability value) noexcept {
    return (static_cast<std::uint8_t>(set) & static_cast<std::uint8_t>(value)) ==
           static_cast<std::uint8_t>(value);
}

struct QueueDescription {
    // Engine-owned identity. It is not a native queue-family/index value.
    std::uint32_t logical_id{};
    QueueCapability capabilities{QueueCapability::None};
    bool independently_ordered{};
    std::uint32_t timestamp_valid_bits{};
    double timestamp_period_nanoseconds{};
};

struct FormatUsageSupport {
    PixelFormat format{PixelFormat::Unknown};
    TextureUsage usages{TextureUsage::None};
    std::vector<std::uint32_t> sample_counts{1};
};

struct DeviceLimits {
    std::uint32_t max_texture_dimension_1d{};
    std::uint32_t max_texture_dimension_2d{};
    std::uint32_t max_texture_dimension_3d{};
    std::uint32_t max_texture_array_layers{};
    std::uint32_t max_color_attachments{};
    std::uint32_t max_vertex_attributes{};
    std::uint32_t max_vertex_bindings{};
    std::uint32_t max_bind_groups{};
    std::uint32_t max_bindings_per_group{};
    std::uint64_t min_uniform_buffer_offset_alignment{};
    std::uint64_t min_storage_buffer_offset_alignment{};
    std::uint64_t max_buffer_size{};
    std::uint64_t max_allocation_size{};
};

struct BackendCapabilities {
    BackendProfile profile{};
    std::vector<FeatureSupport> features;
    std::vector<QueueDescription> queues;
    std::vector<FormatUsageSupport> formats;
    DeviceLimits limits{};
    bool supports_separate_graphics_and_present{};
    bool supports_independent_queue_submission{};
    std::string capability_source{"runtime"};

    [[nodiscard]] const FeatureSupport* find_feature(FeatureId feature) const noexcept {
        const auto it = std::find_if(features.begin(), features.end(),
            [feature](const FeatureSupport& item) { return item.feature == feature; });
        return it == features.end() ? nullptr : &*it;
    }

    // `supports` answers whether the physical device advertises the capability.
    // Use `enabled`/FeatureSupport::usable after logical-device creation.
    [[nodiscard]] bool supports(FeatureId feature) const noexcept {
        const auto* item = find_feature(feature);
        return item != nullptr && item->supported();
    }

    [[nodiscard]] bool is_enabled(FeatureId feature) const noexcept {
        const auto* item = find_feature(feature);
        return item != nullptr && item->usable();
    }

    [[nodiscard]] const FormatUsageSupport* find_format(PixelFormat format) const noexcept {
        const auto it = std::find_if(formats.begin(), formats.end(),
            [format](const FormatUsageSupport& item) { return item.format == format; });
        return it == formats.end() ? nullptr : &*it;
    }

    [[nodiscard]] bool supports_format(PixelFormat format, TextureUsage usage,
                                        std::uint32_t sample_count = 1) const noexcept {
        const auto* item = find_format(format);
        if (item == nullptr || !contains(item->usages, usage)) return false;
        return std::find(item->sample_counts.begin(), item->sample_counts.end(), sample_count) !=
               item->sample_counts.end();
    }
};

enum class RequirementPriority : std::uint8_t { Optional, Preferred, Required };

struct FeatureRequirement {
    FeatureId feature{FeatureId::Rasterization};
    RequirementPriority priority{RequirementPriority::Required};
    std::string rationale;
};

struct FeatureRejection {
    FeatureId feature{FeatureId::Rasterization};
    RequirementPriority priority{RequirementPriority::Required};
    std::string reason;
};

struct FeatureValidationResult {
    std::vector<FeatureRejection> rejected;
    std::vector<FeatureId> unavailable_preferences;

    [[nodiscard]] bool requirements_satisfied() const noexcept {
        return std::none_of(rejected.begin(), rejected.end(), [](const FeatureRejection& rejection) {
            return rejection.priority == RequirementPriority::Required;
        });
    }
};

[[nodiscard]] inline FeatureValidationResult validate_feature_requirements(
    const BackendCapabilities& capabilities,
    const std::vector<FeatureRequirement>& requirements) {
    FeatureValidationResult result;
    for (const auto& requirement : requirements) {
        if (capabilities.supports(requirement.feature)) continue;
        const auto* support = capabilities.find_feature(requirement.feature);
        const std::string explanation = support == nullptr
            ? "feature was not reported by the selected backend"
            : (support->explanation.empty() ? "feature is not enabled or supported" : support->explanation);
        result.rejected.push_back({requirement.feature, requirement.priority, explanation});
        if (requirement.priority == RequirementPriority::Preferred ||
            requirement.priority == RequirementPriority::Optional) {
            result.unavailable_preferences.push_back(requirement.feature);
        }
    }
    return result;
}

} // namespace mengine::rendering
