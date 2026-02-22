#ifndef APP_HPP
#define APP_HPP

#include <optional>
#include <string>

#include "Human.hpp"
#include "animation/AnimationPlayer.hpp"
#include "shaders/ShaderProgram.hpp"

#include "init/GlewContext.hpp"
#include "init/GlfwContext.hpp"
#include "init/GlfwWindow.hpp"
#include "init/ImguiContext.hpp"

class App {
public:
	App(int window_width, int window_height, const std::string& window_title);

	~App() = default;
	App(const App&) = delete;
	App& operator=(const App&) = delete;
	App(App&&) = delete;
	App& operator=(App&&) = delete;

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
	GLint color_uniform_location_ = -1;

	Human human_;
	float body_rotation_ = 0.0F;
	RotationMap rotations_;
	ScaleMap scales_;

	AnimationPlayer animation_player_;
	std::optional<RotationMap> animated_rotations_;
	float last_frame_time_ = 0.0F;
	bool loop_animation_ = true;
	int selected_animation_ = 0;

	void initShader_();
	void renderFrame_();
	void renderGui_();
	void renderGuiAnimation_();

	static void resizeWindow_(GLFWwindow* window, int width, int height);
};

#endif // APP_HPP
