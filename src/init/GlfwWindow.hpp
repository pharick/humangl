#ifndef GLFW_WINDOW_HPP
#define GLFW_WINDOW_HPP

#include <span>
#include <string>
#include <utility>

#include <GLFW/glfw3.h>

class GlfwWindow {
public:
	GlfwWindow(int width, int height, const std::string& title,
			   std::span<const std::pair<int, int>> window_hints = {});
	~GlfwWindow();

	GlfwWindow(const GlfwWindow&) = delete;
	GlfwWindow& operator=(const GlfwWindow&) = delete;

	GlfwWindow(GlfwWindow&& other) noexcept;
	GlfwWindow& operator=(GlfwWindow&& other) noexcept;

	[[nodiscard]] GLFWwindow* get() const;
	operator GLFWwindow*() const;

private:
	static GLFWwindow* createWindow_(int width, int height, const std::string& title,
									 std::span<const std::pair<int, int>> window_hints);

	GLFWwindow* window_ = nullptr;
};

#endif // GLFW_WINDOW_HPP
