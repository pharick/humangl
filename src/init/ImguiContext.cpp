#include "ImguiContext.hpp"

#include <stdexcept>

ImguiContext::ImguiContext(GLFWwindow* window) {
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	if (!ImGui_ImplGlfw_InitForOpenGL(window, true)) {
		ImGui::DestroyContext();
		throw std::runtime_error("Failed to initialize ImGui GLFW backend");
	}
	// Explicit GLSL version: the backend's per-platform default is invalid in a
	// 4.0 core forward-compatible context on non-Apple platforms
	if (!ImGui_ImplOpenGL3_Init("#version 400")) {
		ImGui_ImplGlfw_Shutdown();
		ImGui::DestroyContext();
		throw std::runtime_error("Failed to initialize ImGui OpenGL3 backend");
	}
}

ImguiContext::~ImguiContext() {
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}
