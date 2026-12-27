#include "Window.h"

#include <iostream>
#include <exception>

Window::Window(uint32_t width, uint32_t height, const std::string& title)
{
	if (!glfwInit())
		throw std::runtime_error("Failed to initialize GLFW!");

	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	m_Window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
	if (!m_Window)
		throw std::runtime_error("Failed to create GLFW window!");
	
        glfwSetWindowUserPointer(m_Window, this);
	glfwSetFramebufferSizeCallback(m_Window, [](GLFWwindow* window, int width, int height) {
		static_cast<Window*>(glfwGetWindowUserPointer(window))->m_Resized = true;
	});
}

Window::~Window()
{
	glfwDestroyWindow(m_Window);
	glfwTerminate();
}


VkExtent2D Window::FramebufferSize() const
{
    int width, height;
    glfwGetFramebufferSize(m_Window, &width, &height);
    return { static_cast<uint32_t>(width), static_cast<uint32_t>(height) };
}
VkSurfaceKHR Window::CreateSurface(VkInstance instance) const
{
	VkSurfaceKHR surface;
	if (glfwCreateWindowSurface(instance, m_Window, nullptr, &surface) != VK_SUCCESS)
		throw std::runtime_error("Failed to create window surface!");
	return surface;
}