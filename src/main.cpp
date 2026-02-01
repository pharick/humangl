#include "HumanGL.hpp"
#include <cstdlib>

int main() {
	HumanGL app(1280, 720, "HumanGL");
	app.mainLoop();
	return EXIT_SUCCESS;
}
