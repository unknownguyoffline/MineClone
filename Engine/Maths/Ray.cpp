#include "Ray.hpp"
#include "Maths/Area.hpp"
#include <print>

float Ray::GetTriangleIntersection(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2) 
{
    glm::vec3 p0 = v1 - v0;
    glm::vec3 p1 = v2 - v0;

    glm::vec3 normal = glm::normalize(glm::cross(p0, p1));  
    float D = -glm::dot(normal, v0);


    float t = -(glm::dot(normal, origin) + D) / (glm::dot(normal, direction));

    glm::vec3 p = GetHitPosition(t);

    float k = triangleArea(v0, v1, v2);

    float u = triangleArea(p, v1, v2) / k;
    float v = triangleArea(v0, p, v2) / k;
    float w = triangleArea(v0, v1, p) / k;



    if(u + v + w > 1.f)
        return 0;

    if(u < 0.f || v < 0.f || w < 0.f)
        return 0;

    return t;
}
