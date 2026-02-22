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
	static void unuse();

	[[nodiscard]] GLint getUniformLocation(const std::string& name) const;
	[[nodiscard]] GLint getRequiredUniformLocation(const std::string& name) const;

	static void setUniform(GLint location, const Mat4& matrix);
	void setUniform(const std::string& name, const Mat4& matrix) const;
	static void setUniform(GLint location, const Vec3& vec);

	[[nodiscard]] GLuint getId() const;
	[[nodiscard]] bool isValid() const;

private:
	static GLuint loadShader_(const std::string& filename, GLenum shaderType);
	void linkProgram_(GLuint vertexShader, GLuint fragmentShader);

	GLuint program_ = 0;
};

#endif
