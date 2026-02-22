#include "GlewContext.hpp"

#include <format>
#include <stdexcept>

GlewContext::GlewContext() {
	GLenum err = glewInit();
	if (err != GLEW_OK) {
		const auto* const error_string = reinterpret_cast<const char*>(glewGetErrorString(err));
		throw std::runtime_error(std::format("Failed to initialize GLEW: {}", error_string));
	}
};
