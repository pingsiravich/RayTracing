#include <iostream>
#include <exception>

#include "Renderer/Renderer.h"
#include "Scene/Material.h"
#include "Scene/Texture.h"
#include "UI/RenderPanel.h"
#include <imgui/imgui.h>

static Scene BounceSphereScene()
{
    Scene scene;

    auto checker = std::make_shared<CheckerTexture>(0.32, glm::vec3(.2, .3, .1), glm::vec3(.9, .9, .9));
    scene.Add(std::make_shared<Sphere>(glm::vec3(0, -1000, 0), 1000, std::make_shared<Lambertian>(checker)));

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            auto choose_mat = Random();
            glm::vec3 center(a + 0.9 * Random(), 0.2, b + 0.9 * Random());

            if (glm::length(center - glm::vec3(4, 0.2, 0)) > 0.9) 
            {
                std::shared_ptr<Material> sphere_material;

                if (choose_mat < 0.8) {
                    // diffuse
                    auto albedo = RandomVec3() * RandomVec3();
                    sphere_material = std::make_shared<Lambertian>(albedo);
                    scene.Add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                }
                else if (choose_mat < 0.95) {
                    // metal
                    auto albedo = RandomVec3(0.5, 1);
                    auto fuzz = Random(0, 0.5);
                    sphere_material = std::make_shared<Metal>(albedo, fuzz);
                    scene.Add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                }
                else {
                    // glass
                    sphere_material = std::make_shared<Dielectric>(1.5);
                    scene.Add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto material1 = std::make_shared<Dielectric>(1.5);
    scene.Add(std::make_shared<Sphere>(glm::vec3(0, 1, 0), 1.0, material1));

    auto material2 = std::make_shared<Lambertian>(glm::vec3(0.4, 0.2, 0.1));
    scene.Add(std::make_shared<Sphere>(glm::vec3(-4, 1, 0), 1.0, material2));

    auto material3 = std::make_shared<Metal>(glm::vec3(0.7, 0.6, 0.5), 0.0);
    scene.Add(std::make_shared<Sphere>(glm::vec3(4, 1, 0), 1.0, material3));

    scene.BuildBVH();

    return scene;
}
static Scene CheckerSphereScene()
{
    Scene scene;

    auto checker = std::make_shared<CheckerTexture>(0.32, glm::vec3(.2, .3, .1), glm::vec3(.9, .9, .9));

    scene.Add(std::make_shared<Sphere>(glm::vec3(0, -10, 0), 10, make_shared<Lambertian>(checker)));
    scene.Add(std::make_shared<Sphere>(glm::vec3(0, 10, 0), 10, make_shared<Lambertian>(checker)));
    
    scene.BuildBVH();

    return scene;
}

static Camera BounceSphereCamera()
{
	return Camera(glm::vec3(13.0f, 2.0f, 3.0f), glm::vec3(0.0f, 0.0f, 0.0f), 20.0f);
}
static Camera CheckerSphereCamera()
{
    return Camera(glm::vec3(13.0f, 2.0f, 3.0f), glm::vec3(0.0f, 0.0f, 0.0f), 20.0f);
}

const uint32_t IMG_WIDTH = 1920;
const uint32_t IMG_HEIGHT = 1080;

int main()
{
	try
	{
		Window window(IMG_WIDTH, IMG_HEIGHT, "RayTracing");
        RenderSetting setting;
		RenderStats stats;
		Renderer renderer(window, setting, CheckerSphereScene(), CheckerSphereCamera());

		while (!window.ShouldClose())
		{
			window.PollEvents();

			if (window.IsMinimized())
			{
				window.WaitEvents();
				continue;
			}

            renderer.BeginUI();
            const RenderProgress p = renderer.Progress();
			const VkExtent2D extent = renderer.ImageExtent();
			stats.samples = renderer.SampleCount();
			stats.maxSamples = setting.samples;
            stats.width = extent.width;
			stats.height = extent.height;
			stats.startTime = p.startTime;
			stats.finishTime = p.finishTime;

            DrawRenderPanel(stats, setting);
			renderer.SetRenderSetting(setting);

            renderer.DrawFrame();
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << "\n";
		return EXIT_FAILURE;
	}
}