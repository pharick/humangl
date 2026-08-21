#include "GlewContext.hpp"

#include <stdexcept>
#include <string>

GlewContext::GlewContext() {
	GLenum err = glewInit();
	if (err != GLEW_OK) {
		const auto* const error_string = reinterpret_cast<const char*>(glewGetErrorString(err));
		throw std::runtime_error(std::string("Failed to initialize GLEW: ") + error_string);
	}
};
