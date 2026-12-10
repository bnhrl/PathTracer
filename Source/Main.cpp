#include "Renderer.h"
#include "Framebuffer.h"

#include <cstdlib>
#include <memory>
#include "Camera.h"
#include "Sphere.h"
#include "Plane.h"
#include "Scene.h"
#include <iostream>
#include "Random.h"

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 1200;
    constexpr int HEIGHT = 1000;
    constexpr float ASPECT_RATIO = (float)WIDTH / HEIGHT;

    Renderer renderer;
    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
        return 1;   // after SDL_Log(... SDL_GetError())

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
    Camera camera(90.0f, ASPECT_RATIO);
    Scene scene;
    scene.SetSkyColor(glm::vec3(1.0f, 0.75f, 0.2f), glm::vec3(0.2f, 0.4f, 0.7f));

	// add ground plane
	auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.8f, 0.8f, 0.8f });
	scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -1.25f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

	int amount = 11;
	for (int a = -amount; a < amount; a++)
	{
		for (int b = -amount; b < amount; b++)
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
					glm::vec3 albedo = glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f };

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
					glm::vec3 albedo = glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f };

					sphereMaterial = std::make_shared<Dielectric>(albedo, 1.0f);
				}
				else
				{
					// emissive material (emits light)
					glm::vec3 albedo = glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f };

					sphereMaterial = std::make_shared<Emissive>(albedo, Random::GetFloat(2.0f, 5.0f));
				}

				scene.AddObject(std::make_unique<Sphere>(position, 0.2f, sphereMaterial));
			}
		}
	}

    bool quit = false;
    while (!quit)
    {
        // poll events: quit on window close or Escape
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

        framebuffer.Clear();
        scene.Render(framebuffer, camera, 150);
        framebuffer.Update();
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}