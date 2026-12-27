#pragma once

#include <memory>
#include "Core/Ray.h"
#include "Scene/Interval.h"

class Material;

class HitRecord
{
	public:
		glm::vec3 point;
		glm::vec3 normal;
		const Material* material = nullptr;
		float t;
		bool frontFace;
		inline void SetFaceNormal(const Ray& r, const glm::vec3& outwardNormal)
		{
			frontFace = glm::dot(r.Direction(), outwardNormal) < 0.0f;
			normal = frontFace ? outwardNormal : -outwardNormal;
		}
};

class Hittable
{
	public:
		virtual ~Hittable() = default;
		virtual bool Hit(const Ray& r, Interval interval, HitRecord& rec) const = 0;
};

class Sphere : public Hittable
{
	public:
		Sphere(const glm::vec3& center, float radius, std::shared_ptr<Material> material)
			: m_Center(center), m_Radius(radius), m_Material(material)
		{
		}
		virtual bool Hit(const Ray& r, Interval interval, HitRecord& rec) const override
		{
			glm::vec3 oc = r.Origin() - m_Center;
			float a = glm::dot(r.Direction(), r.Direction());
			float half_b = glm::dot(oc, r.Direction());
			float c = glm::dot(oc, oc) - m_Radius * m_Radius;
			float discriminant = half_b * half_b - a * c;
			
			if (discriminant < 0.0f)
				return false;
			
			float sqrtDiscriminant = sqrt(discriminant);
			float root = (-half_b - sqrtDiscriminant) / a;
			if (!interval.Surrounds(root))
			{
				root = (-half_b + sqrtDiscriminant) / a;
				if (!interval.Surrounds(root))
					return false;
			}

			rec.t = root;
			rec.point = r.At(rec.t);
			glm::vec3 outwardNormal = (rec.point - m_Center) / m_Radius;
			rec.SetFaceNormal(r, outwardNormal);
			rec.material = m_Material.get();
			return true;
		}

	private:
		glm::vec3 m_Center;
		float m_Radius;
		std::shared_ptr<Material> m_Material;
};

class HittableList : public Hittable
{
	public:
		HittableList() = default;
		HittableList(const std::vector<std::shared_ptr<Hittable>>& objects)
			: m_Objects(objects) 
		{
		}
		void Add(const std::shared_ptr<Hittable>& object)
		{
			m_Objects.push_back(object);
		}
		virtual bool Hit(const Ray& r, Interval interval, HitRecord& rec) const override
		{
			HitRecord tempRec;
			bool hitAnything = false;
			float closestSoFar = interval.Max();
			for (const auto& object : m_Objects)
			{
				if (object->Hit(r, Interval(interval.Min(), closestSoFar), tempRec))
				{
					hitAnything = true;
					closestSoFar = tempRec.t;
					rec = tempRec;
				}
			}
			return hitAnything;
		}
	private:
		std::vector<std::shared_ptr<Hittable>> m_Objects;
};