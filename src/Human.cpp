#include "Human.hpp"

#include "math/Quaternion.hpp"

static constexpr const char* vertex_shader_path = "shaders/shader.vert";
static constexpr const char* fragment_shader_path = "shaders/shader.frag";

static constexpr GLuint vertex_shader_position_location = 0;

static constexpr const char* model_matrix_uniform = "modelMatrix";
static constexpr const char* view_matrix_uniform = "viewMatrix";
static constexpr const char* projection_matrix_uniform = "projectionMatrix";
static constexpr const char* color_uniform = "color";

namespace {

template<typename... Joints>
std::vector<ChildJoint> vectorOf(Joints&&... joints) {
	std::vector<ChildJoint> vec;
	(vec.push_back(std::forward<Joints>(joints)), ...);
	return vec;
}

std::unique_ptr<ModelNode> buildHumanModel() {
	auto head = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::Head,
		.baseSize = {0.4F, 0.4F, 0.4F},
		.color = {0.8F, 0.6F, 0.5F},
		.renderOffset = {0.0F, 0.5F, 0.0F},
	});
	auto leftForearm = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::LeftForearm,
		.baseSize = {0.13F, 0.5F, 0.13F},
		.color = {0.8F, 0.6F, 0.5F},
		.renderOffset = {0.0F, -0.5F, 0.0F},
	});
	auto rightForearm = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::RightForearm,
		.baseSize = {0.13F, 0.5F, 0.13F},
		.color = {0.8F, 0.6F, 0.5F},
		.renderOffset = {0.0F, -0.5F, 0.0F},
	});
	auto leftLowerLeg = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::LeftLowerLeg,
		.baseSize = {0.18F, 0.55F, 0.18F},
		.color = {0.8F, 0.6F, 0.5F},
		.renderOffset = {0.0F, -0.5F, 0.0F},
	});
	auto rightLowerLeg = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::RightLowerLeg,
		.baseSize = {0.18F, 0.55F, 0.18F},
		.color = {0.8F, 0.6F, 0.5F},
		.renderOffset = {0.0F, -0.5F, 0.0F},
	});

	auto leftUpperArm = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::LeftUpperArm,
		.baseSize = {0.15F, 0.4F, 0.15F},
		.color = {0.2F, 0.6F, 0.3F},
		.renderOffset = {0.0F, -0.5F, 0.0F},
		.selfJointOffsetFract = {-1.0F, 0.0F, 0.0F},
		.children = vectorOf(
			ChildJoint{.child = std::move(leftForearm), .jointOffsetFract = {0.0F, -2.0F, 0.0F}}),
	});
	auto rightUpperArm = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::RightUpperArm,
		.baseSize = {0.15F, 0.4F, 0.15F},
		.color = {0.2F, 0.6F, 0.3F},
		.renderOffset = {0.0F, -0.5F, 0.0F},
		.selfJointOffsetFract = {1.0F, 0.0F, 0.0F},
		.children = vectorOf(
			ChildJoint{.child = std::move(rightForearm), .jointOffsetFract = {0.0F, -2.0F, 0.0F}}),
	});
	auto leftThigh = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::LeftThigh,
		.baseSize = {0.2F, 0.5F, 0.2F},
		.color = {0.2F, 0.3F, 0.6F},
		.renderOffset = {0.0F, -0.5F, 0.0F},
		.selfJointOffsetFract = {1.0F, 0.0F, 0.0F},
		.children = vectorOf(
			ChildJoint{.child = std::move(leftLowerLeg), .jointOffsetFract = {0.0F, -2.0F, 0.0F}}),
	});
	auto rightThigh = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::RightThigh,
		.baseSize = {0.2F, 0.5F, 0.2F},
		.color = {0.2F, 0.3F, 0.6F},
		.renderOffset = {0.0F, -0.5F, 0.0F},
		.selfJointOffsetFract = {-1.0F, 0.0F, 0.0F},
		.children = vectorOf(
			ChildJoint{.child = std::move(rightLowerLeg), .jointOffsetFract = {0.0F, -2.0F, 0.0F}}),
	});

	return std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::Torso,
		.baseSize = {0.6F, 0.8F, 0.3F},
		.color = {0.0F, 0.5F, 0.5F},
		.children = vectorOf(
			ChildJoint{.child = std::move(head), .jointOffsetFract = {0.0F, 1.0F, 0.0F}},
			ChildJoint{.child = std::move(leftUpperArm), .jointOffsetFract = {-1.0F, 1.0F, 0.0F}},
			ChildJoint{.child = std::move(rightUpperArm), .jointOffsetFract = {1.0F, 1.0F, 0.0F}},
			ChildJoint{.child = std::move(leftThigh), .jointOffsetFract = {-1.0F, -1.0F, 0.0F}},
			ChildJoint{.child = std::move(rightThigh), .jointOffsetFract = {1.0F, -1.0F, 0.0F}}),
	});
}

} // namespace

