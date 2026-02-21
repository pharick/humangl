#ifndef HUMAN_HPP
#define HUMAN_HPP

#include "Cube.hpp"
#include "shaders/ShaderProgram.hpp"

struct Rotations {
	float body = 0.0f;
};

class Human {
public:
	Human(ShaderProgram& shader_program, GLuint vertex_shader_position_location,
		  const char* model_matrix_uniform);

	void draw(const Rotations& rotations);

private:
	ShaderProgram& shader_program_;
	Cube cube_;
	const char* model_matrix_uniform_;
};

#endif // HUMAN_HPP
