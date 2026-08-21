#include "App.hpp"

#include <cstdlib>
#include <exception>
#include <iostream>

int main() {
	try {
		App app(1280, 720, "HumanGL");
		app.mainLoop();
	} catch (const std::exception& e) {
		std::cerr << "humangl: fatal error: " << e.what() << '\n';
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}
