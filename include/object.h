#ifndef OBJECT_H
#define OBJECT_H

#include <vector>
#include <string>
#include "light.h"
#include "texture.h"

class Object {
    public:
        unsigned int VBO, VAO, EBO, TPO;
        std::vector<float> vertices;
        std::vector<unsigned int> indices;
        unsigned int shader_program;
        float texture_alpha;

        glm::vec3 color;
        glm::vec3 rotate_vec;
        glm::vec3 pos;

        struct Texture tex;

        std::string vertex_shader_path;
        std::string fragment_shader_path;

        Object(glm::vec3 rotateVec = glm::vec3(0, 0, 0), glm::vec3 pos = glm::vec3(0, 0, 0), glm::vec3 color = glm::vec3(0.5f, 0.5f, 0.5f), const std::vector<float> vertices = std::vector<float>(), const std::vector<unsigned int> indices = std::vector<unsigned int>());
        void init(); // Creates the buffers, arrays, and shaders. Needs to have the vertices and indices pre-defined
        void vertexShader(std::string filePath); // Creates a vertex shader with the given shader file
        void fragmentShader(std::string filePath); // Creates a fragment shader with the given shader file
        void addTexture(const char* texturePath); // Specifies a UV texture file
        void addMaterial(const char* materialPath); // Speecifies the .mtl file path
        glm::mat4 getModel(); // Gets the model matrix for view projection using the rotation and position values
        void setRotate(glm::vec3 rotateVec); // Sets the object local rotation 
        void setPos(glm::vec3 pos); // Sets the object global position
        void render(); // Renders the object 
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
        std::vector<Object*> objects;
        std::vector<PointLight*> point_lights;
        std::vector<DirectionalLight*> dir_lights;
        Camera* camera;
    public: 
        void renderAll();
        void addObject(Object* obj);
        void addPointLight(PointLight* light);
        void addDirectionalLight(DirectionalLight* light);
        void setCamera(Camera* camera);
        void free();

};

extern ObjectManager object_manager;

#endif