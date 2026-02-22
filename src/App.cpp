#include "App.hpp"

#include "init/ImguiContext.hpp"
#include "math/Mat4.hpp"

constexpr std::pair<int, int> window_hints[] = {{GLFW_CONTEXT_VERSION_MAJOR, 4},
												{GLFW_CONTEXT_VERSION_MINOR, 0},
												{GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE},
												{GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE}};

constexpr float fov = 45.0f;
constexpr float near = 0.1f;
constexpr float far = 100.0f;

App::App(int window_width, int window_height, const std::string& window_title)
	: glfw_context_{}, window_{window_width, window_height, window_title, window_hints},
	  glew_context_{}, imgui_context_{window_}, human_{} {
	glfwSetWindowUserPointer(window_, this);
	glfwSetFramebufferSizeCallback(window_, resizeWindow_);

	int fb_width, fb_height;
	glfwGetFramebufferSize(window_, &fb_width, &fb_height);
	resizeWindow_(window_, fb_width, fb_height);
}

void App::resizeWindow_(GLFWwindow* window, int width, int height) {
	App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
	if (!app) {
		return;
	}

	glViewport(0, 0, width, height);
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
	glDepthRange(0.0f, 1.0f);

	while (!glfwWindowShouldClose(window_)) {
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
	glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	human_.draw(bodyRotation_, rotations_, scales_);
}

void App::renderGui_() {
	ImGui::Begin("Rotations");

	ImGui::SliderFloat("Body", &bodyRotation_, -180.0f, 180.0f);

	if (ImGui::TreeNode("Torso")) {
		ImGui::SliderFloat3("Torso", &rotations_["torso"].x, -180.0f, 180.0f);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Head")) {
		ImGui::SliderFloat3("Neck", &rotations_["head"].x, -90.0f, 90.0f);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Left Arm")) {
		ImGui::SliderFloat3("Shoulder", &rotations_["leftUpperArm"].x, -180.0f, 180.0f);
		ImGui::SliderFloat3("Elbow", &rotations_["leftForearm"].x, -180.0f, 180.0f);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Right Arm")) {
		ImGui::SliderFloat3("Shoulder", &rotations_["rightUpperArm"].x, -180.0f, 180.0f);
		ImGui::SliderFloat3("Elbow", &rotations_["rightForearm"].x, -180.0f, 180.0f);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Left Leg")) {
		ImGui::SliderFloat3("Hip", &rotations_["leftThigh"].x, -180.0f, 180.0f);
		ImGui::SliderFloat3("Knee", &rotations_["leftLowerLeg"].x, -180.0f, 180.0f);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Right Leg")) {
		ImGui::SliderFloat3("Hip", &rotations_["rightThigh"].x, -180.0f, 180.0f);
		ImGui::SliderFloat3("Knee", &rotations_["rightLowerLeg"].x, -180.0f, 180.0f);
		ImGui::TreePop();
	}

	ImGui::End();

	auto scaleRef = [this](const std::string& name) -> float& {
		return scales_.try_emplace(name, 1.0f).first->second;
	};

	ImGui::Begin("Scales");
	ImGui::SliderFloat("Torso", &scaleRef("torso"), 0.1f, 3.0f);
	ImGui::SliderFloat("Head", &scaleRef("head"), 0.1f, 3.0f);
	ImGui::SliderFloat("Upper Arm L", &scaleRef("leftUpperArm"), 0.1f, 3.0f);
	ImGui::SliderFloat("Upper Arm R", &scaleRef("rightUpperArm"), 0.1f, 3.0f);
	ImGui::SliderFloat("Forearm L", &scaleRef("leftForearm"), 0.1f, 3.0f);
	ImGui::SliderFloat("Forearm R", &scaleRef("rightForearm"), 0.1f, 3.0f);
	ImGui::SliderFloat("Thigh L", &scaleRef("leftThigh"), 0.1f, 3.0f);
	ImGui::SliderFloat("Thigh R", &scaleRef("rightThigh"), 0.1f, 3.0f);
	ImGui::SliderFloat("Lower Leg L", &scaleRef("leftLowerLeg"), 0.1f, 3.0f);
	ImGui::SliderFloat("Lower Leg R", &scaleRef("rightLowerLeg"), 0.1f, 3.0f);
	ImGui::End();
}
