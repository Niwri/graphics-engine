#ifndef LIGHT_H
#define LIGHT_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "glad.h"
#include <GLFW/glfw3.h>


class PointLight {
    public:
        glm::vec3 pos;
        float intensity;
        glm::vec3 color;

        PointLight(float intensity = 0.2f, glm::vec3 pos = glm::vec3(0, 0, 0), glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f));
};

class DirectionalLight {
    public:
        glm::vec3 dir;
        float intensity;
        glm::vec3 color;

        DirectionalLight(float intensity = 0.2f, glm::vec3 dir = glm::vec3(0, 0, 0), glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f));
};

#endif