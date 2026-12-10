#include "Scene.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Random.h"
#include "RayColor.h"

#include <iostream>


void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples)
{
    // make sure there is at least one sample
    numSamples = glm::max<size_t>(1, numSamples);

    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            // accumulate the color contributions for this pixel
            glm::vec3 color{ 0.0f, 0.0f, 0.0f };
            for (size_t i = 0; i < numSamples; i++)
            {
                // get a random location within the pixel for this sample
                glm::vec2 offset{ Random::GetFloat(), Random::GetFloat() };

                // convert pixels to normalized uv coordinates
                float u = (x + offset.x) / framebuffer.GetWidth();
                float v = 1 - ((y + offset.y) / framebuffer.GetHeight());
                glm::vec2 uv{ u, v };

                // generate ray from camera through viewport
                Ray ray = camera.GetRay(uv);

                // trace ray
                color += Trace(ray, 5);
            }

            // average the accumulated sample colors
            color /= (float)numSamples;
            // set the framebuffer pixel
            framebuffer.SetPixel(x, y, color);
        }
        std::cout << "y: " << y << "\t / " << framebuffer.GetHeight() << "\n";
    }
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
    m_objects.push_back(std::move(object));
}

glm::vec3 Scene::Trace(const Ray& ray, int depth)
{
    // out of bounces: no more light
    if (depth <= 0) return glm::vec3{ 0 };

    HitRecord record;
    bool hit = false;
    float closest = std::numeric_limits<float>::infinity();
    for (auto& object : m_objects)
    {
        if (object->Hit(ray, 0.01f, closest, record))
        {
            closest = record.t;
            hit = true;
        }
    }

    // missed everything: the sky lights the ray
    if (!hit) return GetSkyColor(ray);

    glm::vec3 attenuation;
    Ray scattered;
    if (record.material->Scatter(ray, record, attenuation, scattered))
    {
        return attenuation * Trace(scattered, depth - 1);
    }

    // Scatter returned false: an Emissive returns its light,
    // anything else (a metal ray under the surface) returns black
    return record.material->GetEmission();
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    // get color from ray
    glm::vec3 color = glm::mix(m_skyBottom, m_skyTop, ray.direction);
    return color;
}
