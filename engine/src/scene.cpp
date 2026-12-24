#include <scene.hpp>

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

Scene::Scene() {
    cameras.reserve(10);
    renderableobjects.reserve(100);
}

Camera& Scene::add_camera(Camera cameradata) {
    return cameras.emplace_back(std::move(cameradata));
}

RenderableObject& Scene::create_object(const RenderableObject& object) {
    return renderableobjects.emplace_back(object);
}

Mesh Scene::process_mesh(std::string objpath, aiMesh* mesh, const aiScene* scene) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    for (size_t i=0; i<mesh->mNumVertices; ++i) {
        Vertex vertex{
            {
                mesh->mVertices[i].x,
                mesh->mVertices[i].y,
                mesh->mVertices[i].z
            },
            {
                mesh->mNormals[i].x,
                mesh->mNormals[i].y,
                mesh->mNormals[i].z
            }
        };
        if (mesh->mTextureCoords[0]) {
            vertex.TexCoords = {
                mesh->mTextureCoords[0][i].x,
                mesh->mTextureCoords[0][i].y
            };
        } else {
            vertex.TexCoords = glm::vec2(0.0f, 0.0f);
        }
        vertices.push_back(vertex);
    }

    for (size_t i=0; i<mesh->mNumFaces; ++i) {
        aiFace face = mesh->mFaces[i];
        for (size_t j=0; j<face.mNumIndices; ++j)
            indices.push_back(face.mIndices[j]);
    }

    if (mesh->mMaterialIndex >= 0) {
        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
        aiString str;

        if (material->GetTexture(aiTextureType_DIFFUSE, 0, &str) == AI_SUCCESS) {
            Texture diffuse_texture(objpath + "/" + str.C_Str());
        }
    }

    return Mesh(vertices, indices);
}

RenderableObject Scene::process_node(std::string objpath, aiNode* node, const aiScene* scene) {
    RenderableObject object;
    for (size_t i=0; i<node->mNumMeshes; ++i) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        object.meshes.emplace_back(process_mesh(objpath, mesh, scene));
    }
    for (size_t i=0; i<node->mNumChildren; ++i) {
        object.children.emplace_back(process_node(objpath, node->mChildren[i], scene));
    }
    return object;
}

std::vector<RenderableObject*> Scene::load_obj(std::string path) {
    Assimp::Importer import;
    const aiScene *scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);	
	
    if(!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) 
    {
        std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << '\n';
        std::exit(EXIT_FAILURE);
    }

    std::vector<RenderableObject*> objects;
    for (auto object : process_node(path, scene->mRootNode, scene).children) {
        objects.push_back(&renderableobjects.emplace_back(object));
    }
    return objects;
}