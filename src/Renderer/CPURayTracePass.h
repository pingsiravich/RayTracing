#pragma once

#include <array>

#include "RayTracer/CPURayTracer.h"
#include "Renderer/FrameData.h"
#include "Vulkan/Buffer.h"
#include "Vulkan/VulkanContext.h"
#include "Vulkan/VulkanTexture.h"

class CPURayTracePass
{
    public:
        CPURayTracePass(const VulkanContext& ctx, const RenderSetting& renderSetting, VkExtent2D extent);
        
        void SetScene(const Scene& scene);
        void SetCamera(const Camera& camera);
        void SetRenderSetting(const RenderSetting& setting);

        void Record(VkCommandBuffer cmd, uint32_t frameIndex);
        bool Resize(VkExtent2D newSize);

        const VulkanTexture& OutputTexture() const { return m_OutputTexture; }
        uint32_t SampleCount() const { return m_RayTracer.SampleCount(); }
		RenderProgress RenderProgress() const { return m_RayTracer.RenderProgress(); }

    private:
		const VulkanContext& m_Context;

        Scene m_Scene;
        Camera m_Camera;
		RenderSetting m_RenderSetting;
		bool m_ResetAccumulation = true;
        VulkanTexture m_OutputTexture;
        std::array<Buffer, MAX_FRAMES_IN_FLIGHT> m_Staging;
        CPURayTracer m_RayTracer;
};