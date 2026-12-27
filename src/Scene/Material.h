#pragma once

#include "Scene/Common.h"
#include "Scene/Hittable.h"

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

class Lambertian : public Material
{
	public:
		Lambertian(const glm::vec3& albedo)
			: m_Albedo(albedo)
		{
		}
		virtual bool Scatter(const Ray& rayIn, const HitRecord& hitRecord, glm::vec3& color, Ray& scatter) const override
		{
			glm::vec3 scatterDirection = hitRecord.normal + RandomUnitVector();
			if (glm::dot(scatterDirection, scatterDirection) < 1e-8f)
				scatterDirection = hitRecord.normal;
			scatter = Ray(hitRecord.point, scatterDirection);
			color = m_Albedo;
			return true;
		}
	private:
		glm::vec3 m_Albedo;
};

class Metal : public Material
{
	public:
		Metal(const glm::vec3& albedo, float fuzz)
			: m_Albedo(albedo), m_Fuzz(fuzz < 1.0f ? fuzz : 1.0f)
		{
		}
		virtual bool Scatter(const Ray& rayIn, const HitRecord& hitRecord, glm::vec3& color, Ray& scatter) const override
		{
			glm::vec3 reflected = glm::reflect(rayIn.Direction(), hitRecord.normal);
			reflected = reflected + m_Fuzz * RandomUnitVector();
			scatter = Ray(hitRecord.point, reflected);
			color = m_Albedo;
			return (glm::dot(scatter.Direction(), hitRecord.normal) > 0.0f);
		}
	private:
		glm::vec3 m_Albedo;
		float m_Fuzz;
};