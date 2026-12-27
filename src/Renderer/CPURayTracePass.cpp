#include "CPURayTracePass.h"

#include <algorithm>
#include <execution>
#include <glm/gtc/packing.hpp>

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
}
void CPURayTracePass::SetCamera(const Camera& camera)
{
	m_Camera = camera;
}

void CPURayTracePass::Record(VkCommandBuffer cmd, uint32_t frameIndex)
{
	m_RayTracer.Start(m_Scene, m_Camera);
	const Image& image = m_RayTracer.GetLastImage();

	const Buffer& staging = m_Staging[frameIndex];
	uint64_t* data = reinterpret_cast<uint64_t*>(staging.Mapped());
	std::transform(std::execution::par, image.pixels.begin(), image.pixels.end(), data,
		[](const glm::vec3& c)
	{
		return glm::packHalf4x16(glm::vec4(c, 1.0f));
	});
	m_OutputTexture.Upload(cmd, staging.Handle());
}
