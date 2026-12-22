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
    PreferDiscrete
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
};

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
    return candidate.api_version >= vulkan_1_1_api_version &&
           candidate.has_swapchain_extension &&
           candidate.has_surface_formats &&
           candidate.has_present_modes &&
           candidate.supports_color_attachment &&
           candidate.has_graphics_queue &&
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
        }
        if (candidate.has_graphics_and_presentation_queue) score += 250;
        score += static_cast<int>(candidate.max_image_dimension_2d / 1024u);
        if (!best || score > best->score) {
            std::string reason;
            if (candidate.kind == GpuKind::Discrete && options.preference != GpuPreference::PreferIntegrated) {
                reason = "preferred discrete GPU under vendor-neutral ranking";
            } else if (candidate.kind == GpuKind::Integrated && options.preference == GpuPreference::PreferIntegrated) {
                reason = "preferred integrated GPU by configuration";
            } else if (candidate.kind == GpuKind::Integrated) {
                reason = "compatible integrated GPU selected; no higher-ranked compatible device";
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
