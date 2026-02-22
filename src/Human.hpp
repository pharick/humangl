#ifndef HUMAN_HPP
#define HUMAN_HPP

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "Cube.hpp"
#include "data_structures/MatrixStack.hpp"
#include "math/Vec3.hpp"
#include "shaders/ShaderProgram.hpp"

struct ModelNode;

struct ChildJoint {
	std::unique_ptr<ModelNode> child;
	Vec3 jointOffsetFract;
};

struct ModelNode {
	std::string name;
	Vec3 baseSize;
	Vec3 color;
	Vec3 renderOffset;
	Vec3 selfJointOffsetFract;
	std::vector<ChildJoint> children;
};

using RotationMap = std::unordered_map<std::string, Vec3>;
using ScaleMap = std::unordered_map<std::string, float>;

class Human {
public:
	Human();

	void setProjectionMatrix(const Mat4& projection_matrix);
	void draw(float bodyRotation = 0.0f, const RotationMap& rotations = {},
			  const ScaleMap& scales = {});

private:
	void drawNode_(MatrixStack& stack, const ModelNode& node, const RotationMap& rotations,
				   const ScaleMap& scales);

	ShaderProgram shader_program_;
	Cube cube_;
	std::unique_ptr<ModelNode> root_;

	GLint model_matrix_uniform_location_ = -1;
	GLint view_matrix_uniform_location_ = -1;
	GLint projection_matrix_uniform_location_ = -1;
	GLint color_uniform_location_ = -1;
};

#endif // HUMAN_HPP
