#include <iostream>
#include "glad.h"
#include <GLFW/glfw3.h>
#include <fstream>
#include <sstream>
#include <string.h>
#include <cassert>
#include "object.h"
#include "util.h"
#include "script_handlers.h"
#include <vector>
#include "settings.h"
#include "basic_shapes/shapes.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}


void processInput(GLFWwindow* window, float delta_t) {
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    run_inputs(window, delta_t);
}

int main() {
    
    GLFWwindow* window;
    if(!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    window = glfwCreateWindow(WIDTH, HEIGHT, "Sandbox", NULL, NULL);
    if(window == NULL) {
        std::cout << "Could not open GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Could not load OpenGL" << std::endl;
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, 800, 600);
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

    // std::vector<float> verticesA = {
    //     0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    //     0.5f,-0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    //     -0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
    // };

    // std::vector<float> verticesB = {
    //     0.5f,-0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    //     -0.5f,-0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    //     -0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
    // };
    
    // std::vector<unsigned int> indicesA = { 
    //     0, 1, 2
    // };

    // std::vector<unsigned int> indicesB = {
    //     0, 1, 2
    // };

    // Object temp = Object(verticesA, indicesA, glm::vec3(0, 0, 0), glm::vec3(0, 0, -1.0f));
    // temp.vertexShader("shaders/vertex.glsl");
    // temp.fragmentShader("shaders/frag.glsl");
    // temp.init();
    // temp.addTextures("data/dirt.jpg");

    // Object tempB = Object(verticesB, indicesB, glm::vec3(0, 0, 0), glm::vec3(0, 0, -1.0f));
    // tempB.vertexShader("shaders/vertex.glsl");
    // tempB.fragmentShader("shaders/frag.glsl");
    // tempB.init();
    // tempB.addTextures("data/dirt.jpg");

    // object_manager.addObject(&temp);
    // object_manager.addObject(&tempB);
    

    // Cube temp = Cube(1, 1, glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), glm::vec3(0.5f, 0.5f, 0.5f), "data/dice.jpg");
    // object_manager.addObject(&temp);
    // Run all setups
    run_setups(window);

    std::cout << num_scripts << std::endl;
    double prevTime = glfwGetTime();
    double currTime = glfwGetTime();

    while(!glfwWindowShouldClose(window)) {
        currTime = glfwGetTime();
        float delta_t = static_cast<float>(currTime - prevTime);

        processInput(window, delta_t);
        // Run script loops
        run_loops(delta_t);

        
        glEnable(GL_DEPTH_TEST);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        object_manager.renderAll();

        glfwSwapBuffers(window);
        glfwPollEvents();

        prevTime = currTime;
    }

    
    // Run script exits
    run_exits();

    object_manager.free();

    glfwTerminate();

    return 0;
}