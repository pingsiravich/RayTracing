#pragma once

#include "VulkanContext.h"

class Texture
{
	public:
		Texture(const VulkanContext& context, VkExtent2D extent, VkFormat format, VkImageUsageFlags usage);
		~Texture();

		Texture(const Texture& other) = delete;
		Texture& operator=(const Texture& other) = delete;
		Texture(Texture&& other) noexcept { Swap(other); };
		Texture& operator=(Texture&& other) noexcept { Swap(other); return *this; }

		void Upload(VkCommandBuffer cmd, VkBuffer staging) const;

		VkImage Handle() const { return m_Image; }
		VkImageView View() const { return m_View; }
		VkSampler Sampler() const { return m_Sampler; }
		VkExtent2D Extent() const { return m_Extent; }

	private:
		void Swap(Texture& other) noexcept;

		VkDevice m_Device = VK_NULL_HANDLE;
		VkImage m_Image = VK_NULL_HANDLE;
		VkDeviceMemory m_Memory = VK_NULL_HANDLE;
		VkImageView m_View = VK_NULL_HANDLE;
		VkSampler m_Sampler = VK_NULL_HANDLE;
		VkExtent2D m_Extent{};
};
