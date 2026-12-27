#pragma once

#include <vulkan/vulkan.h>

constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 2;

struct FrameData
{
    VkCommandBuffer cmd = VK_NULL_HANDLE;
    VkSemaphore imageAvailableSemaphore = VK_NULL_HANDLE;
    VkFence inFlightFence = VK_NULL_HANDLE;
};