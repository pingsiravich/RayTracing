#include <iostream>
#include <exception>

#include "Renderer/Renderer.h"
#include "Scene/SceneLibrary.h"
#include "UI/RenderPanel.h"
#include "UI/ScenePanel.h"
#include <imgui/imgui.h>

const uint32_t IMG_WIDTH = 1920;
const uint32_t IMG_HEIGHT = 1080;

static RenderStats CollectStats(const Renderer& renderer, const RenderSetting& setting)
{
	RenderStats stats;
	const RenderProgress p = renderer.Progress();
	const VkExtent2D extent = renderer.ImageExtent();

	stats.samples = renderer.SampleCount();
	stats.maxSamples = setting.samples;
	stats.width = extent.width;
	stats.height = extent.height;
	stats.startTime = p.startTime;
	stats.finishTime = p.finishTime;
	
	return stats;
}

int main()
{
	try
	{
		Window window(IMG_WIDTH, IMG_HEIGHT, "RayTracing");
        RenderSetting setting;
		RenderStats stats;
		int sceneIndex = 0;
		SceneSetup currentScene = SCENES[sceneIndex].create();
		Renderer renderer(window, setting, currentScene.scene, currentScene.camera);

		while (!window.ShouldClose())
		{
			window.PollEvents();

			if (window.IsMinimized())
			{
				window.WaitEvents();
				continue;
			}

            renderer.BeginUI();
			ImGui::Begin("Ray Tracing");
            DrawRenderPanel(CollectStats(renderer, setting), setting);
			const bool sceneChanged = DrawScenePanel(sceneIndex);
			ImGui::End();

			renderer.SetRenderSetting(setting);
			if (sceneChanged)
			{
				currentScene = SCENES[sceneIndex].create();
				renderer.SetScene(currentScene.scene);
				renderer.SetCamera(currentScene.camera);
			}

            renderer.DrawFrame();
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << "\n";
		return EXIT_FAILURE;
	}
}