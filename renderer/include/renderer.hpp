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

void processInput(GLFWwindow* window);

void render(Transform& transform, glm::mat4 cameramat, Mesh& mesh, Texture& texture, ShaderProgram& program);
void render(GLFWwindow* window, Scene& scene);