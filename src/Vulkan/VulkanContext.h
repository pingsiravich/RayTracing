#pragma once
#include <vector>
#include <set>
#include <optional>

#include <vulkan/vulkan.h>
#include "Core/Window.h"

struct QueueFamilyIndices
{
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;

    bool IsComplete()
    {
        return graphicsFamily.has_value() && presentFamily.has_value();
    }
};
struct SwapChainSupportDetails
{
    VkSurfaceCapabilitiesKHR capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;
};

class VulkanContext
{
	public:
		explicit VulkanContext(const Window& window);
		~VulkanContext();

		VulkanContext(VulkanContext&& other) = delete;
		VulkanContext& operator=(VulkanContext&& other) = delete;

		VkInstance Instance() const { return m_Instance; }
		VkPhysicalDevice PhysicalDevice() const { return m_PhysicalDevice; }
		VkDevice Device() const { return m_Device; }
		VkSurfaceKHR Surface() const { return m_Surface; }
		VkQueue GraphicsQueue() const { return m_GraphicsQueue; }
		VkQueue PresentQueue() const { return m_PresentQueue; }
		VkCommandPool CommandPool() const { return m_CommandPool; }
		QueueFamilyIndices QueueFamilies() const { return FindQueueFamilies(m_PhysicalDevice); }
		SwapChainSupportDetails QuerySwapChainSupport() const { return QuerySwapChainSupport(m_PhysicalDevice); }

		uint32_t FindMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties) const;

		VkCommandBuffer BeginSingleTimeCommands() const;
		void EndSingleTimeCommands(VkCommandBuffer commandBuffer) const;

	private:
		void CreateInstance();
		void CreateDebugMessenger();
		void PickPhysicalDevice();
		void CreateLogicalDevice();
		void CreateCommandPool();

		bool IsDeviceSuitable(VkPhysicalDevice device) const;
		bool IsDeviceExtensionSupported(VkPhysicalDevice device) const;
		QueueFamilyIndices FindQueueFamilies(VkPhysicalDevice device) const;
		SwapChainSupportDetails QuerySwapChainSupport(VkPhysicalDevice device) const;

		VkInstance m_Instance = VK_NULL_HANDLE;
		VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;
		VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
		VkPhysicalDevice m_PhysicalDevice = VK_NULL_HANDLE;
		VkDevice m_Device = VK_NULL_HANDLE;
		VkQueue m_GraphicsQueue = VK_NULL_HANDLE;
		VkQueue m_PresentQueue = VK_NULL_HANDLE;
		VkCommandPool m_CommandPool = VK_NULL_HANDLE;
};
