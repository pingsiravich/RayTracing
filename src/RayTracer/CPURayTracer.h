#pragma once

#include <mutex>
#include <vector>
#include <thread>

#include "Core/Image.h"
#include "Scene/RenderSetting.h"
#include "Scene/Scene.h"
#include "Scene/Camera.h"

class CPURayTracer
{
	public:
		CPURayTracer(const RenderSetting& renderSetting);
		~CPURayTracer();

		void Start(const Scene& scene, const Camera& camera);
		void Stop();

		const Image* LatestImage();

	private:
		void Run(std::stop_token stopToken, const Scene& scene, const Camera& camera);

		RenderSetting m_RenderSetting;
		Image m_Back;
		Image m_Front;

		std::mutex m_Mutex;
		Image m_Latest;
		bool m_HasNewImage = false;
		
		std::jthread m_Worker;
		std::vector<uint32_t> m_Rows;
};