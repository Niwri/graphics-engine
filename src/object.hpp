#ifndef OBJECT_H
#define OBJECT_H

#include <vector>
#include "util.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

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
        glm::vec3 pos;
        float yaw, pitch;
        float maxYaw, maxPitch;

        Camera(float fov, float aspectRatio, float nearPlane, float farPlane, glm::vec3 pos, float maxYaw, float maxPitch);
        void setPos(glm::vec3 pos);
        void setYaw(float yaw);
        void setPitch(float pitch);
        void addPos(glm::vec3 pos);
        void addYaw(float yaw);
        void addPitch(float pitch);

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

void ObjectManager::renderAll() {
    for(Object* object: listOfObjects) {
        
        glUseProgram(object->shaderProgram);

        int textureAlphaLoc = glGetUniformLocation(object->shaderProgram, "colorMix");
        glUniform1f(textureAlphaLoc, object->textureAlpha);

        int projectionLoc = glGetUniformLocation(object->shaderProgram, "projection");
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(this->camera->projection));

        int viewLoc = glGetUniformLocation(object->shaderProgram, "view");
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(this->camera->getView()));

        int modelLoc = glGetUniformLocation(object->shaderProgram, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(object->getModel()));

        glBindVertexArray(object->VAO);
        glBindTexture(GL_TEXTURE_2D, object->TPO);
        glDrawElements(GL_TRIANGLES, object->indices.size(), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}

void ObjectManager::addObject(Object* object) {
    this->listOfObjects.push_back(object);
}

void ObjectManager::setCamera(Camera* camera) {
    this->camera = camera;
}


Object::Object(std::vector<float>& vertices, std::vector<unsigned int>& indices, glm::vec3 rotate, glm::vec3 pos) : rotateVec(rotate), pos(pos) {
    this->vertices = std::vector<float>(vertices);
    this->indices = std::vector<unsigned int>(indices);
    this->textureAlpha = 0;
}

void Object::vertexShader(std::string filePath) {
    this->vertexShaderPath = filePath;
}

void Object::fragmentShader(std::string filePath) {
    this->fragmentShaderPath = filePath;
}

void Object::init() {
    
    int success;
    char infoLog[512];

    std::string vertexShaderSourceStr = readFileContents(this->vertexShaderPath);
    const char *vertexShaderSource = vertexShaderSourceStr.c_str();
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
        assert(success == true);
    }
    
    std::string fragmentShaderSourceStr = readFileContents(this->fragmentShaderPath);
    const char* fragmentShaderSource = fragmentShaderSourceStr.c_str();
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT:COMPILATION_FAILED\n" << infoLog << std::endl;
        assert(success == true);
    }

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        assert(success == true);
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);


    glGenBuffers(1, &(this->VBO));
    glGenBuffers(1, &(this->EBO));
    glGenVertexArrays(1, &VAO);

    glBindVertexArray(VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);
    
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6* sizeof(float)));
    glEnableVertexAttribArray(2);

    glUseProgram(shaderProgram);
    glBindVertexArray(0);
}

void Object::addTextures(const char* texturePath, int height, int width, int nrChannels) {
    glGenTextures(1, &(this->TPO));
    glBindTexture(GL_TEXTURE_2D, this->TPO);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    unsigned char *data = stbi_load(texturePath, &width, &height, &nrChannels, 0);
    if(data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        this->textureAlpha = 1.0f;
    } else {
        std::cout << "Failed to load texture" << std::endl;
    }

    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);
    
}

void Object::setPos(glm::vec3 pos) {
    this->pos = pos;
}

void Object::setRotate(glm::vec3 rotate) {
    this->rotateVec = rotate;
}

glm::mat4 Object::getModel() {
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 rotateX = glm::rotate(glm::mat4(1.0f), glm::radians(this->rotateVec.x), glm::vec3(1.0f, 0.0f, 0.0f));
    glm::mat4 rotateY = glm::rotate(glm::mat4(1.0f), glm::radians(this->rotateVec.y), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 rotateZ = glm::rotate(glm::mat4(1.0f), glm::radians(this->rotateVec.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::translate(glm::mat4(1.0f), this->pos) * rotateZ * rotateY * rotateX;

    return model;
}

Camera::Camera(float fov, float aspectRatio, float nearPlane, float farPlane, glm::vec3 pos, float maxYaw, float maxPitch) : pos(pos), maxYaw(maxYaw), maxPitch(maxPitch), yaw(0), pitch(0) {
    this->projection = glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
}

void Camera::setPos(glm::vec3 pos) {
    this->pos = pos;
}

void Camera::setPitch(float pitch) {
    if(this->maxPitch == -1)
        this->pitch = pitch;
    else
        this->pitch = std::max(std::min(pitch, this->maxPitch), -this->maxPitch);
}

void Camera::setYaw(float yaw) {
    if(this->maxYaw == -1)
        this->yaw = yaw;
    else
        this->yaw = std::max(std::min(yaw, this->maxYaw), -this->maxYaw);
}

void Camera::addPitch(float pitch) {
    this->setPitch(this->pitch + pitch);
}

void Camera::addYaw(float yaw) {
    this->setYaw(this->yaw + yaw);
}

void Camera::addPos(glm::vec3 pos) {
    this->pos += pos;
}

glm::mat4 Camera::getView() {
    glm::vec3 front;
    front.x = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = -cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(front);
 
    return glm::lookAt(this->pos, this->pos + front, glm::vec3(0, 1.0f, 0));
}

#endif