#pragma once

#include "Hittable.h"

class Camera
{
	public:
		const glm::vec3& Center() const { return m_Center; }
		const float& FocalLength() const { return m_FocalLength; }
		const float& ViewportHeight() const { return m_ViewportHeight; }

	private:
		glm::vec3 m_Center = glm::vec3(0.0f);
		float m_FocalLength = 1.0f;
		float m_ViewportHeight = 2.0f;
};

class RayGenerator
{
	public:
		RayGenerator(const Camera& camera, uint32_t width, uint32_t height)
			: m_Center(camera.Center())
		{
			const float viewportWidth = camera.ViewportHeight() * (float)width / (float)height;
			const glm::vec3 viewportU = glm::vec3(viewportWidth, 0.0f, 0.0f);
			const glm::vec3 viewportV = glm::vec3(0.0f, -camera.ViewportHeight(), 0.0f);

			m_PixelDeltaU = viewportU / (float)width;
			m_PixelDeltaV = viewportV / (float)height;

			const glm::vec3 upperLeft = m_Center - viewportU / 2.0f - viewportV / 2.0f - glm::vec3(0.0f, 0.0f, camera.FocalLength());
			m_Pixel00Loc = upperLeft + m_PixelDeltaU / 2.0f + m_PixelDeltaV / 2.0f;
		}

		Ray GetRay(float x, float y) const
		{
			glm::vec3 offset = SampleSquare();
			glm::vec3 pixelSample = m_Pixel00Loc
				+ ((x + offset.x) * m_PixelDeltaU)
				+ ((y + offset.y) * m_PixelDeltaV);
			glm::vec3 rayOrigin = m_Center;
			glm::vec3 rayDirection = glm::normalize(pixelSample - rayOrigin);
			return Ray(rayOrigin, rayDirection);
		}
	private:
		glm::vec3 SampleSquare() const { return glm::vec3(Random() - 0.5f, Random() - 0.5f, 0.0f); }

		glm::vec3 m_Center;
		glm::vec3 m_Pixel00Loc;
		glm::vec3 m_PixelDeltaU, m_PixelDeltaV;
};