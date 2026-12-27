#include "CPURayTracer.h"

#include <iostream>
#include <algorithm>
#include <execution>
#include <numeric>

#include "Core/Ray.h"
#include "Scene/Hittable.h"
#include "Scene/Material.h"

namespace
{
	glm::vec3 Trace(const Ray& r, uint32_t depth, const HittableList& world)
	{
		if (depth <= 0)
			return glm::vec3(0.0f, 0.0f, 0.0f);

		HitRecord rec;
		if (world.Hit(r, Interval(0.001f, infinity), rec))
		{
			Ray scatter;
			glm::vec3 color;
			if(rec.material->Scatter(r, rec, color, scatter))
				return color * Trace(scatter, depth - 1, world);
			return glm::vec3(0.0f);
		}

		glm::vec3 unitDirection = glm::normalize(r.Direction());
		float a = 0.5f * (unitDirection.y + 1.0f);
		return (1.0f - a) * glm::vec3(1.0f) + a * glm::vec3(0.5f, 0.7f, 1.0f);
	}
}

CPURayTracer::CPURayTracer(const RenderSetting& renderSetting)
	: m_RenderSetting(renderSetting), 
	m_LastImage{ renderSetting.width, renderSetting.height, std::vector<glm::vec3>(renderSetting.width * renderSetting.height) },
	m_Rows(m_RenderSetting.height)
{
	std::iota(m_Rows.begin(), m_Rows.end(), 0u);
}
CPURayTracer::~CPURayTracer()
{

}

void CPURayTracer::Start(const Scene& scene, const Camera& camera)
{
	const RayGenerator rays(camera, m_RenderSetting.width, m_RenderSetting.height);

	std::for_each(std::execution::par, m_Rows.begin(), m_Rows.end(), [&](uint32_t y)
		{
			for (uint32_t x = 0; x < m_RenderSetting.width; ++x)
			{
				uint32_t pixelIndex = y * m_RenderSetting.width + x;
				glm::vec3 pixelColor = glm::vec3(0.0f);
				for (uint32_t sample = 0; sample < m_RenderSetting.samples; sample++)
				{
					pixelColor += Trace(rays.GetRay(static_cast<float>(x), static_cast<float>(y)), m_RenderSetting.maxDepth, scene.World());
				}
				m_LastImage.pixels[pixelIndex] = pixelColor / static_cast<float>(m_RenderSetting.samples);
			}
		});
}
void CPURayTracer::Stop()
{

}