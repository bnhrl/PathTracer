#include "Intersection.h"

namespace Intersection {
    bool RaySphere(const Ray& ray, const glm::vec3& center, float radius,
        float tMin, float tMax, float& t)
    {
        // compute direction vector (ray origin - sphere center)
        glm::vec3 oc = ray.origin - center;

        // quadratic coefficients for ray–sphere intersection
        float a = glm::dot(ray.direction, ray.direction);
        float b = 2 * glm::dot(ray.direction, oc);
        float c = glm::dot(oc, oc) - (radius * radius);

        // discriminant => b² - 4ac
        float discriminant = (b * b) - (4 * a * c);

        // < 0 no hit, = 0 tangent (one hit), > 0 two hits
        if (discriminant >= 0) {
            // use the smaller root first (closest hit along the ray)
            t = (-b - sqrt(discriminant)) / (2 * a);
            if (t > tMin && t < tMax) {
                return true;
            }
            // if the nearest root wasn't valid, check the second one
            t = (-b + sqrt(discriminant)) / (2 * a);
            if (t > tMin && t < tMax) {
                return true;
            }
        }

        return false;
    }

    bool RayPlane(const Ray& ray, const glm::vec3& center, const glm::vec3& normal,
        float tMin, float tMax, float& t)
    {
        // how much the ray points along the normal (d • n)
        float denominator = glm::dot(ray.direction, normal);

        // 0 = the ray runs parallel to the plane: no hit
        if (std::abs(denominator) < std::numeric_limits<float>::epsilon()) {
            return false;
        }

        // t = (c - o) • n / (d • n)
        t = glm::dot(center - ray.origin, normal) / denominator;

        // a plane behind the ray gives t < 0, so tMin rejects it too
        return (t > tMin && t < tMax);
    }
}