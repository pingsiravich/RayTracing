#pragma once

#include <array>

#include "RayTracer/CPURayTracer.h"
#include "Renderer/FrameData.h"
#include "Vulkan/Buffer.h"
#include "Vulkan/VulkanContext.h"
#include "Vulkan/Texture.h"

class CPURayTracePass
{
    public:
        CPURayTracePass(const VulkanContext& ctx, const RenderSetting& renderSetting);
        
        void SetScene(const Scene& scene);
        void SetCamera(const Camera& camera);

        void Record(VkCommandBuffer cmd, uint32_t frameIndex);
        const Texture& OutputTexture() const { return m_OutputTexture; }
        uint32_t SampleCount() const { return m_RayTracer.SampleCount(); }
		RenderProgress RenderProgress() const { return m_RayTracer.RenderProgress(); }

    private:
        Scene m_Scene;
        Camera m_Camera;
		bool m_ResetAccumulation = true;
        Texture m_OutputTexture;
        std::array<Buffer, MAX_FRAMES_IN_FLIGHT> m_Staging;
        CPURayTracer m_RayTracer;
};