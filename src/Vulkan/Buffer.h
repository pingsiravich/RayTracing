#pragma once

#include "VulkanContext.h"

class Buffer
{
	public:
		Buffer() = default;
		Buffer(const VulkanContext& context, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties);
		~Buffer();
		Buffer(Buffer&& other) noexcept { Swap(other); }
		Buffer& operator=(Buffer&& other) noexcept { Swap(other); return *this; }

		VkBuffer Handle() const { return m_Buffer; }
		VkDeviceSize Size() const { return m_Size; }
		void* Mapped() const { return m_Mapped; }

	private:
		void Swap(Buffer& other) noexcept;

		VkDevice m_Device = VK_NULL_HANDLE;
		VkBuffer m_Buffer = VK_NULL_HANDLE;
		VkDeviceMemory m_Memory = VK_NULL_HANDLE;
		VkDeviceSize m_Size = 0;
		void* m_Mapped = nullptr;
};

Buffer CreateStagingBuffer(const VulkanContext& context, VkDeviceSize size);
Buffer CreateDeviceLocalBuffer(const VulkanContext& context, VkDeviceSize size, VkBufferUsageFlags usage, void* data);