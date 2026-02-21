#include "App.hpp"

#include "init/ImguiContext.hpp"
#include "math/Mat4.hpp"
#include "math/Quaternion.hpp"

constexpr std::pair<int, int> window_hints[] = {{GLFW_CONTEXT_VERSION_MAJOR, 4},
												{GLFW_CONTEXT_VERSION_MINOR, 0},
												{GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE},
												{GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE}};

constexpr const char* vertex_shader_path = "shaders/shader.vert";
constexpr const char* fragment_shader_path = "shaders/shader.frag";

constexpr GLuint vertex_shader_position_location = 0;
constexpr const char* model_matrix_uniform = "modelMatrix";
constexpr const char* view_matrix_uniform = "viewMatrix";
constexpr const char* projection_matrix_uniform = "projectionMatrix";

constexpr float fov = 45.0f;
constexpr float near = 0.1f;
constexpr float far = 100.0f;

App::App(int window_width, int window_height, const std::string& window_title)
	: glfw_context_{}, window_{window_width, window_height, window_title, window_hints},
	  glew_context_{}, imgui_context_{window_}, shader_program_{},
	  human_{shader_program_, vertex_shader_position_location, model_matrix_uniform} {
	prepareShaders_();

	glfwSetWindowUserPointer(window_, this);
	glfwSetFramebufferSizeCallback(window_, resizeWindow_);

	int fb_width, fb_height;
	glfwGetFramebufferSize(window_, &fb_width, &fb_height);
	resizeWindow_(window_, fb_width, fb_height);
}

void App::prepareShaders_() {
	shader_program_.loadFromFiles(vertex_shader_path, fragment_shader_path);

	model_matrix_uniform_location_ = shader_program_.getUniformLocation(model_matrix_uniform);
	view_matrix_uniform_location_ = shader_program_.getUniformLocation(view_matrix_uniform);
	projection_matrix_uniform_location_ =
		shader_program_.getUniformLocation(projection_matrix_uniform);

	auto view_matrix = Mat4::translate({0.0f, 0.0f, -3.0f});
	shader_program_.use();
	shader_program_.setUniform(view_matrix_uniform_location_, view_matrix);
	shader_program_.unuse();
}

void App::resizeWindow_(GLFWwindow* window, int width, int height) {
	App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
	if (!app) {
		return;
	}

	glViewport(0, 0, width, height);
	auto aspect = static_cast<float>(width) / static_cast<float>(height);
	auto projection_matrix = Mat4::perspective(Mat4::radians(fov), aspect, near, far);

	app->shader_program_.use();
	app->shader_program_.setUniform(app->projection_matrix_uniform_location_, projection_matrix);
	app->shader_program_.unuse();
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

	shader_program_.use();
	human_.draw(rotations_);
	shader_program_.unuse();
}

void App::renderGui_() {
	ImGui::Begin("Rotations");

	ImGui::SliderFloat("Body Rotation", &rotations_.body, -180.0f, 180.0f);

	ImGui::End();
}
