#pragma once

#include <memory>
#include <stdexcept>
#include <GLM/glm.hpp>
#include <stb/stb_image.h>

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

class ImageTexture : public Texture
{
	public:
		ImageTexture(const std::string& filename)
		{
			m_Pixels = stbi_loadf(filename.c_str(), &m_Width, &m_Height, &m_Channels, 3);
			if(!m_Pixels)
				throw std::runtime_error("Failed to load texture image: " + filename);
		}
		~ImageTexture()
		{
			stbi_image_free(m_Pixels);
		}
		virtual glm::vec3 Value(float u, float v, const glm::vec3& p) const override
		{
			u = Interval(0.0f, 1.0f).Clamp(u);
			v = 1.0f - Interval(0.0f, 1.0f).Clamp(v);

			int i = std::min(static_cast<int>(u * m_Width), m_Width - 1);
			int j = std::min(static_cast<int>(v * m_Height), m_Height - 1);
			const float* pixel = m_Pixels + (j * m_Width + i) * 3;

			return glm::vec3(pixel[0], pixel[1], pixel[2]);
		}
	private:
		int m_Width;
		int m_Height;
		int m_Channels;
		float* m_Pixels;
};