#pragma once

#include <iostream>
#include <vector>
#include <glad.h>
#include <glfw/glfw3.h>
#include <glm/glm.hpp>
#include <scene.hpp>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
GLFWwindow* create_window(int width, int height, std::string_view title);

void processInput(GLFWwindow* window);

void render(GLFWwindow* window, Mesh& mesh, Texture& texture, ShaderProgram& program);
void render(GLFWwindow* window, Scene& scene);