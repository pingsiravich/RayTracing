#pragma once

#include "VulkanContext.h"

class VulkanTexture
{
	public:
		VulkanTexture(const VulkanContext& context, VkExtent2D extent, VkFormat format, VkImageUsageFlags usage);
		~VulkanTexture();

		VulkanTexture(const VulkanTexture& other) = delete;
		VulkanTexture& operator=(const VulkanTexture& other) = delete;
		VulkanTexture(VulkanTexture&& other) noexcept { Swap(other); };
		VulkanTexture& operator=(VulkanTexture&& other) noexcept { Swap(other); return *this; }

		void Upload(VkCommandBuffer cmd, VkBuffer staging) const;

		VkImage Handle() const { return m_Image; }
		VkImageView View() const { return m_View; }
		VkSampler Sampler() const { return m_Sampler; }
		VkExtent2D Extent() const { return m_Extent; }

	private:
		void Swap(VulkanTexture& other) noexcept;

		VkDevice m_Device = VK_NULL_HANDLE;
		VkImage m_Image = VK_NULL_HANDLE;
		VkDeviceMemory m_Memory = VK_NULL_HANDLE;
		VkImageView m_View = VK_NULL_HANDLE;
		VkSampler m_Sampler = VK_NULL_HANDLE;
		VkExtent2D m_Extent{};
};
