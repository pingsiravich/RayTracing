#pragma once

#include "Renderer/CPURayTracePass.h"
#include "Renderer/FrameData.h"
#include "Renderer/ImGuiLayer.h"
#include "Vulkan/Pipeline.h"
#include "Vulkan/Swapchain.h"

class Renderer
{
    public:
        Renderer(Window& window, const RenderSetting& renderSettings, const Scene& scene, const Camera& camera);
        ~Renderer();

		Renderer(Renderer&& other) = delete;
		Renderer& operator=(Renderer&& other) = delete;

        void SetScene(const Scene& scene) { m_RayTracePass.SetScene(scene); }
        void SetCamera(const Camera& camera) { m_RayTracePass.SetCamera(camera); }
		void SetRenderSetting(const RenderSetting& setting) { m_RayTracePass.SetRenderSetting(setting); }
        void BeginUI() { m_ImGuiLayer.BeginFrame(); }
        void DrawFrame();

        uint32_t SampleCount() const { return m_RayTracePass.SampleCount(); }
		RenderProgress Progress() const { return m_RayTracePass.RenderProgress(); }
		VkExtent2D ImageExtent() const { return m_RayTracePass.OutputTexture().Extent(); }
    
    private:
        void CreateFrames();
        void CreateDescriptorSet();
		void RecordCommand(const FrameData& frame, uint32_t imageIndex);
		void Submit(const FrameData& frame, uint32_t imageIndex);

        void HandleResize();
        void UpdateDescriptorSet();

        Window& m_Window;

        VulkanContext m_VulkanContext;
        Swapchain m_Swapchain;
        Pipeline m_Pipeline;
        CPURayTracePass m_RayTracePass;

		VkDescriptorPool m_DescriptorPool = VK_NULL_HANDLE;
		VkDescriptorSet m_DescriptorSet = VK_NULL_HANDLE;
        std::array<FrameData, MAX_FRAMES_IN_FLIGHT> m_Frames;
        uint32_t m_CurrentFrame = 0;

		ImGuiLayer m_ImGuiLayer;
};