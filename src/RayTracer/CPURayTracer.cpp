#include "CPURayTracer.h"

#include <iostream>
#include <algorithm>
#include <execution>
#include <numeric>
#include <chrono>
#include <glm/gtc/packing.hpp>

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
	m_Back { renderSetting.width, renderSetting.height, std::vector<uint64_t>(renderSetting.width * renderSetting.height) },
	m_Front { renderSetting.width, renderSetting.height, std::vector<uint64_t>(renderSetting.width * renderSetting.height) },
	m_Latest { renderSetting.width, renderSetting.height, std::vector<uint64_t>(renderSetting.width * renderSetting.height) },
	m_Rows(m_RenderSetting.height)
{
	std::iota(m_Rows.begin(), m_Rows.end(), 0u);
}
CPURayTracer::~CPURayTracer()
{
	Stop();
}

void CPURayTracer::Start(const Scene& scene, const Camera& camera)
{
	Stop();
	m_SampleCount = 0;
	m_StartTime = std::chrono::steady_clock::now();
	m_Worker = std::jthread([this, scene, camera](std::stop_token stopToken)
		{
			Run(stopToken, scene, camera);
		});
}
void CPURayTracer::Stop()
{
	if (!m_Worker.joinable())
		return;
	m_Worker.request_stop();
	m_Worker.join();
}

const Image* CPURayTracer::LatestImage()
{
	std::lock_guard<std::mutex> lock(m_Mutex);
	if (!m_HasNewImage)
		return nullptr;
	std::swap(m_Front, m_Latest);
	m_HasNewImage = false;
	return &m_Front;
}

void CPURayTracer::Run(std::stop_token stopToken, const Scene& scene, const Camera& camera)
{
	const RayGenerator rays(camera, m_RenderSetting.width, m_RenderSetting.height);
	std::vector<glm::vec3> sumColor(m_RenderSetting.width * m_RenderSetting.height, glm::vec3(0.0f));

	float totalMs = 0.0f;
	for (size_t pass = 1; pass <= m_RenderSetting.samples; pass++)
	{		
		if (stopToken.stop_requested())
			return;

		const auto start = std::chrono::high_resolution_clock::now();
		std::for_each(std::execution::par, m_Rows.begin(), m_Rows.end(), [&](uint32_t y)
			{
				for (size_t x = 0; x < m_RenderSetting.width; ++x)
				{
					const size_t pixelIndex = y * m_RenderSetting.width + x;
					sumColor[pixelIndex] += Trace(rays.GetRay(static_cast<float>(x), static_cast<float>(y)), m_RenderSetting.maxDepth, scene.World());

					glm::vec3 color = sumColor[pixelIndex] / static_cast<float>(pass);
					m_Back.pixels[pixelIndex] = glm::packHalf4x16(glm::vec4(color, 1.0f));
				}
			});
		const float passMs = std::chrono::duration<float, std::milli>(std::chrono::high_resolution_clock::now() - start).count();
		totalMs += passMs;

		{
			std::lock_guard<std::mutex> lock(m_Mutex);
			std::swap(m_Back, m_Latest);
			m_HasNewImage = true;
		}

		m_SampleCount = pass;
		if (stopToken.stop_requested())
			return;
	}
	m_FinishTime = std::chrono::steady_clock::now();
}