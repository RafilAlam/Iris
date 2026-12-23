add_library(Renderer STATIC src/renderer.cpp src/scene.cpp)
target_include_directories(Renderer PUBLIC include)
target_link_libraries(Renderer PUBLIC OpenGL::GL stb_image glfw glad glm::glm assimp imgui)