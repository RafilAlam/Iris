#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <glad.h>
#include <glfw/glfw3.h>
#include <glm/glm.hpp>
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

struct Scene {
    std::vector<Mesh> meshes;
    void load_model(std::string objpath);
private:
    void process_node(aiNode* node, const aiScene* scene);
    void process_mesh(aiMesh* mesh, const aiScene* scene);
};

std::string load_file(std::string filename);