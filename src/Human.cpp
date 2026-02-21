#include "Human.hpp"

#include "data_structures/MatrixStack.hpp"

static constexpr float BASE_HEAD_SIZE = 0.4f;
static constexpr float BASE_TORSO_WIDTH = 0.6f;
static constexpr float BASE_TORSO_HEIGHT = 0.8f;
static constexpr float BASE_TORSO_DEPTH = 0.3f;
static constexpr float BASE_UPPER_ARM_WIDTH = 0.15f;
static constexpr float BASE_UPPER_ARM_LENGTH = 0.4f;
static constexpr float BASE_FOREARM_WIDTH = 0.13f;
static constexpr float BASE_FOREARM_LENGTH = 0.5f;
static constexpr float BASE_THIGH_WIDTH = 0.2f;
static constexpr float BASE_THIGH_LENGTH = 0.5f;
static constexpr float BASE_LOWER_LEG_WIDTH = 0.18f;
static constexpr float BASE_LOWER_LEG_LENGTH = 0.55f;

static const Vec3 COLOR_TORSO{0.0f, 0.5f, 0.5f};
static const Vec3 COLOR_HEAD{0.8f, 0.6f, 0.5f};
static const Vec3 COLOR_UPPER_ARM{0.2f, 0.6f, 0.3f};
static const Vec3 COLOR_FOREARM{0.8f, 0.6f, 0.5f};
static const Vec3 COLOR_THIGH{0.2f, 0.3f, 0.6f};
static const Vec3 COLOR_LOWER_LEG{0.8f, 0.6f, 0.5f};

static constexpr const char* vertex_shader_path = "shaders/shader.vert";
static constexpr const char* fragment_shader_path = "shaders/shader.frag";

static constexpr GLuint vertex_shader_position_location = 0;

static constexpr const char* model_matrix_uniform = "modelMatrix";
static constexpr const char* view_matrix_uniform = "viewMatrix";
static constexpr const char* projection_matrix_uniform = "projectionMatrix";
static constexpr const char* color_uniform = "color";

Human::Human() : shader_program_{}, cube_{vertex_shader_position_location} {
	shader_program_.loadFromFiles(vertex_shader_path, fragment_shader_path);

	model_matrix_uniform_location_ = shader_program_.getUniformLocation(model_matrix_uniform);
	view_matrix_uniform_location_ = shader_program_.getUniformLocation(view_matrix_uniform);
	projection_matrix_uniform_location_ =
		shader_program_.getUniformLocation(projection_matrix_uniform);
	color_uniform_location_ = shader_program_.getUniformLocation(color_uniform);

	auto view_matrix = Mat4::translate({0.0f, 0.0f, -4.0f});
	shader_program_.use();
	shader_program_.setUniform(view_matrix_uniform_location_, view_matrix);
	shader_program_.unuse();
}

void Human::setProjectionMatrix(const Mat4& projection_matrix) {
	shader_program_.use();
	shader_program_.setUniform(projection_matrix_uniform_location_, projection_matrix);
	shader_program_.unuse();
}

void Human::draw(const Rotations& rotations) {
	MatrixStack stack;

	shader_program_.use();

	{
		auto body_frame = stack.push();
		body_frame *=
			Quaternion::fromAxisAngle({0.0f, 1.0f, 0.0f}, Mat4::radians(rotations.body)).toMatrix();

		drawTorso_(stack, rotations);
		drawLeftThigh_(stack, rotations);
		drawRightThigh_(stack, rotations);
	}

	shader_program_.unuse();
}

void Human::drawTorso_(MatrixStack& stack, const Rotations& r) {
	auto frame = stack.push();
	frame *= Quaternion::fromEuler(
		Mat4::radians(r.torso.x), Mat4::radians(r.torso.y), Mat4::radians(r.torso.z)).toMatrix();
	{
		auto scaled = stack.push();
		scaled *= Mat4::scale({BASE_TORSO_WIDTH, BASE_TORSO_HEIGHT, BASE_TORSO_DEPTH});
		shader_program_.setUniform(model_matrix_uniform_location_, scaled.top());
		shader_program_.setUniform(color_uniform_location_, COLOR_TORSO);
		cube_.draw();
	}
	drawHead_(stack, r);
	drawLeftUpperArm_(stack, r);
	drawRightUpperArm_(stack, r);
}

