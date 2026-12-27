#pragma once
#include <vulkan/vulkan.h>
#include <iostream>
#include <vector>

#define VK_CALL(x) \
	do { \
		VkResult err = x; \
		if (err) { \
			std::cerr << "[VULKAN ERROR] " << err << "\n"; \
			abort(); \
		} \
	} while (0)

VkImageView CreateImageView(VkDevice device, VkImage image, VkFormat format);
VkShaderModule CreateShaderModule(VkDevice device, const std::vector<char>& code);

void TransitionImageLayout(VkCommandBuffer cmd, VkImage image, VkImageLayout oldLayout, VkImageLayout newLayout);