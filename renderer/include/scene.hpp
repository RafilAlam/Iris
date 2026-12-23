#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <glad.h>
#include <glfw/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <stb_image.h>

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

struct Mesh {
    Mesh(const std::vector<Vertex>, const std::vector<GLuint> indices);
    std::vector<glm::vec3> vertexpositions;
    unsigned int numIndices;
    GLuint VAO;
    GLuint VBO;
    GLuint EBO;
};

struct Texture {
    Texture(std::string filepath);
    GLuint handle;
};

struct ShaderProgram {
    ShaderProgram(std::string vsourcepath, std::string fsourcepath);
    GLuint handle;
};

struct Transform {
    glm::vec3 position{0, 0, 1};
    glm::quat rotation{1, 0, 0, 0};
    glm::vec3 scale{1};
};

struct Camera {
    glm::vec3 position;
    glm::quat rotation{1, 0, 0, 0};
    glm::vec3 lookat{0, 0, 1};
    float zoom{1};
};

struct Scene {
    size_t activecamera{0};
    std::vector<Camera> cameras;
    std::vector<Transform> transforms;
    std::vector<Mesh> meshes;
    std::vector<Texture> textures;
    std::vector<ShaderProgram> programs;
    Camera& load_camera(Camera cameradata);
    Transform& load_transform(Transform transformdata);
    void load_model(std::string objpath);
    void load_texture(std::string texturepath);
    void load_program(std::string vsourcepath, std::string fsourcepath);
private:
    void process_node(aiNode* node, const aiScene* scene);
    Mesh process_mesh(aiMesh* mesh, const aiScene* scene);
};

std::string load_file(std::string filename);