void Human::drawHead_(MatrixStack& stack, const Rotations& r) {
	auto frame = stack.push();
	frame *= Mat4::translate({0.0f, BASE_TORSO_HEIGHT / 2.0f, 0.0f});
	frame *= Quaternion::fromEuler(
		Mat4::radians(r.head.x), Mat4::radians(r.head.y), Mat4::radians(r.head.z)).toMatrix();
	{
		auto scaled = stack.push();
		scaled *= Mat4::translate({0.0f, BASE_HEAD_SIZE / 2.0f, 0.0f});
		scaled *= Mat4::scale({BASE_HEAD_SIZE, BASE_HEAD_SIZE, BASE_HEAD_SIZE});
		shader_program_.setUniform(model_matrix_uniform_location_, scaled.top());
		shader_program_.setUniform(color_uniform_location_, COLOR_HEAD);
		cube_.draw();
	}
}

void Human::drawLeftUpperArm_(MatrixStack& stack, const Rotations& r) {
	auto frame = stack.push();
	frame *= Mat4::translate({-(BASE_TORSO_WIDTH / 2.0f + BASE_UPPER_ARM_WIDTH / 2.0f), BASE_TORSO_HEIGHT / 2.0f, 0.0f});
	frame *= Quaternion::fromEuler(
		Mat4::radians(r.leftUpperArm.x), Mat4::radians(r.leftUpperArm.y), Mat4::radians(r.leftUpperArm.z)).toMatrix();
	{
		auto scaled = stack.push();
		scaled *= Mat4::translate({0.0f, -BASE_UPPER_ARM_LENGTH / 2.0f, 0.0f});
		scaled *= Mat4::scale({BASE_UPPER_ARM_WIDTH, BASE_UPPER_ARM_LENGTH, BASE_UPPER_ARM_WIDTH});
		shader_program_.setUniform(model_matrix_uniform_location_, scaled.top());
		shader_program_.setUniform(color_uniform_location_, COLOR_UPPER_ARM);
		cube_.draw();
	}
	frame *= Mat4::translate({0.0f, -BASE_UPPER_ARM_LENGTH, 0.0f});
	drawLeftForearm_(stack, r);
}

void Human::drawLeftForearm_(MatrixStack& stack, const Rotations& r) {
	auto frame = stack.push();
	frame *= Quaternion::fromEuler(
		Mat4::radians(r.leftForearm.x), Mat4::radians(r.leftForearm.y), Mat4::radians(r.leftForearm.z)).toMatrix();
	{
		auto scaled = stack.push();
		scaled *= Mat4::translate({0.0f, -BASE_FOREARM_LENGTH / 2.0f, 0.0f});
		scaled *= Mat4::scale({BASE_FOREARM_WIDTH, BASE_FOREARM_LENGTH, BASE_FOREARM_WIDTH});
		shader_program_.setUniform(model_matrix_uniform_location_, scaled.top());
		shader_program_.setUniform(color_uniform_location_, COLOR_FOREARM);
		cube_.draw();
	}
}

void Human::drawRightUpperArm_(MatrixStack& stack, const Rotations& r) {
	auto frame = stack.push();
	frame *= Mat4::translate({BASE_TORSO_WIDTH / 2.0f + BASE_UPPER_ARM_WIDTH / 2.0f, BASE_TORSO_HEIGHT / 2.0f, 0.0f});
	frame *= Quaternion::fromEuler(
		Mat4::radians(r.rightUpperArm.x), Mat4::radians(r.rightUpperArm.y), Mat4::radians(r.rightUpperArm.z)).toMatrix();
	{
		auto scaled = stack.push();
		scaled *= Mat4::translate({0.0f, -BASE_UPPER_ARM_LENGTH / 2.0f, 0.0f});
		scaled *= Mat4::scale({BASE_UPPER_ARM_WIDTH, BASE_UPPER_ARM_LENGTH, BASE_UPPER_ARM_WIDTH});
		shader_program_.setUniform(model_matrix_uniform_location_, scaled.top());
		shader_program_.setUniform(color_uniform_location_, COLOR_UPPER_ARM);
		cube_.draw();
	}
	frame *= Mat4::translate({0.0f, -BASE_UPPER_ARM_LENGTH, 0.0f});
	drawRightForearm_(stack, r);
}

void Human::drawRightForearm_(MatrixStack& stack, const Rotations& r) {
	auto frame = stack.push();
	frame *= Quaternion::fromEuler(
		Mat4::radians(r.rightForearm.x), Mat4::radians(r.rightForearm.y), Mat4::radians(r.rightForearm.z)).toMatrix();
	{
		auto scaled = stack.push();
		scaled *= Mat4::translate({0.0f, -BASE_FOREARM_LENGTH / 2.0f, 0.0f});
		scaled *= Mat4::scale({BASE_FOREARM_WIDTH, BASE_FOREARM_LENGTH, BASE_FOREARM_WIDTH});
		shader_program_.setUniform(model_matrix_uniform_location_, scaled.top());
		shader_program_.setUniform(color_uniform_location_, COLOR_FOREARM);
		cube_.draw();
	}
}

