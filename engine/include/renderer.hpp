#pragma once

#include <iostream>
#include <vector>
#include <glad.h>
#include <glfw/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <scene.hpp>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
GLFWwindow* create_window(int width, int height, std::string_view title);

struct Renderer {
    Renderer(const ShaderProgram& shaderprogram);
    void processInput(GLFWwindow* window);
    void render(glm::mat4 cameramat, RenderableObject& object);
    void render(GLFWwindow* window, Scene& scene);
    ShaderProgram shaderprogram;
};