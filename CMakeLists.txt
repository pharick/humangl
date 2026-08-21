cmake_minimum_required(VERSION 3.16)
project(humangl LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)
find_package(GLEW REQUIRED)

# Vendored ImGui as its own target so project warning flags don't apply to it
set(IMGUI_DIR ${PROJECT_SOURCE_DIR}/libs/imgui)
if(NOT EXISTS ${IMGUI_DIR}/imgui.cpp)
    message(FATAL_ERROR
        "ImGui sources not found in libs/imgui; run: git submodule update --init --recursive")
endif()

add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui SYSTEM PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw)

add_executable(humangl
    src/App.cpp
    src/Cube.cpp
    src/Human.cpp
    src/data_structures/MatrixStack.cpp
    src/init/GlewContext.cpp
    src/init/GlfwContext.cpp
    src/init/GlfwWindow.cpp
    src/init/ImguiContext.cpp
    src/main.cpp
    src/math/Mat4.cpp
    src/math/Quaternion.cpp
    src/math/Vec3.cpp
    src/shaders/ShaderProgram.cpp
    src/animation/AnimationLoader.cpp
    src/animation/AnimationPlayer.cpp
)

target_include_directories(humangl PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_compile_options(humangl PRIVATE -Wall -Wextra -Werror)
target_link_libraries(humangl PRIVATE imgui glfw GLEW::GLEW OpenGL::GL)
