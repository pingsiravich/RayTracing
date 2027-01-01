#pragma once

#include <memory>
#include "Core/Ray.h"
#include "Scene/Interval.h"
#include "Scene/AABB.h"

class Material;

class HitRecord
{
	public:
		glm::vec3 point;
		glm::vec3 normal;
		const Material* material = nullptr;
		float t;
		float u, v;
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
		virtual AABB BoundingBox() const = 0;
};

class Sphere : public Hittable
{
	public:
		Sphere(const glm::vec3& center, float radius, std::shared_ptr<Material> material)
			: m_Center(center), m_Radius(radius), m_Material(material)
		{
			glm::vec3 min = center - glm::vec3(radius);
			glm::vec3 max = center + glm::vec3(radius);
			m_BoundingBox = AABB(min, max);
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
			GetSphereUV(outwardNormal, rec.u, rec.v);
			rec.material = m_Material.get();
			return true;
		}
		virtual AABB BoundingBox() const override { return m_BoundingBox; }

	private:
		void GetSphereUV(const glm::vec3& p, float& u, float& v) const
		{
			float theta = std::acos(-p.y);
			float phi = std::atan2(-p.z, p.x) + pi;
			u = phi / (2.0f * pi);
			v = theta / pi;
		}

		glm::vec3 m_Center;
		float m_Radius;
		std::shared_ptr<Material> m_Material;
		AABB m_BoundingBox;
};

class HittableList : public Hittable
{
	public:
		HittableList() = default;
		HittableList(const std::vector<std::shared_ptr<Hittable>>& objects)
		{
			for (const auto& object : objects)
				Add(object);
		}
		HittableList(const std::shared_ptr<Hittable>& object)
		{
			Add(object);
		}
		void Add(const std::shared_ptr<Hittable>& object)
		{
			m_Objects.push_back(object);
			m_BoundingBox = AABB(m_BoundingBox, object->BoundingBox());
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
		virtual AABB BoundingBox() const override { return m_BoundingBox; }
		const std::vector<std::shared_ptr<Hittable>>& Objects() const { return m_Objects; }
		std::vector<std::shared_ptr<Hittable>>& Objects() { return m_Objects; }
	private:
		std::vector<std::shared_ptr<Hittable>> m_Objects;
		AABB m_BoundingBox;
};