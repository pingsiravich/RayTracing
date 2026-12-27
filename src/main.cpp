#include <iostream>
#include <exception>

#include "Renderer/Renderer.h"
#include "Scene/Material.h"

static Scene CreateScene()
{
	auto ground = std::make_shared<Lambertian>(glm::vec3(0.8f, 0.8f, 0.0f));
	auto center = std::make_shared<Lambertian>(glm::vec3(0.1f, 0.2f, 0.5f));
	auto left = std::make_shared<Metal>(glm::vec3(0.8f, 0.8f, 0.8f), 0.3f);
	auto right = std::make_shared<Metal>(glm::vec3(0.8f, 0.6f, 0.2f), 1.0f);

	Scene scene;
	scene.Add(std::make_shared<Sphere>(glm::vec3(0.0f, -100.5f, -1.0f), 100.0f, ground));
	scene.Add(std::make_shared<Sphere>(glm::vec3(0.0f, 0.0f, -1.2f), 0.5f, center));
	scene.Add(std::make_shared<Sphere>(glm::vec3(-1.0f, 0.0f, -1.0f), 0.5f, left));
	scene.Add(std::make_shared<Sphere>(glm::vec3(1.0f, 0.0f, -1.0f), 0.5f, right));
	return scene;
}

int main()
{
	try
	{
		Window window(1920, 1080, "CPU Ray Tracer");
		Renderer renderer(window, RenderSetting{}, CreateScene(), Camera{});

		while (!window.ShouldClose())
		{
			window.PollEvents();

			if (window.IsMinimized())
			{
				window.WaitEvents();
				continue;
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