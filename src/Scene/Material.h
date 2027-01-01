#pragma once

#include "Scene/Common.h"
#include "Scene/Hittable.h"
#include "Scene/Texture.h"

class Material
{
	public:
		virtual ~Material() = default;
		virtual bool Scatter(const Ray& rayIn, const HitRecord& hitRecord, glm::vec3& color, Ray& scatter) const
		{
			return false;
		}

	private:

};

struct ColorInput
{
	glm::vec3 tint = glm::vec3(1.0f);
	std::shared_ptr<Texture> texture;
};

class Lambertian : public Material
{
	public:
		Lambertian(const glm::vec3& albedo)
			: m_Albedo{ albedo, nullptr }
		{
		}
		Lambertian(std::shared_ptr<Texture> texture, const glm::vec3& albedo = glm::vec3(1.0f))
			: m_Albedo{ albedo, std::move(texture) }
		{
		}

		virtual bool Scatter(const Ray& rayIn, const HitRecord& hitRecord, glm::vec3& color, Ray& scatter) const override
		{
			glm::vec3 scatterDirection = hitRecord.normal + RandomUnitVector();
			if (glm::dot(scatterDirection, scatterDirection) < 1e-8f)
				scatterDirection = hitRecord.normal;
			scatter = Ray(hitRecord.point, scatterDirection);
			if(m_Albedo.texture)
				color = m_Albedo.texture->Value(hitRecord.u, hitRecord.v, hitRecord.point) * m_Albedo.tint;
			else
				color = m_Albedo.tint;
			return true;
		}
	private:
		ColorInput m_Albedo;
};

class Metal : public Material
{
	public:
		Metal(const glm::vec3& albedo, float fuzz)
			: m_Albedo{ albedo, nullptr }, m_Fuzz(fuzz < 1.0f ? fuzz : 1.0f)
		{
		}
		Metal(std::shared_ptr<Texture> texture, float fuzz, const glm::vec3& albedo = glm::vec3(1.0f))
			: m_Albedo{ albedo, std::move(texture) }, m_Fuzz(fuzz < 1.0f ? fuzz : 1.0f)
		{
		}
		virtual bool Scatter(const Ray& rayIn, const HitRecord& hitRecord, glm::vec3& color, Ray& scatter) const override
		{
			glm::vec3 reflected = glm::normalize(glm::reflect(rayIn.Direction(), hitRecord.normal));
			reflected = reflected + m_Fuzz * RandomUnitVector();
			scatter = Ray(hitRecord.point, reflected);
			if (m_Albedo.texture)
				color = m_Albedo.texture->Value(hitRecord.u, hitRecord.v, hitRecord.point) * m_Albedo.tint;
			else
				color = m_Albedo.tint;
			return (glm::dot(scatter.Direction(), hitRecord.normal) > 0.0f);
		}
	private:
		ColorInput m_Albedo;
		float m_Fuzz;
};

class Dielectric : public Material
{
	public:
		Dielectric(float refractiveIndex)
			: m_RefractiveIndex(refractiveIndex)
		{
		}
		virtual bool Scatter(const Ray& rayIn, const HitRecord& hitRecord, glm::vec3& color, Ray& scatter) const override
		{
			color = glm::vec3(1.0f);
			float refractionRatio = hitRecord.frontFace ? (1.0f / m_RefractiveIndex) : m_RefractiveIndex;

			glm::vec3 unitDirection = glm::normalize(rayIn.Direction());
			float cosTheta = std::min(glm::dot(-unitDirection, hitRecord.normal), 1.0f);
			float sinTheta = sqrt(1.0f - cosTheta * cosTheta);
			
			bool cannotRefract = refractionRatio * sinTheta > 1.0f;
			glm::vec3 direction;
			if (cannotRefract || Reflectance(cosTheta, refractionRatio) > Random())
				direction = glm::reflect(unitDirection, hitRecord.normal);
			else
				direction = glm::refract(unitDirection, hitRecord.normal, refractionRatio);

			scatter = Ray(hitRecord.point, direction);
			return true;
		}
	private:
		float m_RefractiveIndex;
		static float Reflectance(float cosine, float refIdx)
		{
			float r0 = (1.0f - refIdx) / (1.0f + refIdx);
			r0 = r0 * r0;
			return r0 + (1.0f - r0) * pow((1.0f - cosine), 5.0f);
		}
};