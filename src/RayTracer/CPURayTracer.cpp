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
	glm::vec3 Trace(const Ray& r, uint32_t depth, const Hittable& world)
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

CPURayTracer::CPURayTracer(const RenderSetting& renderSetting, uint32_t width, uint32_t height)
	: m_RenderSetting(renderSetting)
{
	Resize(width, height);
}
CPURayTracer::~CPURayTracer()
{
	Stop();
}

void CPURayTracer::Start(const Scene& scene, const Camera& camera, const RenderSetting& setting)
{
	Stop();
	m_RenderSetting = setting;
	m_SampleCount = 0;
	m_StartTime = std::chrono::steady_clock::now();

	// Set the latest image to black
	std::fill(m_Latest.pixels.begin(), m_Latest.pixels.end(), 0);
	m_HasNewImage = true;
	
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
void CPURayTracer::Resize(uint32_t width, uint32_t height)
{
	Stop();

	m_Width = width;
	m_Height = height;

	Image blankImage(width, height, std::vector<uint64_t>(width * height));
	m_Back = blankImage;
	m_Front = blankImage;
	m_Latest = blankImage;
	m_Rows.resize(height);
	std::iota(m_Rows.begin(), m_Rows.end(), 0u);

	m_HasNewImage = false;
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
	const RayGenerator rays(camera, m_Width, m_Height);
	std::vector<glm::vec3> sumColor(m_Width * m_Height, glm::vec3(0.0f));

	float totalMs = 0.0f;
	for (size_t pass = 1; pass <= m_RenderSetting.samples; pass++)
	{
		const auto start = std::chrono::high_resolution_clock::now();
		std::for_each(std::execution::par, m_Rows.begin(), m_Rows.end(), [&](uint32_t y)
			{
				if (stopToken.stop_requested())
					return;

				for (size_t x = 0; x < m_Width; ++x)
				{
					const size_t pixelIndex = y * m_Width + x;
					sumColor[pixelIndex] += Trace(rays.GetRay(static_cast<float>(x), static_cast<float>(y)), m_RenderSetting.maxDepth, scene.World(m_RenderSetting.useBVH));

					glm::vec3 color = sumColor[pixelIndex] / static_cast<float>(pass);
					m_Back.pixels[pixelIndex] = glm::packHalf4x16(glm::vec4(color, 1.0f));
				}
			});

		if (stopToken.stop_requested())
			return;

		const float passMs = std::chrono::duration<float, std::milli>(std::chrono::high_resolution_clock::now() - start).count();
		totalMs += passMs;

		{
			std::lock_guard<std::mutex> lock(m_Mutex);
			std::swap(m_Back, m_Latest);
			m_HasNewImage = true;
		}

		m_SampleCount = pass;
	}
	m_FinishTime = std::chrono::steady_clock::now();
}