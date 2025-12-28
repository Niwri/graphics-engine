#include "cube.h"
#include <iostream> 

Cube::Cube(
    double width, 
    double height, 
    glm::vec3 pos, 
    glm::vec3 rotate, 
    std::string texturePath,
    std::string materialPath
) : Object(rotate, pos) {

    this->vertices = {
        // Above bottom-left corner 
        -0.5f, .5f, 0.5f,      0, 1.0f, 0,        0.5f, 0.75f, // Top Face  0
        -0.5f, .5f, 0.5f,      -1.0f, 0, 0,        0.5f, 0.75f, // Left Face 1
        -0.5f, .5f, 0.5f,      0, 0, 1.0f,        0.5f, 0.75f, // Near Face 2

        // Above bottom-right corner
        .5f, .5f, .5f,      0, 1.0f, 0,        0.75f, 0.75f, // Top Face 3
        .5f, .5f, .5f,      1.0f, 0, 0,        0.75f, 0.75f, // Right Face 4
        .5f, .5f, .5f,      0, 0, 1.0f,        0.75f, 0.75f, // Near Face 5

        // Above top-right corner
        .5f, .5f, -0.5f,      0, 1.0f, 0,        0.75f, 0.5f, // Top Face 6
        .5f, .5f, -0.5f,      1.0f, 0, 0,        0.75f, 0.5f, // Right Face 7
        .5f, .5f, -0.5f,      0, 0, -1.0f,        0.75f, 0.5f, // Far Face 8

        // Above top-left corner
        -0.5f, .5f, -0.5f,      0, 1.0f, 0,        0.5f, 0.5f, // Top Face 9
        -0.5f, .5f, -0.5f,      -1.0f, 0, 0,        0.5f, 0.5f, // Left Face 10
        -0.5f, .5f, -0.5f,      0, 0, -1.0f,        0.5f, 0.5f, // Far Face 11
        
        // Lower bottom-left corner 
        -0.5f, -0.5f, 0.5f,      0, -1.0f, 0,        0.25f, 0.75f, // Bottom Face 12
        -0.5f, -0.5f, 0.5f,      -1.0f, 0, 0,        0.25f, 0.75f, // Left Face 13
        -0.5f, -0.5f, 0.5f,      0, 0, 1.0f,        0.5f, 1.0f, // Near Face 14

        // Lower bottom-right corner
        .5f, -0.5f, .5f,      0, -1.0f, 0,        0.0f, 0.75f, // Bottom Face 15
        .5f, -0.5f, .5f,      1.0f, 0, 0,        1.0f, 0.75f, // Right Face 16
        .5f, -0.5f, .5f,      0, 0, 1.0f,        0.75f, 1.0f, // Near Face 17

        // Lower top-right corner
        .5f, -0.5f, -0.5f,      0, -1.0f, 0,        0.0f, 0.5f, // Bottom Face 18
        .5f, -0.5f, -0.5f,      1.0f, 0, 0,        1.0f, 0.5f, // Right Face 19
        .5f, -0.5f, -0.5f,      0, 0, -1.0f,        0.75f, 0.25f, // Far Face 20

        // Lower top-left corner 
        -0.5f, -0.5f, -0.5f,      0, -1.0f, 0,        0.25f, 0.5f, // Bottom Face 21
        -0.5f, -0.5f, -0.5f,      -1.0f, 0, 0,        0.25f, 0.5f, // Left Face 22
        -0.5f, -0.5f, -0.5f,      0, 0, -1.0f,        0.5f, 0.25f, // Far Face 23
    };

    this->indices = {

        // Top Face
        0, 3, 6,
        0, 6, 9,

        // Left Face 
        22, 13, 1,
        22, 1, 10,

        // Near Face
        14, 17, 5,
        14, 5, 2,

        // Right Face
        16, 19, 7,
        16, 7, 4,

        // Far Face
        20, 23, 11,
        20, 11, 8,

        // Bottom Face
        15, 12, 21,
        15, 21, 18,
    };

    this->texture_alpha = 0;

    
    this->vertexShader("shaders/vertex.glsl");
    this->fragmentShader("shaders/frag.glsl");
    this->init();

    if(texturePath.length() > 0)
        addTexture(texturePath.c_str());
    
    if(materialPath.length() > 0)
        addMaterial(materialPath.c_str());

    std::cout << this->mat.Ka.x << " " << this->mat.Kd.x << " " << this->mat.p << std::endl;

} 