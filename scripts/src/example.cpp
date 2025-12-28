#include "script_parent.h"
#include <iostream>
#include <cmath>

class Example {
    private:
        static double prevXpos, prevYpos;
        static bool pressed;

    public:
    
        static Camera* camera;
        static void setup(GLFWwindow* window);

        static void input(GLFWwindow* window, float delta_t);

        static void loop(float delta_t);

        static void exit();

        static void mouse_callback(GLFWwindow* window, double xpos, double ypos);
};

Camera* Example::camera = nullptr;
double Example::prevXpos = -1;
double Example::prevYpos = -1;
bool Example::pressed = false;

void Example::setup(GLFWwindow* window) {
    std::cout << "Successfully added script!" << std::endl;
    
    camera = new Camera(45.0f, ASPECT_RATIO, 0.1f, 100.0f, glm::vec3(0.0f, 0.0f, 1.0f), -1, 80.0f);
    object_manager.setCamera(camera);

    glfwSetCursorPosCallback(window, Example::mouse_callback);
    
    Cube* temp = new Cube(1, 1, glm::vec3(0, 0, 0), glm::vec3(0, 0, 0), "data/dice.jpg", "data/dice.mtl");
    // temp->setMaterial({
    //     glm::vec3(0.5f, 0.5f, 0.5f),
    //     glm::vec3(0.5f, 0.5f, 0.5f),
    //     glm::vec3(0.5f, 0.5f, 0.5f),
    //     1.0,
    // });

    PointLight* light = new PointLight(0.3f, glm::vec3(-1.1, 0, 0), glm::vec3(1.0f, 0.65f, 0));
    object_manager.addObject(temp);
    object_manager.addPointLight(light);
    
}

void Example::exit() {
    free(camera);
}

void Example::input(GLFWwindow* window, float delta_t) {
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        Example::camera->addPos(Example::camera->front * delta_t);
    }
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        Example::camera->addPos(-Example::camera->front * delta_t);
    }

    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        Example::camera->addPos(Example::camera->right * delta_t);
    }
    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        Example::camera->addPos(-Example::camera->right * delta_t);
    }
    if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        Example::camera->addPos(Example::camera->up * delta_t);
    }
    if(glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        Example::camera->addPos(-Example::camera->up * delta_t);
    }
}

void Example::loop(float delta_t) {
}

void Example::mouse_callback(GLFWwindow* window, double xpos, double ypos) {

    if(Example::prevYpos == -1 || Example::prevXpos == -1) {
        Example::prevYpos = ypos;
        Example::prevXpos = xpos;
    }

    float deltaX = static_cast<float>(xpos - prevXpos);
    float deltaY = static_cast<float>(prevYpos - ypos);

    Example::prevXpos = xpos;
    Example::prevYpos = ypos;

    bool isPressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    
    if(isPressed && !Example::pressed) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }

    if(isPressed) {
        Example::camera->addYaw(deltaX / 180.0f * static_cast<float>(M_PI));
        Example::camera->addPitch(deltaY / 180.0f * static_cast<float>(M_PI));
    }

    if(!isPressed && Example::pressed) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }

    Example::pressed = isPressed;

}


REGISTER_SCRIPT(Example, Example::setup, Example::input, Example::loop, Example::exit);