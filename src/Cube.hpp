#ifndef CUBE_HPP
#define CUBE_HPP

#include <GL/glew.h>

class Cube {
public:
	explicit Cube(GLuint shaderLocation);
	~Cube();

	Cube(const Cube&) = delete;
	Cube& operator=(const Cube&) = delete;

	Cube(Cube&& other) noexcept;
	Cube& operator=(Cube&& other) noexcept;

	void draw() const;

private:
	GLuint vao_ = 0;
	GLuint vbo_ = 0;
	GLuint ebo_ = 0;

	void cleanup_();
};

#endif // CUBE_HPP
