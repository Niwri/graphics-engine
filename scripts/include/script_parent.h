#ifndef SCRIPT_PARENT_H
#define SCRIPT_PARENT_H

#include "script_handlers.h"
#include "settings.h"
#include "object.h"
#include "basic_shapes/shapes.h"

class Script {
    public:
        static void setup(GLFWwindow* window);
        static void input(GLFWwindow*, float delta_t);
        static void loop(float delta_t);
        static void exit();
};

#endif