#pragma once

#include "mengine/rendering/presentation.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <string>
#include <vector>

namespace mengine::graphics::vulkan {

// Internal platform/backend bridge. This header is under src/ and is not
// installed; Vulkan handles never cross the public platform/RHI boundary.
class VulkanSurfaceProvider {
public:
    virtual ~VulkanSurfaceProvider() = default;
    [[nodiscard]] virtual bool vulkan_instance_extensions(
        std::vector<std::string>& extensions, std::string& error) const = 0;
    [[nodiscard]] virtual bool create_vulkan_surface(
        VkInstance instance, VkSurfaceKHR& surface, std::string& error) const = 0;
    virtual void drawable_size_pixels(std::uint32_t& width, std::uint32_t& height) const noexcept = 0;
};

} // namespace mengine::graphics::vulkan
