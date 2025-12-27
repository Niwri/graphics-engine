#ifndef SPHERE_H
#define SPHERE_H

#include "object.h"
#include <string>

class Sphere : public Object {
    public:
        glm::vec3 radius;

        Sphere(glm::vec3 radius = glm::vec3(1, 1, 1), glm::vec3 pos = glm::vec3(0, 0, 0), glm::vec3 rotate = glm::vec3(0, 0, 0), std::string texturePath = "");
        
};

#endif