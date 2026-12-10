#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"
#include "Material.h"
#include "Random.h"

#include <cstdlib>
#include <glm/glm.hpp>

#define GLM_ENABLE_EXPERIMENTAL

#include <glm/gtx/color_space.hpp>

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;
	float aspectRatio = static_cast<float>(WIDTH) / static_cast<float>(HEIGHT);

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
	Camera camera(aspectRatio);
	Scene scene;

	// add ground plane
	auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });
	scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, 0.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

	for (int a = -11; a < 11; a++)
	{
		for (int b = -11; b < 11; b++)
		{
			glm::vec3 position{ a + 0.9f * Random::GetFloat(), 0.2f, b + 0.9f * Random::GetFloat() };

			glm::vec3 largeSpherePosition{ 4.0f, 0.2f, 0.0f };

			if (glm::length(position - largeSpherePosition) > 0.9f)
			{
				std::shared_ptr<Material> sphereMaterial;

				// use random number for material type
				float chooseMaterial = Random::GetFloat();
				if (chooseMaterial < 0.7f)
				{
					// diffuse/lambertian material
					glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

					sphereMaterial = std::make_shared<Lambertian>(albedo);
				}
				else if (chooseMaterial < 0.85f)
				{
					// metal/reflective material
					glm::vec3 albedo{
						Random::GetFloat(0.5f, 1.0f),
						Random::GetFloat(0.5f, 1.0f),
						Random::GetFloat(0.5f, 1.0f)
					};

					float fuzz = Random::GetFloat(0.0f, 0.5f);
					sphereMaterial = std::make_shared<Metal>(albedo, fuzz);
				}
				else if (chooseMaterial < 0.9f)
				{
					// dielectric/clear material
					glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

					sphereMaterial = std::make_shared<Dielectric>(albedo, 1.0f);
				}
				else
				{
					// emissive material (emits light)
					glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

					sphereMaterial = std::make_shared<Emissive>(albedo, Random::GetFloat(2.0f, 5.0f));
				}

				scene.AddObject(std::make_unique<Sphere>(position, 0.2f, sphereMaterial));
			}
		}
	}

	// place large spheres in the scene
	auto material1 = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 1.5f);
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 1.0f, 0.0f }, 1.0f, material1));

	auto material2 = std::make_shared<Lambertian>(glm::vec3{ 0.4f, 0.2f, 0.1f });
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -4.0f, 1.0f, 0.0f }, 1.0f, material2));

	auto material3 = std::make_shared<Metal>(glm::vec3{ 0.7f, 0.6f, 0.5f }, 0.0f);
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 4.0f, 1.0f, 0.0f }, 1.0f, material3));

	scene.Render(framebuffer, camera, 150);

    bool quit = false;

    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit)
            break;

        // Clear the framebuffer to black.
        //framebuffer.Clear();

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}