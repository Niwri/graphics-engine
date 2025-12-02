#include <iostream>
#include "glad.h"
#include <GLFW/glfw3.h>
#include <fstream>
#include <sstream>
#include <string.h>
#include <cassert>
#include "object.hpp"
#include "util.hpp"
#include <vector>


#define WIDTH 800
#define HEIGHT 600
#define ASPECT_RATIO (float(WIDTH) / float(HEIGHT))

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window) {
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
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

    std::vector<float> verticesA = {
        0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        0.5f,-0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
    };

    std::vector<float> verticesB = {
        0.5f,-0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        -0.5f,-0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
    };
    
    std::vector<unsigned int> indicesA = { 
        0, 1, 2
    };

    std::vector<unsigned int> indicesB = {
        0, 1, 2
    };

    ObjectManager manager;

    Object temp = Object(verticesA, indicesA, glm::vec3(0, 0, 0), glm::vec3(0, 0, -1.0f));
    temp.vertexShader("shaders/vertex.glsl");
    temp.fragmentShader("shaders/frag.glsl");
    temp.init();
    temp.addTextures("data/dirt.jpg", 512, 512, 3);

    Object tempB = Object(verticesB, indicesB, glm::vec3(0, 0, 0), glm::vec3(0, 0, -1.0f));
    tempB.vertexShader("shaders/vertex.glsl");
    tempB.fragmentShader("shaders/frag.glsl");
    tempB.init();
    tempB.addTextures("data/dirt.jpg", 512, 512, 3);

    manager.addObject(&temp);
    manager.addObject(&tempB);

    Camera camera = Camera(45.0f, ASPECT_RATIO, 0.1f, 100.0f, glm::vec3(0.0f, 0.0f, 1.0f), -1, 80.0f);
    manager.setCamera(&camera);
    while(!glfwWindowShouldClose(window)) {
        processInput(window);
        
        glEnable(GL_DEPTH_TEST);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        manager.renderAll();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}