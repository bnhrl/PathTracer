#include "Renderer.h"
#include "Framebuffer.h"

#include <cstdlib>
#include <memory>
#include "Camera.h"
#include "Sphere.h"
#include "Plane.h"
#include "Scene.h"

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;
    constexpr float ASPECT_RATIO = (float)WIDTH / HEIGHT;

    Renderer renderer;
    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
        return 1;   // after SDL_Log(... SDL_GetError())

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
    Camera camera(ASPECT_RATIO);
    Scene scene;

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 0, 0, -5 }, 1.0f, glm::vec3{ 1, 0, 0 }));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 1, 0, -4 }, 1.0f, glm::vec3{ 0, 1, 0.5f }));

    bool quit = false;
    while (!quit)
    {
        // poll events: quit on window close or Escape

        framebuffer.Clear();
        scene.Render(framebuffer, camera);
        framebuffer.Update();
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}