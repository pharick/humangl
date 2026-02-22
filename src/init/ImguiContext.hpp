#ifndef IMGUI_CONTEXT_HPP
#define IMGUI_CONTEXT_HPP

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

class ImguiContext {
public:
	explicit ImguiContext(GLFWwindow* window);
	~ImguiContext();

	ImguiContext(const ImguiContext&) = delete;
	ImguiContext& operator=(const ImguiContext&) = delete;
	ImguiContext(ImguiContext&&) = delete;
	ImguiContext& operator=(ImguiContext&&) = delete;
};

#endif // IMGUI_CONTEXT_HPP
