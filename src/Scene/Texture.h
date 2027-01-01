#pragma once

#include <memory>
#include <GLM/glm.hpp>

class Texture
{
	public:
		virtual ~Texture() = default;
		virtual glm::vec3 Value(float u, float v, const glm::vec3& p) const = 0;
};

class SolidColor : public Texture
{
	public:
		SolidColor(const glm::vec3& color) 
			: m_Color(color) 
		{
		}
		virtual glm::vec3 Value(float u, float v, const glm::vec3& p) const override { return m_Color; }
	private:
		glm::vec3 m_Color;
};

class CheckerTexture : public Texture
{
	public:
		CheckerTexture(float scale, std::shared_ptr<Texture> even, std::shared_ptr<Texture> odd)
			: m_InverseScale(1.0f / scale), m_Even(even), m_Odd(odd)
		{
		}
		CheckerTexture(float scale, const glm::vec3& color1, const glm::vec3& color2)
			: m_InverseScale(1.0f / scale), m_Even(std::make_shared<SolidColor>(color1)), m_Odd(std::make_shared<SolidColor>(color2))
		{
		}

		virtual glm::vec3 Value(float u, float v, const glm::vec3& p) const override
		{
			int xInteger = static_cast<int>(std::floor(p.x * m_InverseScale));
			int yInteger = static_cast<int>(std::floor(p.y * m_InverseScale));
			int zInteger = static_cast<int>(std::floor(p.z * m_InverseScale));

			bool isEven = (xInteger + yInteger + zInteger) % 2 == 0;

			return isEven ? m_Even->Value(u, v, p) : m_Odd->Value(u, v, p);
		}
	private:
		float m_InverseScale;
		std::shared_ptr<Texture> m_Even;
		std::shared_ptr<Texture> m_Odd;
};