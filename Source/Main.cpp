#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"
#include "Scene.h"
#include "Sphere.h"

#include <cstdlib>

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

    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 0.0f, -5.0f }, 1.0f, glm::vec3{1.0f, 0.0f, 0.0f})); // Red sphere
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.0f, 0.0f, -5.0f }, 2.0f, glm::vec3{ 0.0f, 1.0f, 0.0f })); // Green sphere
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2.0f, 0.0f, -5.0f }, 1.0f, glm::vec3{ 0.0f, 0.0f, 1.0f })); // Blue sphere

	scene.Render(framebuffer, camera);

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