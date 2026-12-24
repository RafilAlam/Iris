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

Renderer::Renderer(const ShaderProgram& shaderprogram): shaderprogram(shaderprogram) {}

void Renderer::processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void Renderer::render(glm::mat4 cameramat, RenderableObject& object) {
    glUseProgram(shaderprogram.handle);
    
    glm::mat4 modelmat = glm::mat4(1.0f);
    modelmat = glm::translate(modelmat, object.transform.position);
    modelmat *= glm::mat4_cast(object.transform.rotation);
    modelmat = glm::scale(modelmat, object.transform.scale);

    GLuint transformLoc = glGetUniformLocation(shaderprogram.handle, "transform");
    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(cameramat * modelmat));

    for (auto& mesh : object.meshes) {
        glBindTexture(GL_TEXTURE_2D, object.texture.handle);
        glBindVertexArray(mesh.VAO);
        glDrawElements(GL_TRIANGLES, mesh.numIndices, GL_UNSIGNED_INT, 0);
    }
}

void Renderer::render(GLFWwindow* window, Scene& scene) {
    glClear(GL_COLOR_BUFFER_BIT);

    Camera& camera = scene.cameras[scene.activecamera];
    glm::vec3 up = camera.rotation * glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 viewmat = glm::lookAtLH(camera.position, camera.lookat, up);
    float viewboundary = 5.0 * camera.zoom;
    glm::mat4 projectionmat = glm::orthoLH(-viewboundary, viewboundary, -viewboundary, viewboundary, 0.1f, 100.0f);
    glm::mat4 cameramat = projectionmat * viewmat;

    for (auto& object : scene.renderableobjects) {
        render(cameramat, object);
        //std::cout << "Rendered Object!\n";
    }

    glfwPollEvents();
    glfwSwapBuffers(window);
}