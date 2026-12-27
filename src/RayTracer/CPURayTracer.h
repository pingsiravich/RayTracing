#pragma once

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

		const Image& GetLastImage() const { return m_LastImage; }

	private:
		RenderSetting m_RenderSetting;
		Image m_LastImage;

		// For Ray Tracing
		float m_AspectRatio = 1.0f;
		float m_FocalLength = 1.0f;
		glm::vec3 m_CameraCenter = glm::vec3(0.0f);
		std::vector<uint32_t> m_Rows;
};