#pragma once

#include "Vulkan/VulkanContext.h"

class ImGuiLayer
{
	public:
		ImGuiLayer(const VulkanContext& ctx, const Window& window, VkRenderPass renderPass);
		~ImGuiLayer();

		void BeginFrame();
		void Record(VkCommandBuffer cmd);
};
