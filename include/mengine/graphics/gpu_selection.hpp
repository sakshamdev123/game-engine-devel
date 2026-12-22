#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace mengine::graphics {

// Vendor-neutral selection policy. The renderer only requires Vulkan 1.1,
// VK_KHR_swapchain, surface formats/modes, and graphics + presentation queues.
enum class GpuPreference {
    Automatic,
    PreferIntegrated,
    PreferDiscrete,
    PreferSoftware
};

enum class GpuKind {
    Other,
    Integrated,
    Discrete,
    Virtual,
    Cpu
};

struct PhysicalDeviceCandidate {
    std::string name;
    std::string device_uuid; // 32 lowercase hexadecimal digits when available
    std::string driver_name;
    std::string driver_info;
    std::uint32_t vendor_id{};
    std::uint32_t device_id{};
    std::uint32_t api_version{}; // Vulkan packed API version
    GpuKind kind{GpuKind::Other};
    bool has_swapchain_extension{};
    bool has_surface_formats{};
    bool has_present_modes{};
    bool supports_color_attachment{};
    bool has_graphics_queue{};
    bool has_presentation_queue{};
    bool has_graphics_and_presentation_queue{};
    std::uint32_t max_image_dimension_2d{};
    // Headless discovery requires graphics support but does not invent or
    // require a presentation capability. M1/windowed callers keep the default.
    bool presentation_required{true};
    // Small tie-breaker used by DeviceRequest::Preferred feature requirements.
    // Hardware preference class remains the primary GPU ranking policy.
    int preferred_feature_score{};
};


struct QueueFamilyCandidate {
    std::uint32_t family_index{};
    std::uint32_t queue_count{};
    bool graphics{};
    bool compute{};
    bool transfer{};
    bool presentation{};
    std::uint32_t timestamp_valid_bits{};
};

struct QueueFamilySelection {
    std::optional<std::uint32_t> graphics_family;
    std::optional<std::uint32_t> presentation_family;
    std::optional<std::uint32_t> compute_family;
    std::optional<std::uint32_t> transfer_family;
    bool graphics_and_presentation_alias{};

    [[nodiscard]] bool valid_for_presentation() const noexcept {
        return graphics_family.has_value() && presentation_family.has_value();
    }
};

// Deterministic queue-family policy shared by the M1 direct renderer and M2
// Vulkan adapter. Prefer one family for graphics+present, otherwise preserve
// independent graphics/presentation families. Dedicated transfer is preferred.
[[nodiscard]] inline QueueFamilySelection select_queue_families(
    const std::vector<QueueFamilyCandidate>& families) noexcept {
    QueueFamilySelection selected;
    const auto usable = [](const QueueFamilyCandidate& family) { return family.queue_count > 0; };

    for (const auto& family : families) {
        if (usable(family) && family.graphics && family.presentation) {
            selected.graphics_family = family.family_index;
            selected.presentation_family = family.family_index;
            selected.graphics_and_presentation_alias = true;
            break;
        }
    }
    if (!selected.graphics_family) {
        for (const auto& family : families) {
            if (usable(family) && family.graphics) {
                selected.graphics_family = family.family_index;
                break;
            }
        }
    }
    if (!selected.presentation_family) {
        for (const auto& family : families) {
            if (usable(family) && family.presentation) {
                selected.presentation_family = family.family_index;
                break;
            }
        }
    }
    if (selected.graphics_family) {
        for (const auto& family : families) {
            if (family.family_index == *selected.graphics_family && usable(family) && family.compute) {
                selected.compute_family = family.family_index;
                break;
            }
        }
    }
    if (!selected.compute_family) {
        for (const auto& family : families) {
            if (usable(family) && family.compute) {
                selected.compute_family = family.family_index;
                break;
            }
        }
    }
    for (const auto& family : families) {
        if (usable(family) && family.transfer && !family.graphics && !family.compute) {
            selected.transfer_family = family.family_index;
            break;
        }
    }
    if (!selected.transfer_family) {
        for (const auto& family : families) {
            if (usable(family) && family.transfer) {
                selected.transfer_family = family.family_index;
                break;
            }
        }
    }
    return selected;
}

struct GpuSelectionOptions {
    GpuPreference preference{GpuPreference::Automatic};
    std::string preferred_device_uuid; // exact stable UUID match; never an index
};

