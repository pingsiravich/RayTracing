#pragma once
#include "Vulkan/VulkanContext.h"

class Swapchain
{
    public:
        Swapchain(const VulkanContext& context, const Window& window);
        ~Swapchain();

		Swapchain(Swapchain&& other) = delete;
		Swapchain& operator=(Swapchain&& other) = delete;

		bool Acquire(VkSemaphore imageAvailable, uint32_t& imageIndex);
		bool Present(uint32_t imageIndex);
		void Recreate();

		VkExtent2D Extent() const { return m_Extent; }
		VkRenderPass RenderPass() const { return m_RenderPass; }
		VkFramebuffer Framebuffer(uint32_t index) const { return m_Images[index].framebuffer; }
		VkSemaphore RenderFinishedSemaphore(uint32_t index) const { return m_Images[index].renderFinishedSemaphore; }

    private:
        struct PerImage
        {
            VkImageView imageView;
            VkFramebuffer framebuffer;
			VkSemaphore renderFinishedSemaphore;
		};

        void Create();
		void CreateRenderPass();
		void CreatePerImages();
		void Destroy();

		const VulkanContext& m_Context;
		const Window& m_Window;

        VkSwapchainKHR m_Swapchain = VK_NULL_HANDLE;
        VkFormat m_Format = VK_FORMAT_UNDEFINED;
        VkExtent2D m_Extent{};
		VkRenderPass m_RenderPass = VK_NULL_HANDLE;
        std::vector<PerImage> m_Images;

};