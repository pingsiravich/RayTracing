#pragma once

#include <cstdint>
#include <chrono>

#include "Scene/RenderSetting.h"

struct RenderStats
{
    uint32_t samples;
    uint32_t maxSamples;

	uint32_t width;
	uint32_t height;

	std::chrono::steady_clock::time_point startTime;
	std::chrono::steady_clock::time_point finishTime;
};

void DrawRenderPanel(const RenderStats& stats, RenderSetting& setting);