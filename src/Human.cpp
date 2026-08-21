#include "Human.hpp"

#include <stdexcept>
#include <unordered_map>

#include "math/MathUtils.hpp"
#include "math/Quaternion.hpp"
#include "shaders/ShaderProgram.hpp"

BodyPart bodyPartFromString(const std::string& s) {
	static const std::unordered_map<std::string, BodyPart> map = {
		{"body", BodyPart::Body},
		{"torso", BodyPart::Torso},
		{"head", BodyPart::Head},
		{"left_upper_arm", BodyPart::LeftUpperArm},
		{"right_upper_arm", BodyPart::RightUpperArm},
		{"left_forearm", BodyPart::LeftForearm},
		{"right_forearm", BodyPart::RightForearm},
		{"left_thigh", BodyPart::LeftThigh},
		{"right_thigh", BodyPart::RightThigh},
		{"left_lower_leg", BodyPart::LeftLowerLeg},
		{"right_lower_leg", BodyPart::RightLowerLeg},
		{"left_foot", BodyPart::LeftFoot},
		{"right_foot", BodyPart::RightFoot},
		{"left_brow", BodyPart::LeftBrow},
		{"right_brow", BodyPart::RightBrow},
	};
	auto it = map.find(s);
	if (it == map.end()) {
		throw std::runtime_error("Unknown body part: " + s);
	}
	return it->second;
}

static constexpr GLuint kVertexShaderPositionLocation = 0;

