#include "App.hpp"

#include "init/ImguiContext.hpp"
#include "math/Mat4.hpp"
#include "math/MathUtils.hpp"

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
	: window_{window_width, window_height, window_title, window_hints}, imgui_context_{window_},
	  last_frame_time_{static_cast<float>(glfwGetTime())} {
	initShader_();

	glfwSetWindowUserPointer(window_, this);
	glfwSetFramebufferSizeCallback(window_, resizeWindow_);

	int fb_width = 0;
	int fb_height = 0;
	glfwGetFramebufferSize(window_, &fb_width, &fb_height);
	resizeWindow_(window_, fb_width, fb_height);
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
	auto projection_matrix = Mat4::perspective(radians(fov), aspect, near, far);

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
		glfwPollEvents();

		animated_rotations_ = animation_player_.update(advanceTime_());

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

float App::advanceTime_() {
	auto now = static_cast<float>(glfwGetTime());
	float dt = now - last_frame_time_;
	last_frame_time_ = now;
	return dt;
}

void App::renderFrame_() {
	glClearColor(0.1F, 0.1F, 0.1F, 1.0F);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	const RotationMap& rotations =
		(!manual_mode_ && animated_rotations_.has_value()) ? *animated_rotations_ : rotations_;

	shader_program_.use();
	human_.draw(body_position_, body_rotation_, rotations, scales_, model_matrix_uniform_location_,
				color_uniform_location_);
	ShaderProgram::unuse();
}

void App::renderGui_() {
	ImGui::Begin("Controls");

	ImGui::SliderFloat3("Position", &body_position_.x, -5.0F, 5.0F);
	ImGui::SliderFloat("Body Rotation", &body_rotation_, -180.0F, 180.0F);
	bool resetToDefault = false;
	if (ImGui::Button("Reset Transform")) {
		body_position_ = Vec3{};
		body_rotation_ = 0.0F;
		rotations_.fill(std::nullopt);
		rotation_eulers_.fill(Vec3{});
		scales_.fill(1.0F);
		animated_rotations_.reset();
		animation_player_.stop();
		manual_mode_ = true;
		resetToDefault = true;
	}
	ImGui::Separator();

	if (ImGui::BeginTabBar("ModeTabs")) {
		const ImGuiTabItemFlags manualTabFlags =
			resetToDefault ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None;
		if (ImGui::BeginTabItem("Manual", nullptr, manualTabFlags)) {
			if (!manual_mode_) {
				// Freeze playback so the playhead survives a round-trip through this tab
				animation_player_.pause();
			}
			manual_mode_ = true;
			renderRotationSliders_("manual", nullptr);
			ImGui::EndTabItem();
		}
		if (ImGui::BeginTabItem("Animation")) {
			manual_mode_ = false;
			animation_player_.renderGui();
			ImGui::Separator();
			ImGui::BeginDisabled();
			renderRotationSliders_("anim", animated_rotations_.has_value() ? &*animated_rotations_
																		  : &rotations_);
			ImGui::EndDisabled();
			ImGui::EndTabItem();
		}
		ImGui::EndTabBar();
	}

	ImGui::End();

	auto scaleRef = [this](BodyPart part) -> float& {
		return scales_.at(bodyPartIndex(part));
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
	ImGui::SliderFloat("Shoe L", &scaleRef(BodyPart::LeftFoot), 0.1F, 3.0F);
	ImGui::SliderFloat("Shoe R", &scaleRef(BodyPart::RightFoot), 0.1F, 3.0F);
	ImGui::SliderFloat("Left Brow", &scaleRef(BodyPart::LeftBrow), 0.1F, 3.0F);
	ImGui::SliderFloat("Right Brow", &scaleRef(BodyPart::RightBrow), 0.1F, 3.0F);
	if (ImGui::Button("Reset Scale")) {
		scales_.fill(1.0F);
	}
	ImGui::End();
}

void App::renderRotationSliders_(const char* idScope, const RotationMap* display) {
	ImGui::PushID(idScope);

	auto rotSlider = [this, display](const char* label, BodyPart part, float minV, float maxV) {
		auto idx = bodyPartIndex(part);
		if (display != nullptr) {
			Vec3 euler = display->at(idx).value_or(Quaternion{}).toEulerDegrees();
			ImGui::SliderFloat3(label, &euler.x, minV, maxV);
			return;
		}
		Vec3& euler = rotation_eulers_.at(idx);
		if (ImGui::SliderFloat3(label, &euler.x, minV, maxV)) {
			rotations_.at(idx) = Quaternion::fromEulerDegrees(euler);
		}
	};

	if (ImGui::TreeNodeEx("Torso", ImGuiTreeNodeFlags_DefaultOpen)) {
		rotSlider("Torso", BodyPart::Torso, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNodeEx("Head", ImGuiTreeNodeFlags_DefaultOpen)) {
		rotSlider("Neck", BodyPart::Head, -90.0F, 90.0F);
		rotSlider("Left Eyebrow", BodyPart::LeftBrow, -45.0F, 45.0F);
		rotSlider("Right Eyebrow", BodyPart::RightBrow, -45.0F, 45.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNodeEx("Left Arm", ImGuiTreeNodeFlags_DefaultOpen)) {
		rotSlider("Shoulder##l", BodyPart::LeftUpperArm, -180.0F, 180.0F);
		rotSlider("Elbow##l", BodyPart::LeftForearm, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNodeEx("Right Arm", ImGuiTreeNodeFlags_DefaultOpen)) {
		rotSlider("Shoulder##r", BodyPart::RightUpperArm, -180.0F, 180.0F);
		rotSlider("Elbow##r", BodyPart::RightForearm, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNodeEx("Left Leg", ImGuiTreeNodeFlags_DefaultOpen)) {
		rotSlider("Hip##l", BodyPart::LeftThigh, -180.0F, 180.0F);
		rotSlider("Knee##l", BodyPart::LeftLowerLeg, -180.0F, 180.0F);
		rotSlider("Shoe / Ankle##l", BodyPart::LeftFoot, -180.0F, 180.0F);
		ImGui::TreePop();
	}
	if (ImGui::TreeNodeEx("Right Leg", ImGuiTreeNodeFlags_DefaultOpen)) {
		rotSlider("Hip##r", BodyPart::RightThigh, -180.0F, 180.0F);
		rotSlider("Knee##r", BodyPart::RightLowerLeg, -180.0F, 180.0F);
		rotSlider("Shoe / Ankle##r", BodyPart::RightFoot, -180.0F, 180.0F);
		ImGui::TreePop();
	}

	ImGui::PopID();
}
