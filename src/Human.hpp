#ifndef HUMAN_HPP
#define HUMAN_HPP

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <GL/glew.h>

#include "Cube.hpp"
#include "data_structures/MatrixStack.hpp"
#include "math/Quaternion.hpp"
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
	LeftBrow,
	RightBrow,
	LeftButtock,
	RightButtock,
	Count_,
};

inline constexpr std::size_t kBodyPartCount = static_cast<std::size_t>(BodyPart::Count_);

constexpr std::size_t bodyPartIndex(BodyPart bp) {
	return static_cast<std::size_t>(bp);
}

BodyPart bodyPartFromString(const std::string& s);

struct ModelNode;

struct ChildJoint {
	std::unique_ptr<ModelNode> child;
	Vec3 jointOffsetFract;
};

struct RenderInfo {
	Vec3 color;
	Vec3 renderOffset;
};

struct ModelNode {
	BodyPart part;
	Vec3 baseSize;
	std::optional<RenderInfo> render;
	Vec3 selfJointOffsetFract;
	std::vector<ChildJoint> children;
};

using RotationMap = std::array<std::optional<Quaternion>, kBodyPartCount>;
using ScaleMap = std::array<float, kBodyPartCount>;

class Human {
public:
	Human();

	void draw(const Vec3& position, float bodyRotation, const RotationMap& rotations,
			  const ScaleMap& scales, GLint modelMatrixLoc, GLint colorLoc);

private:
	void drawNode_(MatrixStack& stack, const ModelNode& node, const RotationMap& rotations,
				   const ScaleMap& scales, GLint modelMatrixLoc, GLint colorLoc);

	Cube cube_;
	std::unique_ptr<ModelNode> root_;
};

#endif // HUMAN_HPP
