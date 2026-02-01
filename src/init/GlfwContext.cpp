#include "GlfwContext.hpp"

#include <GLFW/glfw3.h>

#include <stdexcept>

GlfwContext::GlfwContext() {
	if (!glfwInit()) {
		throw std::runtime_error("Failed to initialize GLFW");
	}
}

GlfwContext::~GlfwContext() {
	glfwTerminate();
}
