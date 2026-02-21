#ifndef CUBE_HPP
#define CUBE_HPP

#include <GL/glew.h>

class Cube {
public:
	Cube(GLuint shaderLocation);
	~Cube();

	Cube(const Cube&) = delete;
	Cube& operator=(const Cube&) = delete;

	Cube(Cube&& other) noexcept;
	Cube& operator=(Cube&& other) noexcept;

	void draw();

private:
	GLuint vao_;
	GLuint vbo_;
	GLuint ebo_;

	void cleanup_();
};

#endif // CUBE_HPP
