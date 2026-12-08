#pragma once
#include <glm/glm.hpp>

class Material;
struct HitRecord
{
    glm::vec3 point;
    glm::vec3 normal;
    float t;
    Material* material;   // was: glm::vec3 color
};