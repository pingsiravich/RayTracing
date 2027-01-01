#include "Renderer.h"
#include "Vulkan/VulkanUtils.h"
#include <imgui/imgui.h>

static const std::vector<VkDescriptorSetLayoutBinding> presentBindings = {
	{ 0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr }
};

Renderer::Renderer(Window& window, const RenderSetting& renderSettings, const Scene& scene, const Camera& camera)
	: m_Window(window)
	, m_VulkanContext(window)
	, m_Swapchain(m_VulkanContext, window)
	, m_Pipeline(m_VulkanContext, m_Swapchain.RenderPass(), "Shaders/vert.spv", "Shaders/frag.spv", presentBindings)
	, m_RayTracePass(m_VulkanContext, renderSettings, m_Swapchain.Extent())
	, m_ImGuiLayer(m_VulkanContext, window, m_Swapchain.RenderPass())
{
	CreateFrames();
	CreateDescriptorSet();
	SetScene(scene);
	SetCamera(camera);
}
Renderer::~Renderer()
{
	vkDeviceWaitIdle(m_VulkanContext.Device());
	for (const FrameData& frame : m_Frames)
	{
		vkDestroyFence(m_VulkanContext.Device(), frame.inFlightFence, nullptr);
		vkDestroySemaphore(m_VulkanContext.Device(), frame.imageAvailableSemaphore, nullptr);
	}
	vkDestroyDescriptorPool(m_VulkanContext.Device(), m_DescriptorPool, nullptr);
}

