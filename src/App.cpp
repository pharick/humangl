#include "App.hpp"

#include "init/ImguiContext.hpp"
#include "math/Mat4.hpp"

constexpr std::array<std::pair<int, int>, 4> window_hints = {
	{{GLFW_CONTEXT_VERSION_MAJOR, 4},
	 {GLFW_CONTEXT_VERSION_MINOR, 0},
	 {GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE},
	 {GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE}}};

constexpr float fov = 45.0F;
constexpr float near = 0.1F;
constexpr float far = 100.0F;

App::App(int window_width, int window_height, const std::string& window_title)
	: window_{window_width, window_height, window_title, window_hints}, imgui_context_{window_} {
	glfwSetWindowUserPointer(window_, this);
	glfwSetFramebufferSizeCallback(window_, resizeWindow_);

	int fb_width = 0;
	int fb_height = 0;
	glfwGetFramebufferSize(window_, &fb_width, &fb_height);
	resizeWindow_(window_, fb_width, fb_height);
}

void App::resizeWindow_(GLFWwindow* window, int width, int height) {
	App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
	if (app == nullptr) {
		return;
	}

	glViewport(0, 0, width, height);
	if (width == 0 || height == 0) {
		return;
	}
	auto aspect = static_cast<float>(width) / static_cast<float>(height);
	auto projection_matrix = Mat4::perspective(Mat4::radians(fov), aspect, near, far);

	app->human_.setProjectionMatrix(projection_matrix);
}

void App::mainLoop() {
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CCW);

	glEnable(GL_DEPTH_TEST);
	glDepthMask(GL_TRUE);
	glDepthFunc(GL_LEQUAL);
	glDepthRange(0.0F, 1.0F);

	while (glfwWindowShouldClose(window_) == GLFW_FALSE) {
		glfwPollEvents();

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		renderGui_();
		renderFrame_();

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window_);
	}
}

void App::renderFrame_() {
	glClearColor(0.1F, 0.1F, 0.1F, 1.0F);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	human_.draw(body_rotation_, rotations_, scales_);
}

void App::renderGui_() {
	ImGui::Begin("Rotations");

	ImGui::SliderFloat("Body", &body_rotation_, -180.0F, 180.0F);

	if (ImGui::TreeNode("Torso")) {
		ImGui::SliderFloat3("Torso", &rotations_["torso"].x, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Head")) {
		ImGui::SliderFloat3("Neck", &rotations_["head"].x, -90.0F, 90.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Left Arm")) {
		ImGui::SliderFloat3("Shoulder", &rotations_["leftUpperArm"].x, -180.0F, 180.0F);
		ImGui::SliderFloat3("Elbow", &rotations_["leftForearm"].x, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Right Arm")) {
		ImGui::SliderFloat3("Shoulder", &rotations_["rightUpperArm"].x, -180.0F, 180.0F);
		ImGui::SliderFloat3("Elbow", &rotations_["rightForearm"].x, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Left Leg")) {
		ImGui::SliderFloat3("Hip", &rotations_["leftThigh"].x, -180.0F, 180.0F);
		ImGui::SliderFloat3("Knee", &rotations_["leftLowerLeg"].x, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Right Leg")) {
		ImGui::SliderFloat3("Hip", &rotations_["rightThigh"].x, -180.0F, 180.0F);
		ImGui::SliderFloat3("Knee", &rotations_["rightLowerLeg"].x, -180.0F, 180.0F);
		ImGui::TreePop();
	}

	ImGui::End();

	auto scaleRef = [this](const std::string& name) -> float& {
		return scales_.try_emplace(name, 1.0F).first->second;
	};

	ImGui::Begin("Scales");
	ImGui::SliderFloat("Torso", &scaleRef("torso"), 0.1F, 3.0F);
	ImGui::SliderFloat("Head", &scaleRef("head"), 0.1F, 3.0F);
	ImGui::SliderFloat("Upper Arm L", &scaleRef("leftUpperArm"), 0.1F, 3.0F);
	ImGui::SliderFloat("Upper Arm R", &scaleRef("rightUpperArm"), 0.1F, 3.0F);
	ImGui::SliderFloat("Forearm L", &scaleRef("leftForearm"), 0.1F, 3.0F);
	ImGui::SliderFloat("Forearm R", &scaleRef("rightForearm"), 0.1F, 3.0F);
	ImGui::SliderFloat("Thigh L", &scaleRef("leftThigh"), 0.1F, 3.0F);
	ImGui::SliderFloat("Thigh R", &scaleRef("rightThigh"), 0.1F, 3.0F);
	ImGui::SliderFloat("Lower Leg L", &scaleRef("leftLowerLeg"), 0.1F, 3.0F);
	ImGui::SliderFloat("Lower Leg R", &scaleRef("rightLowerLeg"), 0.1F, 3.0F);
	ImGui::End();
}