Human::Human() : cube_{vertex_shader_position_location}, root_{buildHumanModel()} {
	shader_program_.loadFromFiles(vertex_shader_path, fragment_shader_path);

	model_matrix_uniform_location_ =
		shader_program_.getRequiredUniformLocation(model_matrix_uniform);
	view_matrix_uniform_location_ =
		shader_program_.getRequiredUniformLocation(view_matrix_uniform);
	projection_matrix_uniform_location_ =
		shader_program_.getRequiredUniformLocation(projection_matrix_uniform);
	color_uniform_location_ = shader_program_.getRequiredUniformLocation(color_uniform);

	auto view_matrix = Mat4::translate({0.0F, 0.0F, -4.0F});
	shader_program_.use();
	ShaderProgram::setUniform(view_matrix_uniform_location_, view_matrix);
	ShaderProgram::unuse();
}

void Human::setProjectionMatrix(const Mat4& projection_matrix) {
	shader_program_.use();
	ShaderProgram::setUniform(projection_matrix_uniform_location_, projection_matrix);
	ShaderProgram::unuse();
}

void Human::draw(float bodyRotation, const RotationMap& rotations, const ScaleMap& scales) {
	MatrixStack stack;

	auto frame = stack.push();
	frame *= Quaternion::fromAxisAngle({0.0F, 1.0F, 0.0F}, Mat4::radians(bodyRotation)).toMatrix();

	shader_program_.use();
	drawNode_(stack, *root_, rotations, scales);
	ShaderProgram::unuse();
}

void Human::drawNode_(MatrixStack& stack, const ModelNode& node, const RotationMap& rotations,
					  const ScaleMap& scales) {
	float scale = 1.0F;
	Vec3 rotation;

	if (auto it = scales.find(node.part); it != scales.end()) {
		scale = it->second;
	}
	if (auto it = rotations.find(node.part); it != rotations.end()) {
		rotation = it->second;
	}

	Vec3 scaledSize = node.baseSize * scale;

	auto frame = stack.push();

	Vec3 offset = node.selfJointOffsetFract * scaledSize * 0.5F;
	if (offset.x != 0.0F || offset.y != 0.0F || offset.z != 0.0F) {
		frame *= Mat4::translate(offset);
	}

	frame *= Quaternion::fromEuler(Mat4::radians(rotation.x), Mat4::radians(rotation.y),
								   Mat4::radians(rotation.z))
				 .toMatrix();

	{
		auto scaled = stack.push();
		Vec3 renderOff = node.renderOffset * scaledSize;
		scaled *= Mat4::translate(renderOff);
		scaled *= Mat4::scale(scaledSize);
		ShaderProgram::setUniform(model_matrix_uniform_location_, scaled.top());
		ShaderProgram::setUniform(color_uniform_location_, node.color);
		cube_.draw();
	}

	for (const auto& joint : node.children) {
		Vec3 childOffset = joint.jointOffsetFract * scaledSize * 0.5F;
		auto childFrame = stack.push();
		if (childOffset.x != 0.0F || childOffset.y != 0.0F || childOffset.z != 0.0F) {
			childFrame *= Mat4::translate(childOffset);
		}
		drawNode_(stack, *joint.child, rotations, scales);
	}
}
