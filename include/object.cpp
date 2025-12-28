#include "object.h"
#include "util.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "glad.h"
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>
#include <fstream>
#include <glm/gtc/matrix_access.hpp>

/***
 * 
 * OBJECT MANAGER CLASS
 * 
 */


ObjectManager object_manager;

void ObjectManager::renderAll() {
    if(this->camera == NULL)
        return;

    // TODO: Check if the for-loop is getting optimized for multi-processing. Otherwise, multi-process it
    for(Object* object: objects) {
        
        glUseProgram(object->shader_program);
        
        int color_loc = glGetUniformLocation(object->shader_program, "Ka");
        glUniform3fv(color_loc, 1, glm::value_ptr(object->mat.Ka));
        
        int spec_loc = glGetUniformLocation(object->shader_program, "Ks");
        glUniform3fv(spec_loc, 1, glm::value_ptr(object->mat.Ks));
        
        int diff_loc = glGetUniformLocation(object->shader_program, "Kd");
        glUniform3fv(diff_loc, 1, glm::value_ptr(object->mat.Kd));

        int phong_exp_loc = glGetUniformLocation(object->shader_program, "p");
        glUniform1f(phong_exp_loc, object->mat.p);

        int texture_alphaLoc = glGetUniformLocation(object->shader_program, "colorMix");
        glUniform1f(texture_alphaLoc, object->texture_alpha);

        int projection_loc = glGetUniformLocation(object->shader_program, "projection");
        glUniformMatrix4fv(projection_loc, 1, GL_FALSE, glm::value_ptr(this->camera->projection));

        int view_loc = glGetUniformLocation(object->shader_program, "view");
        glUniformMatrix4fv(view_loc, 1, GL_FALSE, glm::value_ptr(this->camera->getView()));

        int model_loc = glGetUniformLocation(object->shader_program, "model");
        glUniformMatrix4fv(model_loc, 1, GL_FALSE, glm::value_ptr(object->getModel()));

        int num_point_lights_loc = glGetUniformLocation(object->shader_program, "numPointLights");
        glUniform1i(num_point_lights_loc, this->point_lights.size()); 

        for(int i = 0; i < this->point_lights.size(); i++) {
            char var_name[64];
            sprintf(var_name, "pointLights[%d].color", i);
            int point_light_color_loc = glGetUniformLocation(object->shader_program, var_name);
            glUniform3fv(point_light_color_loc, 1, glm::value_ptr(this->point_lights[i]->color));
        
            sprintf(var_name, "pointLights[%d].intensity", i);
            int point_light_intensity_loc = glGetUniformLocation(object->shader_program, var_name);
            glUniform1f(point_light_intensity_loc, this->point_lights[i]->intensity);
        
            sprintf(var_name, "pointLights[%d].position", i);
            int point_light_pos_loc = glGetUniformLocation(object->shader_program, var_name);
            glUniform3fv(point_light_pos_loc, 1, glm::value_ptr(this->point_lights[i]->pos));
        }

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

void ObjectManager::free() {
    for(int i = 0; i < objects.size(); i++)
        delete objects[i];
    
    for(int i = 0; i < point_lights.size(); i++)
        delete point_lights[i];

    for(int i = 0; i < dir_lights.size(); i++)
        delete dir_lights[i];
}

/***
 * 
 * OBJECT CLASS
 * 
 */


Object::Object(glm::vec3 rotate, glm::vec3 pos, const std::vector<float> vertices, const std::vector<unsigned int> indices) : rotate_vec(rotate), pos(pos) {
    this->vertices = std::vector<float>(vertices);
    this->indices = std::vector<unsigned int>(indices);
    this->texture_alpha = 0;
    this->mat = {
        glm::vec3(0.1f, 0.1f, 0.1f),
        glm::vec3(0.1f, 0.1f, 0.1f),
        glm::vec3(0.1f, 0.1f, 0.1f),
        1,
    };
}

void Object::vertexShader(std::string filePath) {
    this->vertex_shader_path = filePath;
}

void Object::fragmentShader(std::string filePath) {
    this->fragment_shader_path = filePath;
}

void Object::init() {
    
    int success;
    char infoLog[512];

    std::string vertexShaderSourceStr = readFileContents(this->vertex_shader_path);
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
    
    std::string fragmentShaderSourceStr = readFileContents(this->fragment_shader_path);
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

    shader_program = glCreateProgram();
    glAttachShader(shader_program, vertexShader);
    glAttachShader(shader_program, fragmentShader);
    glLinkProgram(shader_program);

    glGetProgramiv(shader_program, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(shader_program, 512, NULL, infoLog);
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

    glUseProgram(shader_program);
    glBindVertexArray(0);
}

void Object::addTexture(const char* texture_path) {
    glGenTextures(1, &(this->TPO));
    glBindTexture(GL_TEXTURE_2D, this->TPO);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int height, width, nr_channels;

    unsigned char *data = stbi_load(texture_path, &width, &height, &nr_channels, 0);

    GLenum format = (nr_channels == 4) ? GL_RGBA : GL_RGB;
    if(data) {
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        this->texture_alpha = 1.0f;
    } else {
        std::cout << "Failed to load texture" << std::endl;
    }

    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);
    
}

void Object::addMaterial(const char* material_path) {
    std::ifstream material_file(material_path);
    if(!material_file) {
        std::cerr << "Unable to open file " << material_path << std::endl;
        return;
    }

    std::string line;
    while(std::getline(material_file, line)) {
        std::vector<std::string> words = split(line, ' ');
        if(words[0] == "Kd")
            this->mat.Kd = glm::vec3(
                std::stof(words[1]),
                std::stof(words[2]),
                std::stof(words[3])
            );
        else if(words[0] == "Ka")
            this->mat.Ka = glm::vec3(
                std::stof(words[1]),
                std::stof(words[2]),
                std::stof(words[3])
            );
        else if(words[0] == "Ks")
            this->mat.Ks = glm::vec3(
                std::stof(words[1]),
                std::stof(words[2]),
                std::stof(words[3])
            );
        else if(words[0] == "Ns")
            this->mat.p = std::stof(words[1]);

    }
}

void Object::setPos(glm::vec3 pos) {
    this->pos = pos;
}

void Object::setRotate(glm::vec3 rotate) {
    this->rotate_vec = rotate;
}

glm::mat4 Object::getModel() {
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 rotate_x = glm::rotate(glm::mat4(1.0f), glm::radians(this->rotate_vec.x), glm::vec3(1.0f, 0.0f, 0.0f));
    glm::mat4 rotate_y = glm::rotate(glm::mat4(1.0f), glm::radians(this->rotate_vec.y), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 rotate_z = glm::rotate(glm::mat4(1.0f), glm::radians(this->rotate_vec.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::translate(glm::mat4(1.0f), this->pos) * rotate_z * rotate_y * rotate_x;

    return model;
}

void Object::setMaterial(struct Material mat) {
    this->mat = mat;
}

/***
 * 
 * CAMERA CLASS
 * 
 */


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
