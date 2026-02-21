#ifndef HUMAN_HPP
#define HUMAN_HPP

#include "Cube.hpp"
#include "data_structures/MatrixStack.hpp"
#include "math/Vec3.hpp"
#include "shaders/ShaderProgram.hpp"

struct Rotations {
	float body = 0.0f;
	Vec3 torso{};
	Vec3 head{};
	Vec3 leftUpperArm{};
	Vec3 leftForearm{};
	Vec3 rightUpperArm{};
	Vec3 rightForearm{};
	Vec3 leftThigh{};
	Vec3 leftLowerLeg{};
	Vec3 rightThigh{};
	Vec3 rightLowerLeg{};
};

class Human {
public:
	Human();

	void setProjectionMatrix(const Mat4& projection_matrix);
	void draw(const Rotations& rotations);

private:
	void drawTorso_(MatrixStack& stack, const Rotations& r);
	void drawHead_(MatrixStack& stack, const Rotations& r);
	void drawLeftUpperArm_(MatrixStack& stack, const Rotations& r);
	void drawLeftForearm_(MatrixStack& stack, const Rotations& r);
	void drawRightUpperArm_(MatrixStack& stack, const Rotations& r);
	void drawRightForearm_(MatrixStack& stack, const Rotations& r);
	void drawLeftThigh_(MatrixStack& stack, const Rotations& r);
	void drawLeftLowerLeg_(MatrixStack& stack, const Rotations& r);
	void drawRightThigh_(MatrixStack& stack, const Rotations& r);
	void drawRightLowerLeg_(MatrixStack& stack, const Rotations& r);

	ShaderProgram shader_program_;
	Cube cube_;

	GLint model_matrix_uniform_location_ = -1;
	GLint view_matrix_uniform_location_ = -1;
	GLint projection_matrix_uniform_location_ = -1;
	GLint color_uniform_location_ = -1;
};

#endif // HUMAN_HPP
