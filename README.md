# HumanGL

An interactive, animated human model rendered with OpenGL. The body is a hierarchical
skeleton of cubes; joints can be posed by hand with sliders or driven by keyframe
animation clips (walk, jump, disco, gassho, idle).

## Requirements

- C++20 compiler
- CMake 3.16+
- [GLFW 3.3+](https://www.glfw.org/)
- [GLEW](https://glew.sourceforge.net/)

On macOS: `brew install cmake glfw glew`

See [BUILDING.md](BUILDING.md) for per-platform package lists and the `make`
shortcuts.

## Build

```bash
git clone --recursive <repo-url>
cd humangl

# If you cloned without --recursive, fetch the bundled ImGui:
git submodule update --init --recursive

cmake -B build
cmake --build build
```

## Run

```bash
./build/humangl
```

Run from the project root — shaders and animation clips are loaded from the
`shaders/` and `animations/` directories relative to the working directory.

## Controls

- **Controls window** — body position and rotation sliders, plus two tabs:
  - **Manual** — pose each joint with pitch/yaw/roll sliders
  - **Animation** — pick a clip and use Start / Pause / Stop and the time slider
- **Scales window** — per-part uniform scale sliders

## Adding animations

Drop a `.anim` file into `animations/` (text format):

```
duration 2.0

@keyframe 0.0
torso 0 0 0
left_upper_arm 45 0 0

@keyframe 1.0
left_upper_arm -45 0 0
```

Times are seconds, angles are degrees (`<joint> <pitch> <yaw> <roll>`). Joint names
match the snake_case list in `bodyPartFromString()` (`src/Human.cpp`). Clips loop,
and the clip name comes from the filename.