namespace {

const Vec3 kLowerLegSize{0.18F, 0.55F, 0.18F};
const Vec3 kShoeSize{0.18F, 0.18F, 0.32F};

// The ankle is at the top of the shoe. Keep the heel flush with the back of
// the lower leg and let the remaining depth form the toe in front.
// drawNode_() multiplies renderOffset by the shoe's own scaled size, so this
// stays flush only while the shoe and lower-leg scale sliders match. Scaling
// one without the other detaches the heel from the calf.
const Vec3 kShoeRenderOffset{
	0.0F,
	-0.5F,
	(kShoeSize.z - kLowerLegSize.z) / (2.0F * kShoeSize.z),
};

template<typename... Joints>
std::vector<ChildJoint> vectorOf(Joints&&... joints) {
	std::vector<ChildJoint> vec;
	(vec.push_back(std::forward<Joints>(joints)), ...);
	return vec;
}

std::unique_ptr<ModelNode> buildHumanModel() {
	auto leftBrow = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::LeftBrow,
		.baseSize = {0.15F, 0.05F, 0.05F},
		.render = RenderInfo{.color = {0.1F, 0.1F, 0.1F}, .renderOffset = {0.0F, 0.5F, 0.2F}},
	});
	auto rightBrow = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::RightBrow,
		.baseSize = {0.15F, 0.05F, 0.05F},
		.render = RenderInfo{.color = {0.1F, 0.1F, 0.1F}, .renderOffset = {0.0F, 0.5F, 0.2F}},
	});
	auto head = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::Head,
		.baseSize = {0.4F, 0.4F, 0.4F},
		.render = RenderInfo{.color = {0.8F, 0.6F, 0.5F}, .renderOffset = {0.0F, 0.5F, 0.0F}},
		.children = vectorOf(
		ChildJoint{.child = std::move(leftBrow), .jointOffsetFract = {-0.3F, 1.35F, 1.05F}},
		ChildJoint{.child = std::move(rightBrow), .jointOffsetFract = {0.3F, 1.35F, 1.05F}}),
	});
	auto leftForearm = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::LeftForearm,
		.baseSize = {0.13F, 0.5F, 0.13F},
		.render = RenderInfo{.color = {0.8F, 0.6F, 0.5F}, .renderOffset = {0.0F, -0.5F, 0.0F}},
	});
	auto rightForearm = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::RightForearm,
		.baseSize = {0.13F, 0.5F, 0.13F},
		.render = RenderInfo{.color = {0.8F, 0.6F, 0.5F}, .renderOffset = {0.0F, -0.5F, 0.0F}},
	});
	auto leftFoot = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::LeftFoot,
		.baseSize = kShoeSize,
		.render = RenderInfo{.color = {0.48F, 0.30F, 0.16F},
							 .renderOffset = kShoeRenderOffset},
	});
	auto rightFoot = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::RightFoot,
		.baseSize = kShoeSize,
		.render = RenderInfo{.color = {0.48F, 0.30F, 0.16F},
							 .renderOffset = kShoeRenderOffset},
	});
	auto leftLowerLeg = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::LeftLowerLeg,
		.baseSize = kLowerLegSize,
		.render = RenderInfo{.color = {0.8F, 0.6F, 0.5F}, .renderOffset = {0.0F, -0.5F, 0.0F}},
		.children = vectorOf(
			ChildJoint{.child = std::move(leftFoot), .jointOffsetFract = {0.0F, -2.0F, 0.0F}}),
	});
	auto rightLowerLeg = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::RightLowerLeg,
		.baseSize = kLowerLegSize,
		.render = RenderInfo{.color = {0.8F, 0.6F, 0.5F}, .renderOffset = {0.0F, -0.5F, 0.0F}},
		.children = vectorOf(
			ChildJoint{.child = std::move(rightFoot), .jointOffsetFract = {0.0F, -2.0F, 0.0F}}),
	});
	auto leftUpperArm = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::LeftUpperArm,
		.baseSize = {0.15F, 0.4F, 0.15F},
		.render = RenderInfo{.color = {0.2F, 0.6F, 0.3F}, .renderOffset = {0.0F, -0.5F, 0.0F}},
		.selfJointOffsetFract = {-1.0F, 0.0F, 0.0F},
		.children = vectorOf(
			ChildJoint{.child = std::move(leftForearm), .jointOffsetFract = {0.0F, -2.0F, 0.0F}}),
	});
	auto rightUpperArm = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::RightUpperArm,
		.baseSize = {0.15F, 0.4F, 0.15F},
		.render = RenderInfo{.color = {0.2F, 0.6F, 0.3F}, .renderOffset = {0.0F, -0.5F, 0.0F}},
		.selfJointOffsetFract = {1.0F, 0.0F, 0.0F},
		.children = vectorOf(
			ChildJoint{.child = std::move(rightForearm), .jointOffsetFract = {0.0F, -2.0F, 0.0F}}),
	});
	auto leftThigh = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::LeftThigh,
		.baseSize = {0.2F, 0.5F, 0.2F},
		.render = RenderInfo{.color = {0.2F, 0.3F, 0.6F}, .renderOffset = {0.0F, -0.5F, 0.0F}},
		.selfJointOffsetFract = {1.0F, 0.0F, 0.0F},
		.children = vectorOf(
			ChildJoint{.child = std::move(leftLowerLeg), .jointOffsetFract = {0.0F, -2.0F, 0.0F}}),
	});
	auto rightThigh = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::RightThigh,
		.baseSize = {0.2F, 0.5F, 0.2F},
		.render = RenderInfo{.color = {0.2F, 0.3F, 0.6F}, .renderOffset = {0.0F, -0.5F, 0.0F}},
		.selfJointOffsetFract = {-1.0F, 0.0F, 0.0F},
		.children = vectorOf(
			ChildJoint{.child = std::move(rightLowerLeg), .jointOffsetFract = {0.0F, -2.0F, 0.0F}}),
	});
	auto torso = std::make_unique<ModelNode>(ModelNode{
		.part = BodyPart::Torso,
		.baseSize = {0.6F, 0.8F, 0.3F},
		.render = RenderInfo{.color = {0.0F, 0.5F, 0.5F}, .renderOffset = {0.0F, 0.5F, 0.0F}},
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

void Human::draw(const Vec3& position, float bodyRotation, const RotationMap& rotations,
				 const ScaleMap& scales, GLint modelMatrixLoc, GLint colorLoc) {
	MatrixStack stack;

	auto frame = stack.push();
	frame *= Mat4::translate(position);
	frame *= Quaternion::fromAxisAngle({0.0F, 1.0F, 0.0F}, radians(bodyRotation)).toMatrix();

	drawNode_(stack, *root_, rotations, scales, modelMatrixLoc, colorLoc);
}

void Human::drawNode_(MatrixStack& stack, const ModelNode& node, const RotationMap& rotations,
					  const ScaleMap& scales, GLint modelMatrixLoc, GLint colorLoc) {
	auto idx = bodyPartIndex(node.part);
	float scale = scales.at(idx);
	Quaternion rotation = rotations.at(idx).value_or(Quaternion{});

	Vec3 scaledSize = node.baseSize * scale;

	auto frame = stack.push();

	Vec3 offset = node.selfJointOffsetFract * scaledSize * 0.5F;
	if (!offset.isZero()) {
		frame *= Mat4::translate(offset);
	}

	frame *= rotation.toMatrix();

	if (node.render.has_value()) {
		auto scaled = stack.push();
		Vec3 renderOff = node.render->renderOffset * scaledSize;
		scaled *= Mat4::translate(renderOff);
		scaled *= Mat4::scale(scaledSize);
		ShaderProgram::setUniform(modelMatrixLoc, scaled.top());
		ShaderProgram::setUniform(colorLoc, node.render->color);
		cube_.draw();
	}

	for (const auto& joint : node.children) {
		Vec3 childOffset = joint.jointOffsetFract * scaledSize * 0.5F;
		auto childFrame = stack.push();
		if (!childOffset.isZero()) {
			childFrame *= Mat4::translate(childOffset);
		}
		drawNode_(stack, *joint.child, rotations, scales, modelMatrixLoc, colorLoc);
	}
}