void Human::drawLeftThigh_(MatrixStack& stack, const Rotations& r) {
	auto frame = stack.push();
	frame *= Mat4::translate({-(BASE_TORSO_WIDTH / 2.0f - BASE_THIGH_WIDTH / 2.0f), -BASE_TORSO_HEIGHT / 2.0f, 0.0f});
	frame *= Quaternion::fromEuler(
		Mat4::radians(r.leftThigh.x), Mat4::radians(r.leftThigh.y), Mat4::radians(r.leftThigh.z)).toMatrix();
	{
		auto scaled = stack.push();
		scaled *= Mat4::translate({0.0f, -BASE_THIGH_LENGTH / 2.0f, 0.0f});
		scaled *= Mat4::scale({BASE_THIGH_WIDTH, BASE_THIGH_LENGTH, BASE_THIGH_WIDTH});
		shader_program_.setUniform(model_matrix_uniform_location_, scaled.top());
		shader_program_.setUniform(color_uniform_location_, COLOR_THIGH);
		cube_.draw();
	}
	frame *= Mat4::translate({0.0f, -BASE_THIGH_LENGTH, 0.0f});
	drawLeftLowerLeg_(stack, r);
}

void Human::drawLeftLowerLeg_(MatrixStack& stack, const Rotations& r) {
	auto frame = stack.push();
	frame *= Quaternion::fromEuler(
		Mat4::radians(r.leftLowerLeg.x), Mat4::radians(r.leftLowerLeg.y), Mat4::radians(r.leftLowerLeg.z)).toMatrix();
	{
		auto scaled = stack.push();
		scaled *= Mat4::translate({0.0f, -BASE_LOWER_LEG_LENGTH / 2.0f, 0.0f});
		scaled *= Mat4::scale({BASE_LOWER_LEG_WIDTH, BASE_LOWER_LEG_LENGTH, BASE_LOWER_LEG_WIDTH});
		shader_program_.setUniform(model_matrix_uniform_location_, scaled.top());
		shader_program_.setUniform(color_uniform_location_, COLOR_LOWER_LEG);
		cube_.draw();
	}
}

void Human::drawRightThigh_(MatrixStack& stack, const Rotations& r) {
	auto frame = stack.push();
	frame *= Mat4::translate({BASE_TORSO_WIDTH / 2.0f - BASE_THIGH_WIDTH / 2.0f, -BASE_TORSO_HEIGHT / 2.0f, 0.0f});
	frame *= Quaternion::fromEuler(
		Mat4::radians(r.rightThigh.x), Mat4::radians(r.rightThigh.y), Mat4::radians(r.rightThigh.z)).toMatrix();
	{
		auto scaled = stack.push();
		scaled *= Mat4::translate({0.0f, -BASE_THIGH_LENGTH / 2.0f, 0.0f});
		scaled *= Mat4::scale({BASE_THIGH_WIDTH, BASE_THIGH_LENGTH, BASE_THIGH_WIDTH});
		shader_program_.setUniform(model_matrix_uniform_location_, scaled.top());
		shader_program_.setUniform(color_uniform_location_, COLOR_THIGH);
		cube_.draw();
	}
	frame *= Mat4::translate({0.0f, -BASE_THIGH_LENGTH, 0.0f});
	drawRightLowerLeg_(stack, r);
}

void Human::drawRightLowerLeg_(MatrixStack& stack, const Rotations& r) {
	auto frame = stack.push();
	frame *= Quaternion::fromEuler(
		Mat4::radians(r.rightLowerLeg.x), Mat4::radians(r.rightLowerLeg.y), Mat4::radians(r.rightLowerLeg.z)).toMatrix();
	{
		auto scaled = stack.push();
		scaled *= Mat4::translate({0.0f, -BASE_LOWER_LEG_LENGTH / 2.0f, 0.0f});
		scaled *= Mat4::scale({BASE_LOWER_LEG_WIDTH, BASE_LOWER_LEG_LENGTH, BASE_LOWER_LEG_WIDTH});
		shader_program_.setUniform(model_matrix_uniform_location_, scaled.top());
		shader_program_.setUniform(color_uniform_location_, COLOR_LOWER_LEG);
		cube_.draw();
	}
}
