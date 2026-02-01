#ifndef IMGUI_CONTEXT_HPP
#define IMGUI_CONTEXT_HPP

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

class ImguiContext {
public:
	ImguiContext(GLFWwindow* window);
	~ImguiContext();
};

#endif // IMGUI_CONTEXT_HPP