struct GpuSelectionResult {
    std::size_t candidate_index{};
    int score{};
    std::string decision;
};

inline constexpr std::uint32_t vulkan_1_1_api_version = (1u << 22u) | (1u << 12u);

[[nodiscard]] inline bool gpu_candidate_compatible(const PhysicalDeviceCandidate& candidate) noexcept {
    if (candidate.api_version < vulkan_1_1_api_version || !candidate.has_graphics_queue) return false;
    if (!candidate.presentation_required) return true;
    return candidate.has_swapchain_extension && candidate.has_surface_formats &&
           candidate.has_present_modes && candidate.supports_color_attachment &&
           candidate.has_presentation_queue;
}

[[nodiscard]] inline std::optional<GpuSelectionResult> select_gpu_device(
    const std::vector<PhysicalDeviceCandidate>& candidates,
    const GpuSelectionOptions& options = {}) {
    if (!options.preferred_device_uuid.empty()) {
        for (std::size_t i = 0; i < candidates.size(); ++i) {
            const auto& candidate = candidates[i];
            if (candidate.device_uuid == options.preferred_device_uuid && gpu_candidate_compatible(candidate)) {
                return GpuSelectionResult{i, 1000000, "selected by exact Vulkan device UUID"};
            }
        }
        return std::nullopt;
    }

    std::optional<GpuSelectionResult> best;
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        const auto& candidate = candidates[i];
        if (!gpu_candidate_compatible(candidate)) continue;

        int score = 0;
        switch (options.preference) {
        case GpuPreference::Automatic:
            switch (candidate.kind) {
            case GpuKind::Discrete: score += 6000; break;
            case GpuKind::Integrated: score += 5000; break;
            case GpuKind::Virtual: score += 2500; break;
            case GpuKind::Other: score += 2000; break;
            case GpuKind::Cpu: score += 1000; break;
            }
            break;
        case GpuPreference::PreferIntegrated:
            switch (candidate.kind) {
            case GpuKind::Integrated: score += 6000; break;
            case GpuKind::Discrete: score += 5000; break;
            case GpuKind::Virtual: score += 2500; break;
            case GpuKind::Other: score += 2000; break;
            case GpuKind::Cpu: score += 1000; break;
            }
            break;
        case GpuPreference::PreferDiscrete:
            switch (candidate.kind) {
            case GpuKind::Discrete: score += 6000; break;
            case GpuKind::Integrated: score += 5000; break;
            case GpuKind::Virtual: score += 2500; break;
            case GpuKind::Other: score += 2000; break;
            case GpuKind::Cpu: score += 1000; break;
            }
            break;
        case GpuPreference::PreferSoftware:
            switch (candidate.kind) {
            case GpuKind::Cpu: score += 6000; break;
            case GpuKind::Virtual: score += 5000; break;
            case GpuKind::Other: score += 2500; break;
            case GpuKind::Integrated: score += 2000; break;
            case GpuKind::Discrete: score += 1000; break;
            }
            break;
        }
        if (candidate.has_graphics_and_presentation_queue) score += 250;
        score += static_cast<int>(candidate.max_image_dimension_2d / 1024u);
        if (candidate.preferred_feature_score > 0) score += candidate.preferred_feature_score * 10;
        if (!best || score > best->score) {
            std::string reason;
            if (candidate.kind == GpuKind::Discrete && options.preference != GpuPreference::PreferIntegrated) {
                reason = "preferred discrete GPU under vendor-neutral ranking";
            } else if (candidate.kind == GpuKind::Integrated && options.preference == GpuPreference::PreferIntegrated) {
                reason = "preferred integrated GPU by configuration";
            } else if (candidate.kind == GpuKind::Integrated) {
                reason = "compatible integrated GPU selected; no higher-ranked compatible device";
            } else if (candidate.kind == GpuKind::Cpu && options.preference == GpuPreference::PreferSoftware) {
                reason = "CPU Vulkan implementation explicitly preferred for software rendering";
            } else if (candidate.kind == GpuKind::Cpu) {
                reason = "CPU Vulkan implementation selected as a software-rendering fallback";
            } else {
                reason = "highest-ranked compatible Vulkan 1.1 device";
            }
            best = GpuSelectionResult{i, score, std::move(reason)};
        }
    }
    return best;
}

} // namespace mengine::graphics
