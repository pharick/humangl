# Building HumanGL

## Ubuntu 22.04/24.04

Install the compiler, CMake, GLFW, GLEW, and OpenGL development packages:

```bash
sudo apt update
sudo apt install build-essential cmake libglfw3-dev libglew-dev libgl1-mesa-dev
```

The project needs a C++20 compiler; the `g++` shipped by `build-essential` on
22.04 and later is new enough.

Fetch the bundled ImGui (skip if you cloned with `--recursive`) — the CMake
configure step aborts without it:

```bash
git submodule update --init --recursive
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

Fetch the bundled ImGui if you cloned without `--recursive`:

```bash
git submodule update --init --recursive
```

Then build and run using the same commands:

```bash
make build
make run
```
