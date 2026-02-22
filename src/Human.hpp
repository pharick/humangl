#ifndef HUMAN_HPP
#define HUMAN_HPP

#include <cstdint>
#include <memory>
#include <unordered_map>
#include <vector>

#include <GL/glew.h>

#include "Cube.hpp"
#include "data_structures/MatrixStack.hpp"
#include "math/Vec3.hpp"

enum class BodyPart : std::uint8_t {
	Body,
	Torso,
	Head,
	LeftUpperArm,
	RightUpperArm,
	LeftForearm,
	RightForearm,
	LeftThigh,
	RightThigh,
	LeftLowerLeg,
	RightLowerLeg,
};

struct BodyPartHash {
	std::size_t operator()(BodyPart bp) const {
		return std::hash<std::uint8_t>{}(static_cast<std::uint8_t>(bp));
	}
};

struct ModelNode;

struct ChildJoint {
	std::unique_ptr<ModelNode> child;
	Vec3 jointOffsetFract;
};

struct ModelNode {
	BodyPart part;
	Vec3 baseSize;
	Vec3 color;
	Vec3 renderOffset;
	Vec3 selfJointOffsetFract;
	std::vector<ChildJoint> children;
};

using RotationMap = std::unordered_map<BodyPart, Vec3, BodyPartHash>;
using ScaleMap = std::unordered_map<BodyPart, float, BodyPartHash>;

class Human {
public:
	Human();

	void draw(float bodyRotation, const RotationMap& rotations, const ScaleMap& scales,
			  GLint modelMatrixLoc, GLint colorLoc);

private:
	void drawNode_(MatrixStack& stack, const ModelNode& node, const RotationMap& rotations,
				   const ScaleMap& scales, GLint modelMatrixLoc, GLint colorLoc);

	Cube cube_;
	std::unique_ptr<ModelNode> root_;
};

#endif // HUMAN_HPP
