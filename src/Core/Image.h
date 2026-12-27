#pragma once

#include <vector>
#include <glm/glm.hpp>

struct Image
{
    uint32_t width = 0;
    uint32_t height = 0;
	std::vector<uint64_t> pixels;   // RGBA16F packed as uint64_t
};