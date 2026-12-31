#pragma once

struct RenderSetting
{
	uint32_t samples = 256;
	uint32_t maxDepth = 50;

	bool useBVH = true;

	bool operator==(const RenderSetting&) const = default;
};