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
#include <assetmanager.hpp>

struct Transform {
    glm::vec3 position{0, 0, 1};
    glm::quat rotation{1, 0, 0, 0};
    glm::vec3 scale{1};
};

struct RenderableObject {
    Transform transform{};
    std::vector<Mesh> meshes;
    Texture texture;
    std::vector<RenderableObject> children;
};

struct Camera {
    glm::vec3 position;
    glm::quat rotation{1, 0, 0, 0};
    glm::vec3 lookat{0, 0, 1};
    float zoom{1};
};

struct EntityHandle {
    unsigned int id{0};
};

struct Scene {
    Scene();
    AssetManager assetmanager;
    size_t activecamera{0};
    std::vector<Camera> cameras;
    std::vector<RenderableObject> renderableobjects;
    Camera& add_camera(Camera cameradata);
    RenderableObject& create_object(const RenderableObject& renderabledata);
    std::vector<RenderableObject*> load_obj(std::string path);
private:
    RenderableObject process_node(std::string objpath, aiNode* node, const aiScene* scene);
    Mesh process_mesh(std::string objpath, aiMesh* mesh, const aiScene* scene);
};