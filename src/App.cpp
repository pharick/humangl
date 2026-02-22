#include "App.hpp"

#include "init/ImguiContext.hpp"
#include "math/Mat4.hpp"

constexpr std::array<std::pair<int, int>, 4> window_hints = {
	{{GLFW_CONTEXT_VERSION_MAJOR, 4},
	 {GLFW_CONTEXT_VERSION_MINOR, 0},
	 {GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE},
	 {GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE}}};

static constexpr const char* kVertexShaderPath = "shaders/shader.vert";
static constexpr const char* kFragmentShaderPath = "shaders/shader.frag";

static constexpr const char* kModelMatrixUniform = "modelMatrix";
static constexpr const char* kViewMatrixUniform = "viewMatrix";
static constexpr const char* kProjectionMatrixUniform = "projectionMatrix";
static constexpr const char* kColorUniform = "color";

constexpr float fov = 45.0F;
constexpr float near = 0.1F;
constexpr float far = 100.0F;

App::App(int window_width, int window_height, const std::string& window_title)
	: window_{window_width, window_height, window_title, window_hints}, imgui_context_{window_} {
	initShader_();

	glfwSetWindowUserPointer(window_, this);
	glfwSetFramebufferSizeCallback(window_, resizeWindow_);

	int fb_width = 0;
	int fb_height = 0;
	glfwGetFramebufferSize(window_, &fb_width, &fb_height);
	resizeWindow_(window_, fb_width, fb_height);

	animation_player_.loadAnimation("animations/walk.anim");
	animation_player_.loadAnimation("animations/idle.anim");
	last_frame_time_ = static_cast<float>(glfwGetTime());
}

void App::initShader_() {
	shader_program_.loadFromFiles(kVertexShaderPath, kFragmentShaderPath);
	model_matrix_uniform_location_ =
		shader_program_.getRequiredUniformLocation(kModelMatrixUniform);
	view_matrix_uniform_location_ = shader_program_.getRequiredUniformLocation(kViewMatrixUniform);
	projection_matrix_uniform_location_ =
		shader_program_.getRequiredUniformLocation(kProjectionMatrixUniform);
	color_uniform_location_ = shader_program_.getRequiredUniformLocation(kColorUniform);

	auto view_matrix = Mat4::translate({0.0F, 0.0F, -4.0F});
	shader_program_.use();
	ShaderProgram::setUniform(view_matrix_uniform_location_, view_matrix);
	ShaderProgram::unuse();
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

	app->shader_program_.use();
	ShaderProgram::setUniform(app->projection_matrix_uniform_location_, projection_matrix);
	ShaderProgram::unuse();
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
		float now = static_cast<float>(glfwGetTime());
		float dt = now - last_frame_time_;
		last_frame_time_ = now;

		glfwPollEvents();

		animated_rotations_ = animation_player_.update(dt);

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

	shader_program_.use();
	const RotationMap& rotations = animated_rotations_.has_value() ? *animated_rotations_ : rotations_;
	human_.draw(body_rotation_, rotations, scales_, model_matrix_uniform_location_,
				color_uniform_location_);
	ShaderProgram::unuse();
}

