#ifndef APP_HPP
#define APP_HPP

#include <array>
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
	Vec3 body_position_;
	RotationMap rotations_;
	// Euler slider state backing rotations_: a per-frame quaternion round-trip
	// cannot represent yaw outside ±90° and would snap the sliders back
	std::array<Vec3, kBodyPartCount> rotation_eulers_{};
	std::optional<RotationMap> animated_rotations_;
	bool manual_mode_ = true;
	ScaleMap scales_ = [] {
		ScaleMap s;
		s.fill(1.0F);
		return s;
	}();

	AnimationPlayer animation_player_{"animations"};
	float last_frame_time_ = 0.0F;

	void initShader_();
	float advanceTime_();
	void renderFrame_();
	void renderGui_();
	void renderRotationSliders_(const char* idScope, const RotationMap* display);

	static void resizeWindow_(GLFWwindow* window, int width, int height);
};

#endif // APP_HPP
