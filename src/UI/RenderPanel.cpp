#include "RenderPanel.h"

#include <imgui/imgui.h>

void DrawRenderPanel(const RenderStats& stats, RenderSetting& setting)
{
    ImGui::Begin("Render Stats");
	ImGui::Text("Resolution: %u x %u", stats.width, stats.height);
    ImGui::Text("Samples: %u / %u", stats.samples, stats.maxSamples);
	auto end = stats.finishTime < stats.startTime ? std::chrono::steady_clock::now() : stats.finishTime;
    ImGui::Text("Total Time: %.3f s", std::chrono::duration<float, std::milli>(end - stats.startTime).count() / 1000.0f);
    ImGui::Checkbox("Use BVH", &setting.useBVH);
	ImGui::End();
}