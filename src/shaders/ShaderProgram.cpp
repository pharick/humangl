#include "ShaderProgram.hpp"

#include <format>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

ShaderProgram::~ShaderProgram() {
	if (program != 0) {
		glDeleteProgram(program);
	}
}

ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept : program(other.program) {
	other.program = 0;
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other) noexcept {
	if (this != &other) {
		if (program != 0) {
			glDeleteProgram(program);
		}
		program = other.program;
		other.program = 0;
	}
	return *this;
}

void ShaderProgram::loadFromFiles(const std::string& vertexPath, const std::string& fragmentPath) {
	GLuint vertexShader = loadShader(vertexPath, GL_VERTEX_SHADER);

	GLuint fragmentShader = 0;
	try {
		fragmentShader = loadShader(fragmentPath, GL_FRAGMENT_SHADER);
	} catch (...) {
		glDeleteShader(vertexShader);
		throw;
	}

	try {
		linkProgram(vertexShader, fragmentShader);
	} catch (...) {
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);
		throw;
	}

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

void ShaderProgram::use() const {
	glUseProgram(program);
}

void ShaderProgram::unuse() const {
	glUseProgram(0);
}

GLint ShaderProgram::getUniformLocation(const std::string& name) const {
	return glGetUniformLocation(program, name.c_str());
}

void ShaderProgram::setUniform(GLint location, const Mat4& matrix) const {
	glUniformMatrix4fv(location, 1, GL_FALSE, matrix.data());
}

void ShaderProgram::setUniform(const std::string& name, const Mat4& matrix) const {
	GLint location = getUniformLocation(name);
	setUniform(location, matrix);
}

void ShaderProgram::setUniform(GLint location, const Vec3& vec) const {
	glUniform3f(location, vec.x, vec.y, vec.z);
}

GLuint ShaderProgram::loadShader(const std::string& filename, GLenum shaderType) {
	std::ifstream shaderFile(filename);
	if (!shaderFile.is_open()) {
		throw std::runtime_error(std::format("Failed to open shader file: {}", filename));
	}

	std::stringstream shaderData;
	shaderData << shaderFile.rdbuf();
	std::string shaderStr = shaderData.str();
	const char* shaderStrData = shaderStr.c_str();

	GLuint shader = glCreateShader(shaderType);
	glShaderSource(shader, 1, &shaderStrData, nullptr);
	glCompileShader(shader);

	GLint status;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		GLint infoLogLength;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLogLength);
		std::vector<GLchar> infoLog(infoLogLength + 1);
		glGetShaderInfoLog(shader, infoLogLength, nullptr, infoLog.data());
		std::string errorMsg =
			std::format("Shader compile failure in {}: {}", filename, infoLog.data());
		glDeleteShader(shader);
		throw std::runtime_error(errorMsg);
	}

	return shader;
}

void ShaderProgram::linkProgram(GLuint vertexShader, GLuint fragmentShader) {
	program = glCreateProgram();
	glAttachShader(program, vertexShader);
	glAttachShader(program, fragmentShader);

	glLinkProgram(program);

	GLint status;
	glGetProgramiv(program, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		GLint infoLogLength;
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &infoLogLength);
		std::vector<GLchar> infoLog(infoLogLength + 1);
		glGetProgramInfoLog(program, infoLogLength, nullptr, infoLog.data());
		std::string errorMsg = std::format("Shader link failure: {}", infoLog.data());
		glDeleteProgram(program);
		program = 0;
		throw std::runtime_error(errorMsg);
	}

	glDetachShader(program, vertexShader);
	glDetachShader(program, fragmentShader);
}
