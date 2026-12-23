#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace mengine::rendering {

// Backend identities are intentionally distinct. In particular, the desktop
// GL, GLES and WebGL profiles are not collapsed into one generic GL backend.
enum class BackendId : std::uint8_t {
    Unknown = 0,
    Vulkan,
    OpenGL46,
    OpenGLES3,
    WebGL2,
    WebGPU
};

struct ApiVersion {
    std::uint16_t major{};
    std::uint16_t minor{};
    std::uint16_t patch{};

    [[nodiscard]] constexpr bool at_least(ApiVersion other) const noexcept {
        if (major != other.major) return major > other.major;
        if (minor != other.minor) return minor > other.minor;
        return patch >= other.patch;
    }

    friend constexpr bool operator==(ApiVersion, ApiVersion) noexcept = default;
};

struct BackendProfile {
    BackendId backend{BackendId::Unknown};
    ApiVersion api_version{};
    std::string shader_profile;
};

[[nodiscard]] constexpr std::string_view backend_name(BackendId backend) noexcept {
    switch (backend) {
    case BackendId::Vulkan: return "Vulkan";
    case BackendId::OpenGL46: return "Desktop OpenGL 4.6";
    case BackendId::OpenGLES3: return "OpenGL ES 3.x";
    case BackendId::WebGL2: return "WebGL 2";
    case BackendId::WebGPU: return "WebGPU";
    case BackendId::Unknown: return "Unknown";
    }
    return "Unknown";
}

} // namespace mengine::rendering
