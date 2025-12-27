#ifndef SCRIPT_HANDLERS_H
#define SCRIPT_HANDLERS_H


#include <cstdlib>
#include <iostream>
#include "glad.h"
#include <GLFW/glfw3.h>

#define START_CAPACITY 8


extern struct script_handler* scripts;
extern int num_scripts;

struct script_handler {
    void (*on_setup)(GLFWwindow*);
    void (*on_loop)(float);
    void (*on_input)(GLFWwindow*, float);
    void (*on_exit)(void);
};

void setup_script_handler();

void config_script(void (*on_setup)(GLFWwindow*), void (*on_loop)(float), void (*on_input)(GLFWwindow*, float), void (*on_exit)(void));

#define REGISTER_SCRIPT(NAME, ON_SETUP, ON_INPUT, ON_LOOP, ON_EXIT) \
    struct ScriptRegister_##NAME { \
        ScriptRegister_##NAME() { config_script(ON_SETUP, ON_LOOP, ON_INPUT, ON_EXIT); } \
    }; \
    inline ScriptRegister_##NAME _script_register_instance_##NAME;
#endif

void run_setups(GLFWwindow* window);

void run_loops(float delta_t);

void run_exits();

void run_inputs(GLFWwindow* window, float delta_t);