void App::renderGui_() {
	renderGuiAnimation_();

	ImGui::Begin("Rotations");

	ImGui::SliderFloat("Body", &body_rotation_, -180.0F, 180.0F);

	if (animated_rotations_.has_value())
		ImGui::BeginDisabled();

	if (ImGui::TreeNode("Torso")) {
		ImGui::SliderFloat3("Torso", &rotations_[BodyPart::Torso].x, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Head")) {
		ImGui::SliderFloat3("Neck", &rotations_[BodyPart::Head].x, -90.0F, 90.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Left Arm")) {
		ImGui::SliderFloat3("Shoulder", &rotations_[BodyPart::LeftUpperArm].x, -180.0F, 180.0F);
		ImGui::SliderFloat3("Elbow", &rotations_[BodyPart::LeftForearm].x, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Right Arm")) {
		ImGui::SliderFloat3("Shoulder", &rotations_[BodyPart::RightUpperArm].x, -180.0F, 180.0F);
		ImGui::SliderFloat3("Elbow", &rotations_[BodyPart::RightForearm].x, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Left Leg")) {
		ImGui::SliderFloat3("Hip", &rotations_[BodyPart::LeftThigh].x, -180.0F, 180.0F);
		ImGui::SliderFloat3("Knee", &rotations_[BodyPart::LeftLowerLeg].x, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNode("Right Leg")) {
		ImGui::SliderFloat3("Hip", &rotations_[BodyPart::RightThigh].x, -180.0F, 180.0F);
		ImGui::SliderFloat3("Knee", &rotations_[BodyPart::RightLowerLeg].x, -180.0F, 180.0F);
		ImGui::TreePop();
	}

	if (animated_rotations_.has_value())
		ImGui::EndDisabled();

	ImGui::End();

	auto scaleRef = [this](BodyPart part) -> float& {
		return scales_.try_emplace(part, 1.0F).first->second;
	};

	ImGui::Begin("Scales");
	ImGui::SliderFloat("Torso", &scaleRef(BodyPart::Torso), 0.1F, 3.0F);
	ImGui::SliderFloat("Head", &scaleRef(BodyPart::Head), 0.1F, 3.0F);
	ImGui::SliderFloat("Upper Arm L", &scaleRef(BodyPart::LeftUpperArm), 0.1F, 3.0F);
	ImGui::SliderFloat("Upper Arm R", &scaleRef(BodyPart::RightUpperArm), 0.1F, 3.0F);
	ImGui::SliderFloat("Forearm L", &scaleRef(BodyPart::LeftForearm), 0.1F, 3.0F);
	ImGui::SliderFloat("Forearm R", &scaleRef(BodyPart::RightForearm), 0.1F, 3.0F);
	ImGui::SliderFloat("Thigh L", &scaleRef(BodyPart::LeftThigh), 0.1F, 3.0F);
	ImGui::SliderFloat("Thigh R", &scaleRef(BodyPart::RightThigh), 0.1F, 3.0F);
	ImGui::SliderFloat("Lower Leg L", &scaleRef(BodyPart::LeftLowerLeg), 0.1F, 3.0F);
	ImGui::SliderFloat("Lower Leg R", &scaleRef(BodyPart::RightLowerLeg), 0.1F, 3.0F);
	ImGui::End();
}

void App::renderGuiAnimation_() {
	ImGui::Begin("Animation");

	const auto names = animation_player_.animationNames();
	if (!names.empty()) {
		std::vector<const char*> items;
		items.reserve(names.size());
		for (const auto& n : names)
			items.push_back(n.c_str());
		ImGui::Combo("Clip", &selected_animation_,
					 items.data(), static_cast<int>(items.size()));
	}

	bool playing = animation_player_.isPlaying();
	bool paused = animation_player_.isPaused();

	if (ImGui::Checkbox("Loop", &loop_animation_))
		animation_player_.setLoop(loop_animation_);

	if (!playing || paused) {
		if (ImGui::Button("Play")) {
			if (!names.empty())
				animation_player_.play(names[static_cast<std::size_t>(selected_animation_)],
									   loop_animation_);
		}
	}
	if (playing && !paused) {
		if (ImGui::Button("Pause"))
			animation_player_.pause();
		ImGui::SameLine();
		if (ImGui::Button("Stop"))
			animation_player_.stop();
	}
	if (paused) {
		if (ImGui::Button("Resume"))
			animation_player_.resume();
		ImGui::SameLine();
		if (ImGui::Button("Stop"))
			animation_player_.stop();
	}

	if (playing)
		ImGui::Text("Playing: %s (%s)", animation_player_.currentName().c_str(),
					paused ? "paused" : "running");
	else
		ImGui::Text("Stopped");

	ImGui::End();
}
