#pragma once
#include "Ray.h"

class Intersection {
    public:
        static bool RaySphere(const Ray& ray, const glm::vec3& center, float radius,
            float tMin, float tMax, float& t);

        static bool RayPlane(const Ray& ray, const glm::vec3& center, const glm::vec3& normal,
            float tMin, float tMax, float& t);
};