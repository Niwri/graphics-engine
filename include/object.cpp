#include "object.h"
#include "util.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <cmath>
#include <iostream>
#include <glm/gtc/matrix_access.hpp>


ObjectManager object_manager;

void ObjectManager::renderAll() {
    if(this->camera == NULL)
        return;

    for(Object* object: objects) {
        
        glUseProgram(object->shaderProgram);

        
        int colorLoc = glGetUniformLocation(object->shaderProgram, "color");
        glUniform3fv(colorLoc, 1, glm::value_ptr(object->color));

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
    this->objects.push_back(object);
}

void ObjectManager::addPointLight(PointLight* light) {
    this->point_lights.push_back(light);
}

void ObjectManager::addDirectionalLight(DirectionalLight* light) {
    this->dir_lights.push_back(light);
}

void ObjectManager::setCamera(Camera* camera) {
    this->camera = camera;
}


Object::Object(glm::vec3 rotate, glm::vec3 pos, glm::vec3 color, const std::vector<float> vertices, const std::vector<unsigned int> indices) : rotateVec(rotate), pos(pos), color(color) {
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
        assert(success == 1);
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
        assert(success == 1);
    }

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        assert(success == 1);
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);


    glGenBuffers(1, &(this->VBO));
    glGenBuffers(1, &(this->EBO));
    glGenVertexArrays(1, &VAO);

    glBindVertexArray(VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, this->vertices.size() * sizeof(float), this->vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, this->indices.size() * sizeof(unsigned int), this->indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);
    
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6* sizeof(float)));
    glEnableVertexAttribArray(2);

    glUseProgram(shaderProgram);
    glBindVertexArray(0);
}

void Object::addTextures(const char* texturePath) {
    glGenTextures(1, &(this->TPO));
    glBindTexture(GL_TEXTURE_2D, this->TPO);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int height, width, nrChannels;

    unsigned char *data = stbi_load(texturePath, &width, &height, &nrChannels, 0);

    GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
    if(data) {
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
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

Camera::Camera(float fov, float aspectRatio, float nearPlane, float farPlane, glm::vec3 pos, float maxYaw, float maxPitch, float yaw, float pitch) : pos(pos), maxYaw(maxYaw), maxPitch(maxPitch), yaw(yaw), pitch(pitch) {
    this->projection = glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
    this->pos = glm::vec3(0, 0, 0);
    this->up = glm::vec3(0, 1.0f, 0);

    
    this->front.x = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    this->front.y = sin(glm::radians(pitch));
    this->front.z = -cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    this->front = glm::normalize(front);

    this->right = glm::normalize(glm::cross(-this->front, this->up));
}

void Camera::setPos(glm::vec3 pos) {
    this->pos = pos;
}

void Camera::setPitch(float pitch) {
    if(this->maxPitch == -1)
        this->pitch = pitch;
    else
        this->pitch = std::max(std::min(pitch, this->maxPitch), -this->maxPitch);

    this->front.x = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    this->front.y = sin(glm::radians(pitch));
    this->front.z = -cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    this->front = glm::normalize(front);
    this->right = glm::normalize(glm::cross(this->front, up));
}

void Camera::setYaw(float yaw) {
    if(this->maxYaw == -1)
        this->yaw = yaw;
    else
        this->yaw = std::max(std::min(yaw, this->maxYaw), -this->maxYaw);
        
    this->front.x = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    this->front.y = sin(glm::radians(pitch));
    this->front.z = -cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    this->front = glm::normalize(front);
    this->right = glm::normalize(glm::cross(this->front, up));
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

glm::mat4 Camera::lookAt(glm::vec3 pos, glm::vec3 target, glm::vec3 up) {
    glm::mat4 mat(1.0f);
    glm::vec3 directionVec = glm::normalize(pos - target); 
    glm::vec3 rightVec = glm::normalize(glm::cross(directionVec, up));
    glm::vec3 upVec = glm::normalize(glm::cross(rightVec, directionVec));
    
    glm::vec4 rightRow(rightVec, 0.0f);
    glm::vec4 upRow(upVec, 0.0f);
    glm::vec4 dirRow(directionVec, 0.0f);

    mat = glm::row(mat, 0, rightRow);
    mat = glm::row(mat, 1, upRow);
    mat = glm::row(mat, 2, dirRow);

    glm::mat4 posMat(1.0f);
    posMat[3] = glm::vec4(-pos, 1.0f);

    return mat * posMat;
}

glm::mat4 Camera::getView() {
 
    return glm::lookAt(this->pos, this->pos + this->front, this->up);;
}
