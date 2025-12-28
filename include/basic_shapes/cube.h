#ifndef CUBE_H
#define CUBE_H

#include "object.h"
#include <string>

class Cube : public Object {
    public:
        double width, height;

        Cube(
            double width = 1, 
            double height = 1, 
            glm::vec3 pos = glm::vec3(0, 0, 0), 
            glm::vec3 rotate = glm::vec3(0, 0, 0), 
            std::string texturePath = "",
            std::string materialPath = ""
        );
};

#endif