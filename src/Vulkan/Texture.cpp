#include "VulkanTexture.h"
#include "VulkanUtils.h"

VulkanTexture::VulkanTexture(const VulkanContext& context, VkExtent2D extent, VkFormat format, VkImageUsageFlags usage)
	: m_Device(context.Device()), m_Extent(extent)
{
	VkImageCreateInfo imageInfo{};
	imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
	imageInfo.imageType = VK_IMAGE_TYPE_2D;
	imageInfo.extent.width = extent.width;
	imageInfo.extent.height = extent.height;
	imageInfo.extent.depth = 1;
	imageInfo.mipLevels = 1;
	imageInfo.arrayLayers = 1;
	imageInfo.format = format;
	imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
	imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	imageInfo.usage = usage | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
	imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
	imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
	VK_CALL(vkCreateImage(m_Device, &imageInfo, nullptr, &m_Image));

	VkMemoryRequirements memRequirements;
	vkGetImageMemoryRequirements(m_Device, m_Image, &memRequirements);

	VkMemoryAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	allocInfo.allocationSize = memRequirements.size;
	allocInfo.memoryTypeIndex = context.FindMemoryType(memRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
	VK_CALL(vkAllocateMemory(m_Device, &allocInfo, nullptr, &m_Memory));
	VK_CALL(vkBindImageMemory(m_Device, m_Image, m_Memory, 0));

	m_View = CreateImageView(m_Device, m_Image, format);

	VkSamplerCreateInfo samplerInfo{};
	samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
	samplerInfo.magFilter = VK_FILTER_LINEAR;
	samplerInfo.minFilter = VK_FILTER_LINEAR;
	samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
	samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
	samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
	VK_CALL(vkCreateSampler(m_Device, &samplerInfo, nullptr, &m_Sampler));

	const VkClearColorValue clearColor = { 0.0f, 0.0f, 0.0f, 1.0f };
	const VkImageSubresourceRange subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
	VkCommandBuffer cmd = context.BeginSingleTimeCommands();
	TransitionImageLayout(cmd, m_Image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
	vkCmdClearColorImage(cmd, m_Image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &clearColor, 1, &subresourceRange);
	TransitionImageLayout(cmd, m_Image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
	context.EndSingleTimeCommands(cmd);
}
VulkanTexture::~VulkanTexture()
{
	if (!m_Device)
		return;

	vkDestroySampler(m_Device, m_Sampler, nullptr);
	vkDestroyImageView(m_Device, m_View, nullptr);
	vkDestroyImage(m_Device, m_Image, nullptr);
	vkFreeMemory(m_Device, m_Memory, nullptr);
}

void VulkanTexture::Upload(VkCommandBuffer cmd, VkBuffer staging) const
{
	VkBufferImageCopy region{};
	region.bufferOffset = 0;
	region.bufferRowLength = 0;
	region.bufferImageHeight = 0;
	region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	region.imageSubresource.mipLevel = 0;
	region.imageSubresource.baseArrayLayer = 0;
	region.imageSubresource.layerCount = 1;
	region.imageOffset = { 0, 0, 0 };
	region.imageExtent = { m_Extent.width, m_Extent.height, 1 };
	TransitionImageLayout(cmd, m_Image, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
	vkCmdCopyBufferToImage(cmd, staging, m_Image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
	TransitionImageLayout(cmd, m_Image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
}

void VulkanTexture::Swap(VulkanTexture& other) noexcept
{
	std::swap(m_Device, other.m_Device);
	std::swap(m_Image, other.m_Image);
	std::swap(m_Memory, other.m_Memory);
	std::swap(m_View, other.m_View);
	std::swap(m_Sampler, other.m_Sampler);
	std::swap(m_Extent, other.m_Extent);
}