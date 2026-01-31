#pragma once
#include <glm/glm.hpp>

struct Ray
{
    glm::vec3 origin, direction;

    glm::vec3 GetHitPosition(float t)
    {
        return origin + (t * direction);
    }

    float GetTriangleIntersection(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2);
};