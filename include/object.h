#ifndef OBJECT_H
#define OBJECT_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "glad.h"
#include <GLFW/glfw3.h>
#include <vector>
#include <string>

class Object {
    public:
        unsigned int VBO, VAO, EBO, TPO;
        std::vector<float> vertices;
        std::vector<unsigned int> indices;
        std::vector<float> textures;
        unsigned int shaderProgram;
        float textureAlpha;

        glm::vec3 rotateVec;
        glm::vec3 pos;

        std::string vertexShaderPath;
        std::string fragmentShaderPath;

        Object(std::vector<float>& vertices, std::vector<unsigned int>& indices, glm::vec3 rotateVec, glm::vec3 pos);
        void init();
        void vertexShader(std::string filePath);
        void fragmentShader(std::string filePath);
        void addTextures(const char* texturePath, int height, int width, int nrChannels);
        glm::mat4 getModel();
        void setRotate(glm::vec3 rotateVec);
        void setPos(glm::vec3 pos);
        void render();
};

class Camera {
    public:
        glm::mat4 projection;
        glm::vec3 up, front, right, pos;
        float yaw, pitch;
        float maxYaw, maxPitch;

        Camera(float fov, float aspectRatio, float nearPlane, float farPlane, glm::vec3 pos, float maxYaw, float maxPitch, float yaw = 0, float pitch = 0);
        void setPos(glm::vec3 pos);
        void setYaw(float yaw);
        void setPitch(float pitch);
        void addPos(glm::vec3 pos);
        void addYaw(float yaw);
        void addPitch(float pitch);

        glm::mat4 lookAt(glm::vec3 pos, glm::vec3 target, glm::vec3 up);

        glm::mat4 getView();
};

class ObjectManager {
    private:
        std::vector<Object*> listOfObjects;
        Camera* camera;
    public: 
        void renderAll();
        void addObject(Object* obj);
        void setCamera(Camera* camera);

};

extern ObjectManager object_manager;

#endif