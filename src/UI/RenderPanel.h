#pragma once

#include <cstdint>
#include <chrono>

struct RenderStats
{
    uint32_t samples;
    uint32_t maxSamples;
	std::chrono::steady_clock::time_point startTime;
	std::chrono::steady_clock::time_point finishTime;
};

void DrawRenderPanel(const RenderStats& stats);