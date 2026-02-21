#ifndef SHADERPROGRAM_HPP
#define SHADERPROGRAM_HPP

#include <string>

#include <GL/glew.h>

#include "math/Mat4.hpp"
#include "math/Vec3.hpp"

class ShaderProgram {
public:
	ShaderProgram() = default;
	~ShaderProgram();

	ShaderProgram(const ShaderProgram&) = delete;
	ShaderProgram& operator=(const ShaderProgram&) = delete;

	ShaderProgram(ShaderProgram&& other) noexcept;
	ShaderProgram& operator=(ShaderProgram&& other) noexcept;

	void loadFromFiles(const std::string& vertexPath, const std::string& fragmentPath);

	void use() const;
	void unuse() const;

	[[nodiscard]] GLint getUniformLocation(const std::string& name) const;

	void setUniform(GLint location, const Mat4& matrix) const;
	void setUniform(const std::string& name, const Mat4& matrix) const;
	void setUniform(GLint location, const Vec3& vec) const;

	GLuint getId() const { return program; }
	bool isValid() const { return program != 0; }

private:
	GLuint loadShader(const std::string& filename, GLenum shaderType);
	void linkProgram(GLuint vertexShader, GLuint fragmentShader);

	GLuint program = 0;
};

#endif
