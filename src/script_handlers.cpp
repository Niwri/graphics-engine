#include "script_handlers.h"

struct script_handler* scripts = NULL;
int script_capacity = -1;
int num_scripts = 0;

void setup_script_handler() {
    scripts = (struct script_handler*)malloc(sizeof(struct script_handler) * START_CAPACITY);
    script_capacity = START_CAPACITY;
    num_scripts = 0;

}

void config_script(void (*on_setup)(GLFWwindow*), void (*on_loop)(float), void (*on_input)(GLFWwindow*, float), void (*on_exit)(void)) {
    if(script_capacity == -1) {
        setup_script_handler();

    } else if(num_scripts >= script_capacity) {
        script_capacity += START_CAPACITY;
        scripts = (struct script_handler*)realloc(scripts, script_capacity * sizeof(struct script_handler));
    }

    scripts[num_scripts].on_setup = on_setup;
    scripts[num_scripts].on_loop = on_loop;
    scripts[num_scripts].on_input = on_input;
    scripts[num_scripts].on_exit = on_exit;

    num_scripts++;
}

void run_setups(GLFWwindow* window) {
    for(int i = 0; i < num_scripts; i++)
        scripts[i].on_setup(window);
}

void run_loops(float delta_t) {
    for(int i = 0; i < num_scripts; i++)
        scripts[i].on_loop(delta_t);
}

void run_exits() {
    for(int i = 0; i < num_scripts; i++)
        scripts[i].on_exit();
}

void run_inputs(GLFWwindow* window, float delta_t) {
    for(int i = 0; i < num_scripts; i++)
        scripts[i].on_input(window, delta_t);
}