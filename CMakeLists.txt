cmake_minimum_required(VERSION 3.16)
project(humangl LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)
find_package(GLEW REQUIRED)

# ImGui sources
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/libs/imgui)
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

set(PROJECT_SOURCES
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

add_executable(humangl
    ${IMGUI_SOURCES}
    ${PROJECT_SOURCES}
)

target_include_directories(humangl PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_include_directories(humangl PRIVATE ${IMGUI_DIR} ${IMGUI_DIR}/backends)
set_source_files_properties(${PROJECT_SOURCES} PROPERTIES COMPILE_OPTIONS "-Wall;-Wextra;-Werror")
target_link_libraries(humangl PRIVATE glfw GLEW::GLEW OpenGL::GL)