void Renderer::DrawFrame()
{
	ImGui::Render();

	const FrameData& frame = m_Frames[m_CurrentFrame];
	vkWaitForFences(m_VulkanContext.Device(), 1, &frame.inFlightFence, VK_TRUE, UINT64_MAX);

	uint32_t imageIndex;
	if (!m_Swapchain.Acquire(frame.imageAvailableSemaphore, imageIndex))
	{
		HandleResize();
		return;
	}
	vkResetFences(m_VulkanContext.Device(), 1, &frame.inFlightFence);

	RecordCommand(frame, imageIndex);
	Submit(frame, imageIndex);
	
	const bool upToDate = m_Swapchain.Present(imageIndex);
	if (m_Window.ConsumeResized() || !upToDate)
		HandleResize();

	m_CurrentFrame = (m_CurrentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
}

void Renderer::CreateFrames()
{
	for (FrameData& frame : m_Frames)
	{
		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.commandPool = m_VulkanContext.CommandPool();
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandBufferCount = 1;
		VK_CALL(vkAllocateCommandBuffers(m_VulkanContext.Device(), &allocInfo, &frame.cmd));

		VkSemaphoreCreateInfo semaphoreInfo{};
		semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
		VK_CALL(vkCreateSemaphore(m_VulkanContext.Device(), &semaphoreInfo, nullptr, &frame.imageAvailableSemaphore));

		VkFenceCreateInfo fenceInfo{};
		fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
		fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;
		VK_CALL(vkCreateFence(m_VulkanContext.Device(), &fenceInfo, nullptr, &frame.inFlightFence));
	}
}
void Renderer::CreateDescriptorSet()
{
	const VkDescriptorPoolSize poolSize = { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1 };
	VkDescriptorPoolCreateInfo poolInfo{};
	poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	poolInfo.maxSets = 1;
	poolInfo.poolSizeCount = 1;
	poolInfo.pPoolSizes = &poolSize;
	VK_CALL(vkCreateDescriptorPool(m_VulkanContext.Device(), &poolInfo, nullptr, &m_DescriptorPool));

	const VkDescriptorSetLayout layouts[] = { m_Pipeline.DescriptorSetLayout() };
	VkDescriptorSetAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	allocInfo.descriptorPool = m_DescriptorPool;
	allocInfo.descriptorSetCount = 1;
	allocInfo.pSetLayouts = layouts;
	VK_CALL(vkAllocateDescriptorSets(m_VulkanContext.Device(), &allocInfo, &m_DescriptorSet));

	UpdateDescriptorSet();
}
void Renderer::RecordCommand(const FrameData& frame, uint32_t imageIndex)
{
	VkCommandBufferBeginInfo beginInfo{};
	beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	VK_CALL(vkResetCommandBuffer(frame.cmd, 0));
	VK_CALL(vkBeginCommandBuffer(frame.cmd, &beginInfo));

	m_RayTracePass.Record(frame.cmd, m_CurrentFrame);

	const VkExtent2D swapchainExtent = m_Swapchain.Extent();
	const VkClearValue clearColor = { 0.0f, 0.0f, 0.0f, 1.0f };
	VkRenderPassBeginInfo renderPassInfo{};
	renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
	renderPassInfo.renderPass = m_Swapchain.RenderPass();
	renderPassInfo.framebuffer = m_Swapchain.Framebuffer(imageIndex);
	renderPassInfo.renderArea.offset = { 0, 0 };
	renderPassInfo.renderArea.extent = swapchainExtent;
	renderPassInfo.clearValueCount = 1;
	renderPassInfo.pClearValues = &clearColor;
	vkCmdBeginRenderPass(frame.cmd, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

	const VkExtent2D imageExtent = m_RayTracePass.OutputTexture().Extent();
	const float scale = std::min(static_cast<float>(swapchainExtent.width) / imageExtent.width, static_cast<float>(swapchainExtent.height) / imageExtent.height);
	const float width = imageExtent.width * scale;
	const float height = imageExtent.height * scale;
	VkViewport viewport{};
	viewport.x = (swapchainExtent.width - width) / 2.0f;
	viewport.y = (swapchainExtent.height - height) / 2.0f;
	viewport.width = width;
	viewport.height = height;
	viewport.minDepth = 0.0f;
	viewport.maxDepth = 1.0f;
	VkRect2D scissor{};
	scissor.offset = { static_cast<int32_t>(viewport.x), static_cast<int32_t>(viewport.y) };
	scissor.extent = { static_cast<uint32_t>(width), static_cast<uint32_t>(height) };
	vkCmdSetViewport(frame.cmd, 0, 1, &viewport);
	vkCmdSetScissor(frame.cmd, 0, 1, &scissor);
	m_Pipeline.Bind(frame.cmd, m_DescriptorSet);
	vkCmdDraw(frame.cmd, 3, 1, 0, 0);

	m_ImGuiLayer.Record(frame.cmd);

	vkCmdEndRenderPass(frame.cmd);
	VK_CALL(vkEndCommandBuffer(frame.cmd));


}
void Renderer::Submit(const FrameData& frame, uint32_t imageIndex)
{
	const VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
	const VkSemaphore renderFinished = m_Swapchain.RenderFinishedSemaphore(imageIndex);

	VkSubmitInfo submitInfo{};
	submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	submitInfo.waitSemaphoreCount = 1;
	submitInfo.pWaitSemaphores = &frame.imageAvailableSemaphore;
	submitInfo.pWaitDstStageMask = waitStages;
	submitInfo.commandBufferCount = 1;
	submitInfo.pCommandBuffers = &frame.cmd;
	submitInfo.signalSemaphoreCount = 1;
	submitInfo.pSignalSemaphores = &renderFinished;
	VK_CALL(vkQueueSubmit(m_VulkanContext.GraphicsQueue(), 1, &submitInfo, frame.inFlightFence));
}

void Renderer::HandleResize()
{
	m_Swapchain.Recreate();
	if (m_RayTracePass.Resize(m_Swapchain.Extent()))
		UpdateDescriptorSet();
}
void Renderer::UpdateDescriptorSet()
{
	const VulkanTexture& outputTexture = m_RayTracePass.OutputTexture();
	VkDescriptorImageInfo imageInfo{};
	imageInfo.sampler = outputTexture.Sampler();
	imageInfo.imageView = outputTexture.View();
	imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

	VkWriteDescriptorSet descriptorWrite{};
	descriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	descriptorWrite.dstSet = m_DescriptorSet;
	descriptorWrite.dstBinding = 0;
	descriptorWrite.dstArrayElement = 0;
	descriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	descriptorWrite.descriptorCount = 1;
	descriptorWrite.pImageInfo = &imageInfo;
	vkUpdateDescriptorSets(m_VulkanContext.Device(), 1, &descriptorWrite, 0, nullptr);
}