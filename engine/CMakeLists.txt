add_library(Iris STATIC src/renderer.cpp src/scene.cpp src/assetmanager.cpp)
target_include_directories(Iris PUBLIC include)
target_link_libraries(Iris PUBLIC OpenGL::GL stb_image glfw glad glm::glm assimp imgui)