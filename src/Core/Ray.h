#pragma once

#include <glm/glm.hpp>

class Ray
{
	public:
		Ray() {}
		Ray(const glm::vec3& origin, const glm::vec3& direction)
			: origin(origin), direction(direction) 
		{
		}

		const glm::vec3& Origin() const { return origin; }
		const glm::vec3& Direction() const { return direction; }

		glm::vec3 At(float t) const
		{
			return origin + t * direction;
		}

	private:
		glm::vec3 origin;
		glm::vec3 direction;
};