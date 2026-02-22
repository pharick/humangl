#include "Cube.hpp"

#include <array>

// clang-format off
static constexpr std::array<float, 72> vertices = {
	// Front face
	-0.5F, -0.5F,  0.5F,
	 0.5F, -0.5F,  0.5F,
	 0.5F,  0.5F,  0.5F,
	-0.5F,  0.5F,  0.5F,

	// Back face
	-0.5F, -0.5F, -0.5F,
	-0.5F,  0.5F, -0.5F,
	 0.5F,  0.5F, -0.5F,
	 0.5F, -0.5F, -0.5F,

	// Top face
	-0.5F,  0.5F, -0.5F,
	-0.5F,  0.5F,  0.5F,
	 0.5F,  0.5F,  0.5F,
	 0.5F,  0.5F, -0.5F,

	// Bottom face
	-0.5F, -0.5F, -0.5F,
	 0.5F, -0.5F, -0.5F,
	 0.5F, -0.5F,  0.5F,
	-0.5F, -0.5F,  0.5F,

	// Right face
	 0.5F, -0.5F, -0.5F,
	 0.5F,  0.5F, -0.5F,
	 0.5F,  0.5F,  0.5F,
	 0.5F, -0.5F,  0.5F,

	// Left face
	-0.5F, -0.5F, -0.5F,
	-0.5F, -0.5F,  0.5F,
	-0.5F,  0.5F,  0.5F,
	-0.5F,  0.5F, -0.5F,
};

static constexpr std::array<GLuint, 36> indices = {
	0,  1,  2,  2,  3,  0,   // Front
	4,  5,  6,  6,  7,  4,   // Back
	8,  9,  10, 10, 11, 8,   // Top
	12, 13, 14, 14, 15, 12,  // Bottom
	16, 17, 18, 18, 19, 16,  // Right
	20, 21, 22, 22, 23, 20,  // Left
};
// clang-format on

Cube::Cube(GLuint shaderLocation) {
	glGenVertexArrays(1, &vao_);
	glGenBuffers(1, &vbo_);
	glGenBuffers(1, &ebo_);

	glBindVertexArray(vao_);

	glBindBuffer(GL_ARRAY_BUFFER, vbo_);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices.data(), GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(shaderLocation, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(shaderLocation);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

Cube::~Cube() {
	cleanup_();
}

Cube::Cube(Cube&& other) noexcept : vao_(other.vao_), vbo_(other.vbo_), ebo_(other.ebo_) {
	other.vao_ = 0;
	other.vbo_ = 0;
	other.ebo_ = 0;
}

Cube& Cube::operator=(Cube&& other) noexcept {
	if (this != &other) {
		cleanup_();

		vao_ = other.vao_;
		vbo_ = other.vbo_;
		ebo_ = other.ebo_;

		other.vao_ = 0;
		other.vbo_ = 0;
		other.ebo_ = 0;
	}
	return *this;
}

void Cube::draw() const {
	glBindVertexArray(vao_);
	glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, nullptr);
	glBindVertexArray(0);
}

void Cube::cleanup_() {
	glDeleteVertexArrays(1, &vao_);
	glDeleteBuffers(1, &vbo_);
	glDeleteBuffers(1, &ebo_);
}
