#include "Human.hpp"

#include "data_structures/MatrixStack.hpp"
#include "shaders/ShaderProgram.hpp"

static constexpr float BASE_TORSO_WIDTH = 0.6f;
static constexpr float BASE_TORSO_HEIGHT = 0.8f;
static constexpr float BASE_TORSO_DEPTH = 0.3f;
static constexpr float BASE_HEAD_SIZE = 0.4f;

Human::Human(ShaderProgram& shader_program, GLuint vertex_shader_position_location,
			 const char* model_matrix_uniform)
	: shader_program_(shader_program), cube_{vertex_shader_position_location},
	  model_matrix_uniform_(model_matrix_uniform) {}

void Human::draw(const Rotations& rotations) {
	MatrixStack model_matrix_stack;

	GLint model_matrix_uniform_location = shader_program_.getUniformLocation(model_matrix_uniform_);

	{
		auto body_frame = model_matrix_stack.push();
		body_frame *=
			Quaternion::fromAxisAngle({0.0f, 1.0f, 0.0f}, Mat4::radians(rotations.body)).toMatrix();

		{
			auto torso_frame = model_matrix_stack.push();
			torso_frame *= Mat4::scale({BASE_TORSO_WIDTH, BASE_TORSO_HEIGHT, BASE_TORSO_DEPTH});
			shader_program_.setUniform(model_matrix_uniform_location, torso_frame.top());
			cube_.draw();
		}

		{
			auto head_frame = model_matrix_stack.push();
			head_frame *= Mat4::translate({0.0f, BASE_TORSO_HEIGHT / 2.0f, 0.0f});
			head_frame *= Mat4::translate({0.0f, BASE_HEAD_SIZE / 2.0f, 0.0f});
			head_frame *= Mat4::scale({BASE_HEAD_SIZE, BASE_HEAD_SIZE, BASE_HEAD_SIZE});
			shader_program_.setUniform(model_matrix_uniform_location, head_frame.top());
			cube_.draw();
		}
	}
}
