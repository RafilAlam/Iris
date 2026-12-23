#include <scene.hpp>

Mesh::Mesh(const std::vector<Vertex> vertices, const std::vector<GLuint> indices) {
    for (auto& vertex : vertices)
        vertexpositions.push_back(vertex.Position);
    numIndices = indices.size();

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)offsetof(Vertex, Position));
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)offsetof(Vertex, Normal));
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)offsetof(Vertex, TexCoords));
    
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

Texture::Texture(std::string filepath) {
    glGenTextures(1, &handle);
    glBindTexture(GL_TEXTURE_2D, handle);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    unsigned char* data = stbi_load(filepath.data(), &width, &height, &nrChannels, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Failed to load texture\n";
    }
    stbi_image_free(data);
}

ShaderProgram::ShaderProgram(std::string vsourcepath, std::string fsourcepath) {
    GLuint vertexshader;
    std::string vsource = load_file(vsourcepath);
    const char* vsource_char = vsource.c_str();
    vertexshader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexshader, 1, &vsource_char, NULL);
    glCompileShader(vertexshader);

    int  success;
    char infoLog[512];
    glGetShaderiv(vertexshader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexshader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    GLuint fragmentshader;
    std::string fsource = load_file(fsourcepath);
    const char* fsource_char = fsource.c_str();
    fragmentshader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentshader, 1, &fsource_char, NULL);
    glCompileShader(fragmentshader);

    handle = glCreateProgram();
    glAttachShader(handle, vertexshader);
    glAttachShader(handle, fragmentshader);
    glLinkProgram(handle);
    
    glGetProgramiv(handle, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(handle, 512, NULL, infoLog);
        std::cout << "ERROR::SHADERPROGRAM::COMPILATION_FAILED\n" << infoLog << "\n";
    }
    glUseProgram(handle);
    glDeleteShader(vertexshader);
    glDeleteShader(fragmentshader);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

std::string load_file(std::string filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "ERROR::SHADER::FILE_NOT_FOUND: " << filename << "\n";
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    
    return buffer.str();
}

void Scene::process_node(aiNode* node, const aiScene* scene) {
    for (size_t i=0; i<node->mNumMeshes; ++i) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        meshes.push_back(process_mesh(mesh, scene));
    }
    for (size_t i=0; i<node->mNumChildren; ++i) {
        process_node(node->mChildren[i], scene);
    }
}

Mesh Scene::process_mesh(aiMesh* mesh, const aiScene* scene) {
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

    return Mesh(vertices, indices);
}

void Scene::load_model(std::string objpath) {
    Assimp::Importer import;
    const aiScene *scene = import.ReadFile(objpath, aiProcess_Triangulate | aiProcess_FlipUVs);	
	
    if(!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) 
    {
        std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << '\n';
        return;
    }

    process_node(scene->mRootNode, scene);
}

void Scene::load_texture(std::string texturepath) {
    textures.emplace_back(texturepath);
}

void Scene::load_program(std::string vsourcepath, std::string fsourcepath) {
    programs.emplace_back(vsourcepath, fsourcepath);
}

Camera& Scene::load_camera(Camera cameradata) {
    return cameras.emplace_back(std::move(cameradata));
}

Transform& Scene::load_transform(Transform transformdata) {
    return transforms.emplace_back(std::move(transformdata));
}