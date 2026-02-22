#include "Human.hpp"

#include "math/Quaternion.hpp"
#include "shaders/ShaderProgram.hpp"

static constexpr GLuint kVertexShaderPositionLocation = 0;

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
	auto torso = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::Torso,
		.baseSize = {0.6F, 0.8F, 0.3F},
		.color = {0.0F, 0.5F, 0.5F},
		.renderOffset = {0.0F, 0.5F, 0.0F},
		.children = vectorOf(
			ChildJoint{.child = std::move(head), .jointOffsetFract = {0.0F, 2.0F, 0.0F}},
			ChildJoint{.child = std::move(leftUpperArm), .jointOffsetFract = {-1.0F, 2.0F, 0.0F}},
			ChildJoint{.child = std::move(rightUpperArm), .jointOffsetFract = {1.0F, 2.0F, 0.0F}}),
	});
	return std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::Body,
		.baseSize = {0.6F, 0.0F, 0.3F},
		.children = vectorOf(
			ChildJoint{.child = std::move(torso), .jointOffsetFract = {0.0F, 0.0F, 0.0F}},
			ChildJoint{.child = std::move(leftThigh), .jointOffsetFract = {-1.0F, 0.0F, 0.0F}},
			ChildJoint{.child = std::move(rightThigh), .jointOffsetFract = {1.0F, 0.0F, 0.0F}}),
	});
}

} // anonymous namespace

Human::Human() : cube_{kVertexShaderPositionLocation}, root_{buildHumanModel()} {}

void Human::draw(float bodyRotation, const RotationMap& rotations, const ScaleMap& scales,
				 GLint modelMatrixLoc, GLint colorLoc) {
	MatrixStack stack;

	auto frame = stack.push();
	frame *= Quaternion::fromAxisAngle({0.0F, 1.0F, 0.0F}, Mat4::radians(bodyRotation)).toMatrix();

	drawNode_(stack, *root_, rotations, scales, modelMatrixLoc, colorLoc);
}

void Human::drawNode_(MatrixStack& stack, const ModelNode& node, const RotationMap& rotations,
					  const ScaleMap& scales, GLint modelMatrixLoc, GLint colorLoc) {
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
		ShaderProgram::setUniform(modelMatrixLoc, scaled.top());
		ShaderProgram::setUniform(colorLoc, node.color);
		cube_.draw();
	}

	for (const auto& joint : node.children) {
		Vec3 childOffset = joint.jointOffsetFract * scaledSize * 0.5F;
		auto childFrame = stack.push();
		if (childOffset.x != 0.0F || childOffset.y != 0.0F || childOffset.z != 0.0F) {
			childFrame *= Mat4::translate(childOffset);
		}
		drawNode_(stack, *joint.child, rotations, scales, modelMatrixLoc, colorLoc);
	}
}
