# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

```bash
# Configure (run once or after CMakeLists.txt changes)
cmake -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

# Build
cmake --build build

# Run (must run from project root for shader paths)
./build/humangl
```

## Dependencies

- GLFW 3.4
- GLEW
- C++23 compiler

## Architecture

**Initialization chain** (order matters for OpenGL context):
```
GlfwContext → GlfwWindow → GlewContext → ImguiContext → ShaderProgram → Cube
```
All init classes use RAII. Members in `App` are declared in this order to ensure correct initialization/destruction sequence.

**Data flow**: `App` owns a `Rotations` struct (defined in `Human.hpp`) and a `Human`. The GUI modifies `Rotations`, which is passed by const-ref to `Human::draw()` each frame. `Rotations` has a `float body` (Y-axis only) and `Vec3` fields for each joint (3-axis euler rotations). To add a new controllable joint, add a `Vec3` field to `Rotations`, a slider in `App::renderGui_()`, and use it in the corresponding `Human::draw*_()` method.

**Human / Cube**: `Human` holds a single `Cube` instance reused for every body part — each part just uploads a different model matrix via `MatrixStack` and calls `cube_.draw()`. To add a new body part, add a `drawPartName_(MatrixStack&)` method following the pattern of `drawTorso_`/`drawHead_`.

**Math library** (`src/math/`):
- `Vec3`, `Mat4`, `Quaternion` — custom implementations, no GLM dependency
- `Mat4` uses column-major order (OpenGL convention), indexed `m[col][row]`
- Rotation constructors: `Quaternion::fromAxisAngle()` (single-axis), `fromEuler(pitch, yaw, roll)` (3-axis joints), `fromSpherical()` — all convert via `.toMatrix()`
- Body root uses `fromAxisAngle()` (Y-axis only); all joints use `fromEuler()` with 3-axis `Vec3` rotations
- Available but unused: `Quaternion::slerp()` (for animation interpolation), `Mat4::lookAt()` (for camera)

**MatrixStack** (`src/data_structures/`):
- RAII-based matrix stack for hierarchical transforms
- `stack.push()` returns a `Frame` that auto-pops on scope exit
- `Frame::operator*=` post-multiplies (local transform applied after parent)
- Nested scopes create parent-child transform relationships (see `Human::draw()` for body hierarchy)

**Body hierarchy** (parent → children):
```
Body (Y-axis rotation)
└── Torso
    ├── Head (3-axis)
    ├── Left Upper Arm (3-axis) → Left Forearm (3-axis)
    ├── Right Upper Arm (3-axis) → Right Forearm (3-axis)
    ├── Left Thigh (3-axis) → Left Lower Leg (3-axis)
    └── Right Thigh (3-axis) → Right Lower Leg (3-axis)
```
Each `draw*_` method: pushes a frame, applies joint translation + rotation, pushes a nested scaled frame for rendering, then optionally translates to the next joint and calls the child's draw method. The "translate to end of limb, then draw child" pattern chains limb segments (e.g. upper arm → forearm).

**GUI** (`libs/imgui/`):
- Dear ImGui bundled as source, GLFW + OpenGL3 backends
- `ImguiContext` wraps init/shutdown
- Each frame: `NewFrame()` → build UI → `Render()` → `RenderDrawData()`

**Shaders** (`shaders/`):
- GLSL 4.0, loaded from files at runtime
- Paths are relative to working directory — run from project root
- No real lighting — fragment shader uses local-space Y position as a fake brightness gradient
- All body parts share the same hardcoded teal color; to add per-part colors, add a `color` uniform

## Code Style

- Tabs for indentation (width 4)
- 100 column limit
- Compile with `-Wall -Wextra -Werror`
