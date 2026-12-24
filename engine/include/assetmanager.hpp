#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <filesystem>
#include <glad.h>
#include <glfw/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <stb_image.h>

// TODO: use filesystem to load all assets then let user initialise entities with asset names
namespace fs = std::filesystem;

std::string load_file(std::string filename);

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
    Texture() = default;
    Texture(std::string filepath);
    GLuint handle{0};
};

struct ShaderProgram {
    ShaderProgram(std::string vsourcepath, std::string fsourcepath);
    GLuint handle;
};

struct AssetManager {
    std::vector<Mesh> meshes;
    std::vector<Texture> textures;
    std::vector<ShaderProgram> programs;
    std::unordered_map<std::string, Mesh&> meshindex;
    std::unordered_map<std::string, Texture&> textureindex;
public:
    Texture& load_texture(std::string texturepath);
    void load_program(std::string vsourcepath, std::string fsourcepath);
};