#pragma once

#include "Hittable.h"

class Camera
{
	public:
		Camera(const glm::vec3& position = glm::vec3(0.0f), 
			const glm::vec3& lookAt = glm::vec3(0.0f, 0.0f, -1.0f),
			float fov = 90.0f)
			: m_Position(position), m_LookAt(lookAt), m_FOV(fov)
		{
		}

		const glm::vec3& Position() const { return m_Position; }
		const glm::vec3& LookAt() const { return m_LookAt; }
		const glm::vec3& Up() const { return m_Up; }
		const float& FOV() const { return m_FOV; }
		const float& DefocusAngle() const { return m_DefocusAngle; }
		const float& FocusDistance() const { return m_FocusDistance; }

	private:
		glm::vec3 m_Position = glm::vec3(0.0f);
		glm::vec3 m_LookAt = glm::vec3(0.0f, 0.0f, -1.0f);
		glm::vec3 m_Up = glm::vec3(0.0f, 1.0f, 0.0f);
		float m_FOV = 90.0f;

		float m_DefocusAngle = 0.6f;
		float m_FocusDistance = 10.0f;
};

class RayGenerator
{
	public:
		RayGenerator(const Camera& camera, uint32_t width, uint32_t height)
			: m_Camera(camera), m_Center(camera.Position())
		{
			float theta = glm::radians(camera.FOV());
			float h = tan(theta / 2.0f);
			float viewportHeight = 2.0f * h * camera.FocusDistance();
			float viewportWidth = viewportHeight * (float)width / (float)height;

			m_W = glm::normalize(camera.Position() - camera.LookAt());
			m_U = glm::normalize(glm::cross(camera.Up(), m_W));
			m_V = glm::cross(m_W, m_U);

			glm::vec3 viewportU = viewportWidth * m_U;
			glm::vec3 viewportV = viewportHeight * -m_V;

			m_PixelDeltaU = viewportU / (float)width;
			m_PixelDeltaV = viewportV / (float)height;

			const glm::vec3 viewportUpperLeft = m_Center - (camera.FocusDistance() * m_W) - viewportU / 2.0f - viewportV / 2.0f;
			m_Pixel00Loc = viewportUpperLeft + m_PixelDeltaU / 2.0f + m_PixelDeltaV / 2.0f;

			float defocusRadius = camera.FocusDistance() * tan(glm::radians(camera.DefocusAngle() / 2.0f));
			m_DefocusDiskU = defocusRadius * m_U;
			m_DefocusDiskV = defocusRadius * m_V;
		}

		Ray GetRay(float x, float y) const
		{
			glm::vec3 offset = SampleSquare();
			glm::vec3 pixelSample = m_Pixel00Loc
				+ ((x + offset.x) * m_PixelDeltaU)
				+ ((y + offset.y) * m_PixelDeltaV);
			glm::vec3 rayOrigin = (m_Camera.DefocusAngle() <= 0.0f) ? m_Center : DefocusDiskSample();
			glm::vec3 rayDirection = glm::normalize(pixelSample - rayOrigin);
			return Ray(rayOrigin, rayDirection);
		}
	private:
		glm::vec3 SampleSquare() const { return glm::vec3(Random() - 0.5f, Random() - 0.5f, 0.0f); }
		glm::vec3 DefocusDiskSample() const 
		{ 
			glm::vec3 p = RandomInUnitDisk();
			return m_Center + (p.x * m_DefocusDiskU) + (p.y * m_DefocusDiskV); 
		}

		const Camera& m_Camera;
		glm::vec3 m_Center;
		glm::vec3 m_Pixel00Loc;
		glm::vec3 m_PixelDeltaU, m_PixelDeltaV;
		glm::vec3 m_U, m_V, m_W;
		glm::vec3 m_DefocusDiskU;
		glm::vec3 m_DefocusDiskV;
};