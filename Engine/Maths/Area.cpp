#include "Area.hpp"

double triangleArea(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2) 
{
    glm::vec3 p1 = v1 - v0;    
    glm::vec3 p2 = v2 - v0;    

    glm::vec3 c = glm::cross(p1, p2);

    return 0.5 * glm::length(c);
}

