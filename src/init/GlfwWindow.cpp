#include "GlfwWindow.hpp"

GlfwWindow::GlfwWindow(int width, int height, const std::string& title,
					   std::span<const std::pair<int, int>> window_hints) {
	for (const auto& [key, value] : window_hints) {
		glfwWindowHint(key, value);
	}
	window_ = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
	if (!window_) {
		throw std::runtime_error("Failed to create GLFW window");
	}
	glfwMakeContextCurrent(window_);
	glfwSwapInterval(1);
}

GlfwWindow::~GlfwWindow() {
	if (window_) {
		glfwDestroyWindow(window_);
	}
}

GlfwWindow::GlfwWindow(GlfwWindow&& other) noexcept : window_(other.window_) {
	other.window_ = nullptr;
}

GlfwWindow& GlfwWindow::operator=(GlfwWindow&& other) noexcept {
	if (this != &other) {
		if (window_) {
			glfwDestroyWindow(window_);
		}
		window_ = other.window_;
		other.window_ = nullptr;
	}
	return *this;
}

GLFWwindow* GlfwWindow::get() const {
	return window_;
}

GlfwWindow::operator GLFWwindow*() const {
	return window_;
}
