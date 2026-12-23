#include <renderer.hpp>

GLFWwindow* create_window(int width, int height, std::string_view title) {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window = glfwCreateWindow(width, height, title.data(), NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window\n";
        glfwTerminate();
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialise GLAD\n";
        glfwTerminate();
    }

    glViewport(0, 0, width, height);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    return window;
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void render(GLFWwindow* window, Mesh& mesh, Texture& texture, ShaderProgram& program) {
    glUseProgram(program.handle);
    glBindTexture(GL_TEXTURE_2D, texture.handle);
    glBindVertexArray(mesh.VAO);
    glDrawElements(GL_TRIANGLES, mesh.numIndices, GL_UNSIGNED_INT, 0);
}

void render(GLFWwindow* window, Scene& scene) {
    glClear(GL_COLOR_BUFFER_BIT);

    for (size_t i=0; i<scene.meshes.size(); ++i) {
        render(window, scene.meshes[i], scene.textures[i], scene.programs[i]);
    }

    glfwPollEvents();
    glfwSwapBuffers(window);
}