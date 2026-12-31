#pragma once

#include <mutex>
#include <vector>
#include <thread>
#include <atomic>
#include <chrono>

#include "Core/Image.h"
#include "Scene/RenderSetting.h"
#include "Scene/Scene.h"
#include "Scene/Camera.h"

struct RenderProgress
{
	uint32_t samples = 0;
	std::chrono::steady_clock::time_point startTime;
	std::chrono::steady_clock::time_point finishTime;
};

class CPURayTracer
{
	public:
		CPURayTracer(const RenderSetting& renderSetting, uint32_t width, uint32_t height);
		~CPURayTracer();

		void Start(const Scene& scene, const Camera& camera, const RenderSetting& setting);
		void Stop();
		void Resize(uint32_t width, uint32_t height);

		const Image* LatestImage();
		uint32_t SampleCount() const { return m_SampleCount; }
		RenderProgress RenderProgress() const 
		{ 
			return {
				.samples = m_SampleCount,
				.startTime = m_StartTime,
				.finishTime = m_FinishTime
			};
		}

	private:
		void Run(std::stop_token stopToken, const Scene& scene, const Camera& camera);

		RenderSetting m_RenderSetting;
		uint32_t m_Width = 0, m_Height = 0;
		Image m_Back;
		Image m_Front;

		std::mutex m_Mutex;
		Image m_Latest;
		bool m_HasNewImage = false;
		
		std::jthread m_Worker;
		std::vector<uint32_t> m_Rows;

		std::atomic<uint32_t> m_SampleCount = 0;
		std::chrono::steady_clock::time_point m_StartTime;
		std::atomic<std::chrono::steady_clock::time_point> m_FinishTime;
};