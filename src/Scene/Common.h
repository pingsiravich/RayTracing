#pragma once

#include <limits>
#include <random>

static std::uniform_real_distribution<float> distribution(0.0f, 1.0f);
static std::mt19937 generator;

const float pi = 3.14159265f;
const float infinity = std::numeric_limits<float>::infinity();

inline float DegreesToRadians(float degrees) { return degrees * pi / 180.0f; }
inline float RadiansToDegrees(float radians) { return radians * 180.0f / pi; }
inline float Random() { return distribution(generator); }
inline float Random(float min, float max) { return min + (max - min) * Random(); }