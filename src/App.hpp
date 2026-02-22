#ifndef APP_HPP
#define APP_HPP

#include <string>

#include "Human.hpp"

#include "init/GlewContext.hpp"
#include "init/GlfwContext.hpp"
#include "init/GlfwWindow.hpp"
#include "init/ImguiContext.hpp"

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

	Human human_;
	float bodyRotation_ = 0.0f;
	RotationMap rotations_;
	ScaleMap scales_;

	void renderFrame_();
	void renderGui_();

	static void resizeWindow_(GLFWwindow* window, int width, int height);
};

#endif // APP_HPP
