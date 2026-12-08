#pragma once

#include <glm/glm.hpp>

struct Ray
{
    glm::vec3 origin { 0.f };
    glm::vec3 direction { 0.f };

    Ray() = default;
    Ray(glm::vec3 origin, glm::vec3 direction) {
        this->origin = origin;
        this->direction = direction;
    }

    glm::vec3 operator*(float t) {
        return this->At(t);
    }
    glm::vec3 At(float t) const {
        return origin + direction * t;
    }
};