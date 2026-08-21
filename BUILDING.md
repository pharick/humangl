# Building HumanGL

## Ubuntu 22.04/24.04

Install the compiler, CMake, GLFW, GLEW, and OpenGL development packages:

```bash
sudo apt update
sudo apt install build-essential cmake libglfw3-dev libglew-dev libgl1-mesa-dev
```

Configure and build:

```bash
make build
```

Run the application from the project root:

```bash
make run
```

The program loads `shaders/` and `animations/` using paths relative to the
current working directory, so do not launch `build/humangl` from inside the
`build` directory.

On a headless Ubuntu server or in a container, an X11/Wayland display and an
OpenGL-capable environment are required to open the application window.

## macOS with Homebrew

Install the dependencies:

```bash
brew install cmake glfw glew
```

Then build and run using the same commands:

```bash
make build
make run
```
