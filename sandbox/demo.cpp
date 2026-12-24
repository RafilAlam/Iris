#include <renderer.hpp>
#include <objects.hpp>

GLFWwindow* window = create_window(800, 800, "Demo");
ShaderProgram shaderprogram(ASSET_DIR "shaders/base.vertex", ASSET_DIR "shaders/base.fragment");
Renderer renderer(shaderprogram);
Scene scene;

struct Box {
    Box(Scene& scene) {
        std::vector<RenderableObject*> box = scene.load_obj(ASSET_DIR "meshes/rectangle.obj");
        box[0]->texture = scene.assetmanager.load_texture(ASSET_DIR "textures/container.jpg");
    }
};

int main() {
    scene.add_camera({});
    Box box(scene);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    while (!glfwWindowShouldClose(window)) {
        renderer.render(window, scene);
    }
}