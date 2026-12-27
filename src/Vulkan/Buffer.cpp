#include "Buffer.h"
#include "VulkanUtils.h"

Buffer::Buffer(const VulkanContext& context, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties)
	: m_Device(context.Device()), m_Size(size)
{
	VkBufferCreateInfo bufferInfo{};
	bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	bufferInfo.size = size;
	bufferInfo.usage = usage;
	bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
	VK_CALL(vkCreateBuffer(context.Device(), &bufferInfo, nullptr, &m_Buffer));

	VkMemoryRequirements memRequirements;
	vkGetBufferMemoryRequirements(context.Device(), m_Buffer, &memRequirements);

	VkMemoryAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	allocInfo.allocationSize = memRequirements.size;
	allocInfo.memoryTypeIndex = context.FindMemoryType(memRequirements.memoryTypeBits, properties);
	VK_CALL(vkAllocateMemory(context.Device(), &allocInfo, nullptr, &m_Memory));
	VK_CALL(vkBindBufferMemory(context.Device(), m_Buffer, m_Memory, 0));

	if (properties & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
		VK_CALL(vkMapMemory(context.Device(), m_Memory, 0, size, 0, &m_Mapped));

}
Buffer::~Buffer()
{
	if (!m_Device)
		return;

	vkDestroyBuffer(m_Device, m_Buffer, nullptr);
	vkFreeMemory(m_Device, m_Memory, nullptr);
}

void Buffer::Swap(Buffer& other) noexcept
{
	std::swap(m_Device, other.m_Device);
	std::swap(m_Buffer, other.m_Buffer);
	std::swap(m_Memory, other.m_Memory);
	std::swap(m_Size, other.m_Size);
	std::swap(m_Mapped, other.m_Mapped);
}

Buffer CreateStagingBuffer(const VulkanContext& context, VkDeviceSize size)
{
	return Buffer(context, size, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
}
Buffer CreateDeviceLocalBuffer(const VulkanContext& context, VkDeviceSize size, VkBufferUsageFlags usage, void* data)
{
	Buffer staging = CreateStagingBuffer(context, size);
	memcpy(staging.Mapped(), data, size);

	Buffer buffer(context, size, usage | VK_BUFFER_USAGE_TRANSFER_DST_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

	VkCommandBuffer commandBuffer = context.BeginSingleTimeCommands();
	VkBufferCopy copyRegion{};
	copyRegion.srcOffset = 0;
	copyRegion.dstOffset = 0;
	copyRegion.size = size;
	vkCmdCopyBuffer(commandBuffer, staging.Handle(), buffer.Handle(), 1, &copyRegion);
	context.EndSingleTimeCommands(commandBuffer);
	return buffer;
}