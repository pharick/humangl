#include "App.hpp"
#include <cstdlib>

int main() {
	App app(1280, 720, "HumanGL");
	app.mainLoop();
	return EXIT_SUCCESS;
}
