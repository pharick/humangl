#ifndef GLFW_CONTEXT_HPP
#define GLFW_CONTEXT_HPP

#include <GLFW/glfw3.h>

class GlfwContext {
public:
	GlfwContext();
	~GlfwContext();

	GlfwContext(const GlfwContext&) = delete;
	GlfwContext& operator=(const GlfwContext&) = delete;
	GlfwContext(GlfwContext&&) = delete;
	GlfwContext& operator=(GlfwContext&&) = delete;
};

#endif // GLFW_CONTEXT_HPP
