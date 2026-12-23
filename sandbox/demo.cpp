#include <renderer.hpp>

#define SHADER_DIR "C:/dev/Iris/shaders/"
#define TEXTURE_DIR "C:/dev/Iris/textures/"
#define MESH_DIR "C:/dev/Iris/meshes/"

GLFWwindow* window = create_window(800, 800, "Demo");
Scene scene;

struct Box {
    Box(const Transform& transform): transform(scene.load_transform(transform)) {
        scene.load_model(MESH_DIR "rectangle.obj");
        scene.load_texture(TEXTURE_DIR "container.jpg");
        scene.load_program(SHADER_DIR "vertex.shader", SHADER_DIR "fragment.shader");
    }
    Transform& transform;
};

int main() {
    scene.load_camera({});
    Box box1{{.position={2, 0, 1}}};
    Box box2{{.position={-2, 0, 1}}};

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    while (!glfwWindowShouldClose(window)) {
        render(window, scene);
    }
}