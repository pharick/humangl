#ifndef APP_HPP
#define APP_HPP

#include <string>

#include "Human.hpp"

#include "init/GlewContext.hpp"
#include "init/GlfwContext.hpp"
#include "init/GlfwWindow.hpp"
#include "init/ImguiContext.hpp"

#include "shaders/ShaderProgram.hpp"

class App {
public:
	App(int window_width, int window_height, const std::string& window_title);

	App(const App&) = delete;
	App& operator=(const App&) = delete;

	void mainLoop();

private:
	GlfwContext glfw_context_;
	GlfwWindow window_;
	GlewContext glew_context_;
	ImguiContext imgui_context_;

	ShaderProgram shader_program_;

	GLint model_matrix_uniform_location_ = -1;
	GLint view_matrix_uniform_location_ = -1;
	GLint projection_matrix_uniform_location_ = -1;

	Rotations rotations_;
	Human human_;

	void prepareShaders_();
	void renderFrame_();
	void renderGui_();

	static void resizeWindow_(GLFWwindow* window, int width, int height);
};

#endif // APP_HPP
