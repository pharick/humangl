#ifndef HUMANGL_HPP
#define HUMANGL_HPP

#include <string>

#include "Cube.hpp"

#include "init/GlewContext.hpp"
#include "init/GlfwContext.hpp"
#include "init/GlfwWindow.hpp"
#include "init/ImguiContext.hpp"

#include "shaders/ShaderProgram.hpp"

struct Rotations {
    float body = 0.0f;
};

class HumanGL {
public:
	HumanGL(int window_width, int window_height, const std::string& window_title);

	HumanGL(const HumanGL&) = delete;
	HumanGL& operator=(const HumanGL&) = delete;

	void mainLoop();

private:
	GlfwContext glfw_context_;
	GlfwWindow window_;
	GlewContext glew_context_;
	ImguiContext imgui_context_;

	ShaderProgram shader_program_;
	Cube cube_;

	GLint model_matrix_uniform_location_ = -1;
	GLint view_matrix_uniform_location_ = -1;
	GLint projection_matrix_uniform_location_ = -1;

	Rotations rotations_;

	void prepareShaders();
	void renderFrame();
	void renderGui();

	static void resizeWindow(GLFWwindow* window, int width, int height);
};

#endif // HUMANGL_HPP
