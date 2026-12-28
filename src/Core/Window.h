#pragma once

#include <utility>
#include <string>

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>

class Window
{
	public:
		Window(uint32_t width, uint32_t height, const std::string& title);
		~Window();

		Window(Window&& other) = delete;
		Window& operator=(Window&& other) = delete;

		bool ShouldClose() const { return glfwWindowShouldClose(m_Window); }
		void PollEvents() const { glfwPollEvents(); }
		void WaitEvents() const { glfwWaitEvents(); }
		bool IsMinimized() const
		{
			const VkExtent2D size = FramebufferSize();
			return size.width == 0 || size.height == 0;
		}
		
		GLFWwindow* Handle() const { return m_Window; }
		VkExtent2D FramebufferSize() const;
		bool ConsumeResized() { return std::exchange(m_Resized, false); }
		VkSurfaceKHR CreateSurface(VkInstance instance) const;

	private:
		GLFWwindow* m_Window;
		bool m_Resized = false;
};
