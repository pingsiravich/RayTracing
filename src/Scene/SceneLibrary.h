#pragma once

#include "Scene/Scene.h"
#include "Scene/Camera.h"
#include "Scene/Material.h"
#include "Scene/Texture.h"

struct SceneSetup
{
	Scene scene;
	Camera camera;
};

inline SceneSetup BounceSphere()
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

	Camera camera(glm::vec3(13.0f, 2.0f, 3.0f), glm::vec3(0.0f, 0.0f, 0.0f), 20.0f);

    return { scene, camera };
}
inline SceneSetup CheckerSphere()
{
    Scene scene;

    auto checker = std::make_shared<CheckerTexture>(0.32, glm::vec3(.2, .3, .1), glm::vec3(.9, .9, .9));

    scene.Add(std::make_shared<Sphere>(glm::vec3(0, -10, 0), 10, make_shared<Lambertian>(checker)));
    scene.Add(std::make_shared<Sphere>(glm::vec3(0, 10, 0), 10, make_shared<Lambertian>(checker)));

    scene.BuildBVH();

	Camera camera(glm::vec3(13.0f, 2.0f, 3.0f), glm::vec3(0.0f, 0.0f, 0.0f), 20.0f);

    return { scene, camera };
}

inline SceneSetup Earth()
{
    Scene scene; 
    auto earth_texture = std::make_shared<ImageTexture>("Textures/earthmap.jpg");
    auto earth_surface = std::make_shared<Lambertian>(earth_texture);
    auto globe = std::make_shared<Sphere>(glm::vec3(0, 0, 0), 2, earth_surface);
	scene.Add(globe);
    scene.BuildBVH();

	Camera camera(glm::vec3(0.0f, 0.0f, 12.0f), glm::vec3(0.0f, 0.0f, 0.0f), 20.0f);

	return { scene, camera };
}

struct SceneEntry
{
    const char* name;
    SceneSetup (*create)();
};
inline constexpr SceneEntry SCENES[] = 
{
    { "Bounce Sphere", BounceSphere },
    { "Checker Sphere", CheckerSphere },
	{ "Earth", Earth },
};