#include "CPURayTracePass.h"

#include <algorithm>
#include <execution>

static constexpr VkFormat RAY_TRACE_FORMAT = VK_FORMAT_R16G16B16A16_SFLOAT;

CPURayTracePass::CPURayTracePass(const VulkanContext& ctx, const RenderSetting& renderSetting, VkExtent2D extent)
	: m_Context(ctx),
	m_RenderSetting(renderSetting),
	m_OutputTexture(ctx, extent, RAY_TRACE_FORMAT, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT),
	m_RayTracer(renderSetting, extent.width, extent.height)
{
	for (Buffer& staging : m_Staging)
		staging = CreateStagingBuffer(ctx, extent.width * extent.height * sizeof(glm::vec4));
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
void CPURayTracePass::SetRenderSetting(const RenderSetting& setting)
{
	if (m_RenderSetting == setting)
		return;
	m_RenderSetting = setting;
	m_ResetAccumulation = true;
}

void CPURayTracePass::Record(VkCommandBuffer cmd, uint32_t frameIndex)
{
	if (std::exchange(m_ResetAccumulation, false))
		m_RayTracer.Start(m_Scene, m_Camera, m_RenderSetting);

	const Image* image = m_RayTracer.LatestImage();
	if (!image)
		return;

	const Buffer& staging = m_Staging[frameIndex];
	memcpy(staging.Mapped(), image->pixels.data(), image->pixels.size() * sizeof(uint64_t));
	m_OutputTexture.Upload(cmd, staging.Handle());
}
bool CPURayTracePass::Resize(VkExtent2D newSize)
{
	VkExtent2D currentSize = m_OutputTexture.Extent();
	if (currentSize.width == newSize.width && currentSize.height == newSize.height)
		return false;

	for (Buffer& staging : m_Staging)
		staging = CreateStagingBuffer(m_Context, newSize.width * newSize.height * sizeof(glm::vec4));

	m_OutputTexture = VulkanTexture(m_Context, newSize, RAY_TRACE_FORMAT, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT);
	m_RayTracer.Resize(newSize.width, newSize.height);
	m_ResetAccumulation = true;
	return true;
}
