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
    constexpr int WIDTH = 1000;
    constexpr int HEIGHT = 1000;
    constexpr float ASPECT_RATIO = (float)WIDTH / HEIGHT;

    Renderer renderer;
    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
        return 1;   // after SDL_Log(... SDL_GetError())

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
    Camera camera(90.0f, ASPECT_RATIO);
    Scene scene;
    scene.SetSkyColor(glm::vec3(1.0f, 0.75f, 0.2f), glm::vec3(0.2f, 0.4f, 0.7f));
	scene.SetSkyColor(glm::vec3(0.2f), glm::vec3(0.4f));

	// My stuff
	for (int i = 1; i < 6; i++)
	{
		auto red = std::make_shared<Lambertian>(glm::vec3{ 1.0f, 0.8f, 0.8f });
		auto green_metallic = std::make_shared<Metal>(glm::vec3{ 0.8f, 1, 0.8f }, 0.0f);
		auto blue_dialetric = std::make_shared<Dielectric>(glm::vec3{ 0.8f, 0.8f, 1 }, 0.0f);
		auto yellow_emissive = std::make_shared<Emissive>(glm::vec3{ 1.0f, 0.8f, 0.8f }, i * 0.5f);

		scene.AddObject(std::make_unique<Plane> (glm::vec3{  0.0f, -1.25, -5 * i }, glm::vec3(0, 1, 0), red));
		scene.AddObject(std::make_unique<Sphere>(glm::vec3{  0.0f,  2.0f, -5 * i }, 1.0f, red));
		scene.AddObject(std::make_unique<Sphere>(glm::vec3{  1.0f,  0.0f, -4 * i }, 1.0f, blue_dialetric));
		scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -4.0f, -0.75, -6 * i }, 1.5f, green_metallic));
		scene.AddObject(std::make_unique<Sphere>(glm::vec3{  5.0f,  0.0f, -7 * i }, 1.2f, yellow_emissive));
	}



	//// Final
	////add ground plane
	//auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.8f, 0.8f, 0.8f });
	//scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -1.25f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

	//int amount = 3;
	//for (int a = -amount; a < amount; a++)
	//{
	//	for (int b = -amount; b < amount; b++)
	//	{
	//		glm::vec3 position{ a + 4.0f * Random::GetFloat(), 0.2f, b + 0.9f * Random::GetFloat() };
	//		position.z -= 5.0f;

	//		glm::vec3 largeSpherePosition{ 4.0f, 0.2f, 0.0f };

	//		if (glm::length(position - largeSpherePosition) > 0.9f)
	//		{
	//			std::shared_ptr<Material> sphereMaterial;

	//			// use random number for material type
	//			float chooseMaterial = Random::GetFloat();
	//			if (chooseMaterial < 0.7f)
	//			{
	//				// diffuse/lambertian material
	//				glm::vec3 albedo = glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f };

	//				sphereMaterial = std::make_shared<Lambertian>(albedo);
	//			}
	//			else if (chooseMaterial < 0.85f)
	//			{
	//				// metal/reflective material
	//				glm::vec3 albedo{
	//					Random::GetFloat(0.5f, 1.0f),
	//					Random::GetFloat(0.5f, 1.0f),
	//					Random::GetFloat(0.5f, 1.0f)
	//				};

	//				float fuzz = Random::GetFloat(0.0f, 0.5f);
	//				sphereMaterial = std::make_shared<Metal>(albedo, fuzz);
	//			}
	//			else if (chooseMaterial < 0.9f)
	//			{
	//				// dielectric/clear material
	//				glm::vec3 albedo = glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f };

	//				sphereMaterial = std::make_shared<Dielectric>(albedo, 1.0f);
	//			}
	//			else
	//			{
	//				// emissive material (emits light)
	//				glm::vec3 albedo = glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f };

	//				sphereMaterial = std::make_shared<Emissive>(albedo, Random::GetFloat(0.5f, 1.5f));
	//			}

	//			scene.AddObject(std::make_unique<Sphere>(position, 0.2f, sphereMaterial));
	//		}
	//	}
	//}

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
        scene.Render(framebuffer, camera, 800);
        framebuffer.Update();
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}