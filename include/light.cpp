#include "light.h"

PointLight::PointLight(float intensity, glm::vec3 pos, glm::vec3 color) : intensity(intensity), color(color), pos(pos) {
    return;
}

DirectionalLight::DirectionalLight(float intensity, glm::vec3 dir, glm::vec3 color) : intensity(intensity), color(color), dir(dir) {
    return;
}