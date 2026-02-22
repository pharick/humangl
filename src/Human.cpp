#include "Human.hpp"

#include "math/Quaternion.hpp"

static constexpr const char* vertex_shader_path = "shaders/shader.vert";
static constexpr const char* fragment_shader_path = "shaders/shader.frag";

static constexpr GLuint vertex_shader_position_location = 0;

static constexpr const char* model_matrix_uniform = "modelMatrix";
static constexpr const char* view_matrix_uniform = "viewMatrix";
static constexpr const char* projection_matrix_uniform = "projectionMatrix";
static constexpr const char* color_uniform = "color";

template<typename... Joints>
static std::vector<ChildJoint> vectorOf(Joints&&... joints) {
	std::vector<ChildJoint> vec;
	(vec.push_back(std::forward<Joints>(joints)), ...);
	return vec;
}

static std::unique_ptr<ModelNode> buildHumanModel() {
	auto head = std::make_unique<ModelNode>(ModelNode{
		.name = "head",
		.baseSize = {0.4f, 0.4f, 0.4f},
		.color = {0.8f, 0.6f, 0.5f},
		.renderOffset = {0.0f, 0.5f, 0.0f},
	});
	auto leftForearm = std::make_unique<ModelNode>(ModelNode{
		.name = "leftForearm",
		.baseSize = {0.13f, 0.5f, 0.13f},
		.color = {0.8f, 0.6f, 0.5f},
		.renderOffset = {0.0f, -0.5f, 0.0f},
	});
	auto rightForearm = std::make_unique<ModelNode>(ModelNode{
		.name = "rightForearm",
		.baseSize = {0.13f, 0.5f, 0.13f},
		.color = {0.8f, 0.6f, 0.5f},
		.renderOffset = {0.0f, -0.5f, 0.0f},
	});
	auto leftLowerLeg = std::make_unique<ModelNode>(ModelNode{
		.name = "leftLowerLeg",
		.baseSize = {0.18f, 0.55f, 0.18f},
		.color = {0.8f, 0.6f, 0.5f},
		.renderOffset = {0.0f, -0.5f, 0.0f},
	});
	auto rightLowerLeg = std::make_unique<ModelNode>(ModelNode{
		.name = "rightLowerLeg",
		.baseSize = {0.18f, 0.55f, 0.18f},
		.color = {0.8f, 0.6f, 0.5f},
		.renderOffset = {0.0f, -0.5f, 0.0f},
	});

	auto leftUpperArm = std::make_unique<ModelNode>(ModelNode{
		.name = "leftUpperArm",
		.baseSize = {0.15f, 0.4f, 0.15f},
		.color = {0.2f, 0.6f, 0.3f},
		.renderOffset = {0.0f, -0.5f, 0.0f},
		.selfJointOffsetFract = {-1.0f, 0.0f, 0.0f},
		.children = vectorOf(ChildJoint{std::move(leftForearm), {0.0f, -2.0f, 0.0f}}),
	});
	auto rightUpperArm = std::make_unique<ModelNode>(ModelNode{
		.name = "rightUpperArm",
		.baseSize = {0.15f, 0.4f, 0.15f},
		.color = {0.2f, 0.6f, 0.3f},
		.renderOffset = {0.0f, -0.5f, 0.0f},
		.selfJointOffsetFract = {1.0f, 0.0f, 0.0f},
		.children = vectorOf(ChildJoint{std::move(rightForearm), {0.0f, -2.0f, 0.0f}}),
	});
	auto leftThigh = std::make_unique<ModelNode>(ModelNode{
		.name = "leftThigh",
		.baseSize = {0.2f, 0.5f, 0.2f},
		.color = {0.2f, 0.3f, 0.6f},
		.renderOffset = {0.0f, -0.5f, 0.0f},
		.selfJointOffsetFract = {1.0f, 0.0f, 0.0f},
		.children = vectorOf(ChildJoint{std::move(leftLowerLeg), {0.0f, -2.0f, 0.0f}}),
	});
	auto rightThigh = std::make_unique<ModelNode>(ModelNode{
		.name = "rightThigh",
		.baseSize = {0.2f, 0.5f, 0.2f},
		.color = {0.2f, 0.3f, 0.6f},
		.renderOffset = {0.0f, -0.5f, 0.0f},
		.selfJointOffsetFract = {-1.0f, 0.0f, 0.0f},
		.children = vectorOf(ChildJoint{std::move(rightLowerLeg), {0.0f, -2.0f, 0.0f}}),
	});

	return std::make_unique<ModelNode>(ModelNode{
		.name = "torso",
		.baseSize = {0.6f, 0.8f, 0.3f},
		.color = {0.0f, 0.5f, 0.5f},
		.children = vectorOf(ChildJoint{std::move(head), {0.0f, 1.0f, 0.0f}},
							 ChildJoint{std::move(leftUpperArm), {-1.0f, 1.0f, 0.0f}},
							 ChildJoint{std::move(rightUpperArm), {1.0f, 1.0f, 0.0f}},
							 ChildJoint{std::move(leftThigh), {-1.0f, -1.0f, 0.0f}},
							 ChildJoint{std::move(rightThigh), {1.0f, -1.0f, 0.0f}}),
	});
}

Human::Human()
	: shader_program_{}, cube_{vertex_shader_position_location}, root_{buildHumanModel()} {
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

void Human::draw(float bodyRotation, const RotationMap& rotations, const ScaleMap& scales) {
	MatrixStack stack;

	auto frame = stack.push();
	frame *= Quaternion::fromAxisAngle({0.0f, 1.0f, 0.0f}, Mat4::radians(bodyRotation)).toMatrix();

	shader_program_.use();
	drawNode_(stack, *root_, rotations, scales);
	shader_program_.unuse();
}

void Human::drawNode_(MatrixStack& stack, const ModelNode& node, const RotationMap& rotations,
					  const ScaleMap& scales) {
	float scale = 1.0f;
	Vec3 rotation;

	if (auto it = scales.find(node.name); it != scales.end())
		scale = it->second;
	if (auto it = rotations.find(node.name); it != rotations.end())
		rotation = it->second;

	Vec3 scaledSize = node.baseSize * scale;

	auto frame = stack.push();

	Vec3 offset = node.selfJointOffsetFract * scaledSize * 0.5f;
	if (offset.x != 0.0f || offset.y != 0.0f || offset.z != 0.0f)
		frame *= Mat4::translate(offset);

	frame *= Quaternion::fromEuler(Mat4::radians(rotation.x), Mat4::radians(rotation.y),
								   Mat4::radians(rotation.z))
				 .toMatrix();

	{
		auto scaled = stack.push();
		Vec3 renderOff = node.renderOffset * scaledSize;
		scaled *= Mat4::translate(renderOff);
		scaled *= Mat4::scale(scaledSize);
		shader_program_.setUniform(model_matrix_uniform_location_, scaled.top());
		shader_program_.setUniform(color_uniform_location_, node.color);
		cube_.draw();
	}

	for (const auto& joint : node.children) {
		Vec3 childOffset = joint.jointOffsetFract * scaledSize * 0.5f;
		auto childFrame = stack.push();
		if (childOffset.x != 0.0f || childOffset.y != 0.0f || childOffset.z != 0.0f)
			childFrame *= Mat4::translate(childOffset);
		drawNode_(stack, *joint.child, rotations, scales);
	}
}
