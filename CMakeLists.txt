cmake_minimum_required(VERSION 3.20)
project(humangl)

set(CMAKE_CXX_STANDARD 23)

find_package(glfw3 3.4 REQUIRED)
find_package(GLEW REQUIRED)

add_executable(humangl
    src/Cube.cpp
    src/HumanGL.cpp
    src/data_structures/MatrixStack.cpp
    src/init/GlewContext.cpp
    src/init/GlfwContext.cpp
    src/init/GlfwWindow.cpp
    src/main.cpp
    src/math/Mat4.cpp
    src/math/Quaternion.cpp
    src/math/Vec3.cpp
    src/shaders/ShaderProgram.cpp
)

target_include_directories(humangl PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_compile_options(humangl PRIVATE -Wall -Wextra -Werror)
target_link_libraries(humangl glfw GLEW::GLEW)
