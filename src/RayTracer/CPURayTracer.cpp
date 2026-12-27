#include "CPURayTracer.h"

#include <iostream>

#include "Core/Ray.h"
#include "Scene/Hittable.h"

namespace
{
	glm::vec3 Trace(const Ray& r, const HittableList& world)
	{
		HitRecord rec;
		if (world.Hit(r, Interval(0, infinity), rec))
		{
			return 0.5f * glm::vec3(rec.normal.x + 1.0f, rec.normal.y + 1.0f, rec.normal.z + 1.0f);
		}
		else
		{
			glm::vec3 unitDirection = glm::normalize(r.Direction());
			float a = 0.5f * (unitDirection.y + 1.0f);
			return (1.0f - a) * glm::vec3(1.0f) + a * glm::vec3(0.5f, 0.7f, 1.0f);
		}
	}
}

CPURayTracer::CPURayTracer(const RenderSetting& renderSetting)
	: m_RenderSetting(renderSetting)
	, m_LastImage{ renderSetting.width, renderSetting.height, std::vector<glm::vec3>(renderSetting.width * renderSetting.height) }
{

}
CPURayTracer::~CPURayTracer()
{

}

void CPURayTracer::Start(const Scene& scene, const Camera& camera)
{
	HittableList world;
	world.Add(std::make_shared<Sphere>(glm::vec3(0.0f, 0.0f, -1.0f), 0.5f));
	world.Add(std::make_shared<Sphere>(glm::vec3(0.0f, -100.5f, -1.0f), 100.0f));

	const RayGenerator rays(camera, m_RenderSetting.width, m_RenderSetting.height);

	for (uint32_t y = 0; y < m_RenderSetting.height; ++y)
	{
		for (uint32_t x = 0; x < m_RenderSetting.width; ++x)
		{
			uint32_t pixelIndex = y * m_RenderSetting.width + x;
			glm::vec3 pixelColor = glm::vec3(0.0f);
			for (uint32_t sample = 0; sample < m_RenderSetting.samples; sample++)
			{
				//std::cout << sample << "\n";
				pixelColor += Trace(rays.GetRay(static_cast<float>(x), static_cast<float>(y)), world);
			}
			m_LastImage.pixels[pixelIndex] = pixelColor / static_cast<float>(m_RenderSetting.samples);
		}
	}
}
void CPURayTracer::Stop()
{

}