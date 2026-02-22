#include "ShaderProgram.hpp"

#include <format>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

ShaderProgram::~ShaderProgram() {
	if (program_ != 0) {
		glDeleteProgram(program_);
	}
}

ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept : program_(other.program_) {
	other.program_ = 0;
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other) noexcept {
	if (this != &other) {
		if (program_ != 0) {
			glDeleteProgram(program_);
		}
		program_ = other.program_;
		other.program_ = 0;
	}
	return *this;
}

void ShaderProgram::loadFromFiles(const std::string& vertexPath, const std::string& fragmentPath) {
	GLuint vertexShader = loadShader_(vertexPath, GL_VERTEX_SHADER);

	GLuint fragmentShader = 0;
	try {
		fragmentShader = loadShader_(fragmentPath, GL_FRAGMENT_SHADER);
	} catch (...) {
		glDeleteShader(vertexShader);
		throw;
	}

	try {
		linkProgram_(vertexShader, fragmentShader);
	} catch (...) {
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);
		throw;
	}

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

void ShaderProgram::use() const {
	glUseProgram(program_);
}

void ShaderProgram::unuse() {
	glUseProgram(0);
}

GLuint ShaderProgram::getId() const {
	return program_;
}

bool ShaderProgram::isValid() const {
	return program_ != 0;
}

GLint ShaderProgram::getUniformLocation(const std::string& name) const {
	return glGetUniformLocation(program_, name.c_str());
}

GLint ShaderProgram::getRequiredUniformLocation(const std::string& name) const {
	GLint location = getUniformLocation(name);
	if (location == -1) {
		throw std::runtime_error(std::format("Uniform '{}' not found in shader", name));
	}
	return location;
}

void ShaderProgram::setUniform(GLint location, const Mat4& matrix) {
	glUniformMatrix4fv(location, 1, GL_FALSE, matrix.data());
}

void ShaderProgram::setUniform(const std::string& name, const Mat4& matrix) const {
	GLint location = getUniformLocation(name);
	setUniform(location, matrix);
}

void ShaderProgram::setUniform(GLint location, const Vec3& vec) {
	glUniform3f(location, vec.x, vec.y, vec.z);
}

GLuint ShaderProgram::loadShader_(const std::string& filename, GLenum shaderType) {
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

	GLint status = 0;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE) {
		GLint infoLogLength = 0;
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

void ShaderProgram::linkProgram_(GLuint vertexShader, GLuint fragmentShader) {
	if (program_ != 0) {
		glDeleteProgram(program_);
	}
	program_ = glCreateProgram();
	glAttachShader(program_, vertexShader);
	glAttachShader(program_, fragmentShader);

	glLinkProgram(program_);

	GLint status = 0;
	glGetProgramiv(program_, GL_LINK_STATUS, &status);
	if (status == GL_FALSE) {
		GLint infoLogLength = 0;
		glGetProgramiv(program_, GL_INFO_LOG_LENGTH, &infoLogLength);
		std::vector<GLchar> infoLog(infoLogLength + 1);
		glGetProgramInfoLog(program_, infoLogLength, nullptr, infoLog.data());
		std::string errorMsg = std::format("Shader link failure: {}", infoLog.data());
		glDeleteProgram(program_);
		program_ = 0;
		throw std::runtime_error(errorMsg);
	}

	glDetachShader(program_, vertexShader);
	glDetachShader(program_, fragmentShader);
}
