#pragma once

#include <array>

#include "VulkanContext.h"

class Pipeline
{
	public:
		Pipeline(const VulkanContext& context, VkRenderPass renderPass, const std::string& vertShaderPath, const std::string& fragShaderPath, const std::vector<VkDescriptorSetLayoutBinding>& bindings);
		~Pipeline();

		Pipeline(Pipeline&& other) = delete;
		Pipeline& operator=(Pipeline&& other) = delete;

		void Bind(VkCommandBuffer cmd, VkDescriptorSet set) const;
		VkDescriptorSetLayout DescriptorSetLayout() const { return m_DescriptorSetLayout; }

	private:
		VkDevice m_Device = VK_NULL_HANDLE;
		VkDescriptorSetLayout m_DescriptorSetLayout = VK_NULL_HANDLE;
		VkPipeline m_Pipeline = VK_NULL_HANDLE;
		VkPipelineLayout m_Layout = VK_NULL_HANDLE;
};