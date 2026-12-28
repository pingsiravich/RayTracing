#pragma once

#include <limits>
#include <random>
#include <glm/glm.hpp>

const float pi = 3.14159265f;
const float infinity = std::numeric_limits<float>::infinity();

inline float DegreesToRadians(float degrees) { return degrees * pi / 180.0f; }
inline float RadiansToDegrees(float radians) { return radians * 180.0f / pi; }
inline float Random() 
{ 
	thread_local std::uniform_real_distribution<float> distribution(0.0f, 1.0f);
	thread_local std::mt19937 generator;
	return distribution(generator); 
}
inline float Random(float min, float max) { return min + (max - min) * Random(); }
inline glm::vec3 RandomVec3() { return glm::vec3(Random(), Random(), Random()); }
inline glm::vec3 RandomVec3(float min, float max) { return glm::vec3(Random(min, max), Random(min, max), Random(min, max)); }
inline int RandomInt(int min, int max) { return static_cast<int>(Random(min, max + 1)); }
inline glm::vec3 RandomUnitVector() 
{
	while (true) 
	{
		glm::vec3 p = RandomVec3(-1.0f, 1.0f);
		float lengthSquared = glm::dot(p, p);
		if (1e-6 < lengthSquared && lengthSquared <= 1.0f)
			return p / sqrt(lengthSquared);
	}
}
inline glm::vec3 RandomOnHemisphere(const glm::vec3& normal)
{
	glm::vec3 onUnitSphere = RandomUnitVector();
	if (glm::dot(onUnitSphere, normal) > 0.0f)
		return onUnitSphere;
	else
		return -onUnitSphere;
}
inline glm::vec3 RandomInUnitDisk()
{
	while (true)
	{
		glm::vec3 p = glm::vec3(Random(-1.0f, 1.0f), Random(-1.0f, 1.0f), 0.0f);
		if (glm::dot(p, p) < 1.0f)
			return p;
	}
}