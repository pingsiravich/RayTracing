#include "ImGuiLayer.h"
#include "Renderer/FrameData.h"

#include <cmath>
#include <imgui/imgui.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_vulkan.h>

ImGuiLayer::ImGuiLayer(const VulkanContext& ctx, const Window& window, VkRenderPass renderPass)
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui::StyleColorsDark();

	// TODO: Shouldn't hardcode the font scale
	ImGui::GetIO().FontGlobalScale = 1.5f;

	for (ImVec4& color : ImGui::GetStyle().Colors)
		color = ImVec4(std::pow(color.x, 2.2f), std::pow(color.y, 2.2f), std::pow(color.z, 2.2f), color.w);

	ImGui_ImplGlfw_InitForVulkan(window.Handle(), true);

	ImGui_ImplVulkan_InitInfo initInfo = {};
	initInfo.ApiVersion = VK_API_VERSION_1_4;
	initInfo.Instance = ctx.Instance();
	initInfo.PhysicalDevice = ctx.PhysicalDevice();
	initInfo.Device = ctx.Device();
	initInfo.QueueFamily = ctx.QueueFamilies().graphicsFamily.value();
	initInfo.Queue = ctx.GraphicsQueue();
	initInfo.DescriptorPoolSize = IMGUI_IMPL_VULKAN_MINIMUM_SAMPLED_IMAGE_POOL_SIZE;
	initInfo.MinImageCount = MAX_FRAMES_IN_FLIGHT;
	initInfo.ImageCount = MAX_FRAMES_IN_FLIGHT;
	initInfo.PipelineInfoMain.RenderPass = renderPass;
	initInfo.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
	ImGui_ImplVulkan_Init(&initInfo);
}
ImGuiLayer::~ImGuiLayer()
{
	ImGui_ImplVulkan_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}

void ImGuiLayer::BeginFrame()
{
	ImGui_ImplVulkan_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
}
void ImGuiLayer::Record(VkCommandBuffer cmd)
{
	ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), cmd);
}