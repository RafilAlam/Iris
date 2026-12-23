#include <renderer.hpp>

#define SHADER_DIR "C:/dev/Iris/shaders/"
#define TEXTURE_DIR "C:/dev/Iris/textures/"

int main() {
    GLFWwindow* window = create_window(800, 600, "Demo");

    Mesh triangle({
        Vertex{{0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        Vertex{{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        Vertex{{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        Vertex{{-0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f}}
    },
    {
        0, 1, 3,
        1, 2, 3
    });

    Texture texture(TEXTURE_DIR "container.jpg");
    
    ShaderProgram program(SHADER_DIR "vertex.shader", SHADER_DIR "fragment.shader");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    while (!glfwWindowShouldClose(window)) {
        render(window, triangle, texture, program);
    }
}