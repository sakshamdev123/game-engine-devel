#pragma once

#include "mengine/rendering/device.hpp"
#include "mengine/rendering/resource.hpp"

#include <chrono>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace mengine::rendering {

// Platform-supplied, backend-neutral surface. Native window/display objects
// remain owned by the platform adapter and are never included in public RHI headers.
class IPlatformSurface {
public:
    virtual ~IPlatformSurface() = default;
    [[nodiscard]] virtual std::string_view platform_id() const noexcept = 0;
    [[nodiscard]] virtual bool supports_backend(BackendId backend) const noexcept = 0;
};

enum class PresentStatus : std::uint8_t { Presented, Suboptimal, OutOfDate, SurfaceLost, Suspended };

struct PresentationInfo {
    std::uint64_t frame_id{};
    std::uint64_t target_generation{};
};

struct AcquiredImage {
    std::uint32_t image_index{};
    std::uint64_t generation{};
    TextureHandle image{};
    TextureViewHandle view{};
    bool suboptimal{};
};

class IPresentationTarget {
public:
    virtual ~IPresentationTarget() = default;
    [[nodiscard]] virtual BackendId backend() const noexcept = 0;
    [[nodiscard]] virtual RhiResult<PresentStatus> present(const PresentationInfo& info) = 0;
};


struct SurfaceFormatDescription {
    PixelFormat format{PixelFormat::Unknown};
    std::string color_space;
};

struct PresentationSurfaceCapabilities {
    bool available{};
    std::uint32_t min_image_count{};
    std::uint32_t max_image_count{}; // zero means no explicit maximum
    std::uint32_t current_width{};   // zero/undefined when the platform controls extent
    std::uint32_t current_height{};
    std::uint32_t min_width{};
    std::uint32_t min_height{};
    std::uint32_t max_width{};
    std::uint32_t max_height{};
    bool color_attachment_usage{};
    std::vector<SurfaceFormatDescription> formats;
    std::vector<std::string> present_modes;
    std::vector<std::uint32_t> presentation_queue_logical_ids;
};

class IPresentationCapabilities : public IDeviceExtension {
public:
    [[nodiscard]] virtual const PresentationSurfaceCapabilities& surface_capabilities() const noexcept = 0;
};

// Only backends with explicit image acquisition expose this typed extension.
// Context- and browser-managed presentation targets do not emulate swapchains.
class IExplicitSwapchain : public IDeviceExtension, public IPresentationTarget {
public:
    [[nodiscard]] virtual RhiResult<AcquiredImage> acquire_next_image(
        std::chrono::nanoseconds timeout) = 0;
    [[nodiscard]] virtual std::uint64_t generation() const noexcept = 0;
    [[nodiscard]] virtual std::uint32_t image_count() const noexcept = 0;
};

} // namespace mengine::rendering
