.PHONY: help configure build run

help:
	@echo "make configure  Configure the CMake build directory"
	@echo "make build      Configure and build the project"
	@echo "make run        Configure, build, and run HumanGL"

configure:
	cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

build: configure
	cmake --build build

run: build
	./build/humangl
