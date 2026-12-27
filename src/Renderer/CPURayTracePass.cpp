#include "CPURayTracePass.h"

#include <algorithm>
#include <execution>

static constexpr VkFormat RAY_TRACE_FORMAT = VK_FORMAT_R16G16B16A16_SFLOAT;

CPURayTracePass::CPURayTracePass(const VulkanContext& ctx, const RenderSetting& renderSetting)
	: m_OutputTexture(ctx, { renderSetting.width, renderSetting.height }, RAY_TRACE_FORMAT, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT),
	m_RayTracer(renderSetting)
{
	for (Buffer& staging : m_Staging)
		staging = CreateStagingBuffer(ctx, renderSetting.width * renderSetting.height * sizeof(glm::vec4));
}

void CPURayTracePass::SetScene(const Scene& scene)
{
	m_Scene = scene;
	m_ResetAccumulation = true;
}
void CPURayTracePass::SetCamera(const Camera& camera)
{
	m_Camera = camera;
	m_ResetAccumulation = true;
}

void CPURayTracePass::Record(VkCommandBuffer cmd, uint32_t frameIndex)
{
	if (std::exchange(m_ResetAccumulation, false))
		m_RayTracer.Start(m_Scene, m_Camera);

	const Image* image = m_RayTracer.LatestImage();
	if (!image)
		return;

	const Buffer& staging = m_Staging[frameIndex];
	memcpy(staging.Mapped(), image->pixels.data(), image->pixels.size() * sizeof(uint64_t));
	m_OutputTexture.Upload(cmd, staging.Handle());
}
