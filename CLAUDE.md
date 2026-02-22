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

**Data flow**: `App` owns a `RotationMap`, `ScaleMap`, and `Human`. The GUI modifies the maps, which are passed to `Human::draw()` each frame. `RotationMap` and `ScaleMap` are `unordered_map<BodyPart, Vec3/float>` keyed by a `BodyPart` enum. To add a new controllable joint, add a `BodyPart` enum value, add it to the model tree in `buildHumanModel()`, and add sliders in `App::renderGui_()`.

**Human model**: The body is a data-driven tree of `ModelNode` structs built in `buildHumanModel()`. Each node stores its `BodyPart`, `baseSize`, `color`, `renderOffset`, `selfJointOffsetFract`, and a vector of `ChildJoint` children. `Human::drawNode_()` recursively traverses this tree, applying rotations/scales from the maps and rendering each part by reusing a single `Cube` instance with different model matrices.

**Key `ModelNode` fields**:
- `selfJointOffsetFract` — offset from parent joint to this part's pivot, as a fraction of scaled size
- `jointOffsetFract` (in `ChildJoint`) — offset from parent's center to the child joint, as a fraction of parent's scaled size
- `renderOffset` — offset for the rendered cube relative to the joint pivot (e.g., `{0, -0.5, 0}` to hang a limb below its pivot)

**Body hierarchy** (parent → children):
```
Body (Y-axis rotation, invisible pivot at hip level)
├── Torso (3-axis, renders upward from hip pivot)
│   ├── Head (3-axis)
│   ├── Left Upper Arm (3-axis) → Left Forearm (3-axis)
│   └── Right Upper Arm (3-axis) → Right Forearm (3-axis)
├── Left Thigh (3-axis) → Left Lower Leg (3-axis)
└── Right Thigh (3-axis) → Right Lower Leg (3-axis)
```
Torso rotation only affects the upper body (head + arms). Legs are siblings of the torso under the Body node, so they stay planted.

**Math library** (`src/math/`):
- `Vec3`, `Mat4`, `Quaternion` — custom implementations, no GLM dependency
- `Mat4` uses column-major order (OpenGL convention), indexed `m[col][row]`
- Rotation constructors: `Quaternion::fromAxisAngle()` (single-axis), `fromEuler(pitch, yaw, roll)` (3-axis joints) — all convert via `.toMatrix()`
- Body root uses `fromAxisAngle()` (Y-axis only); all joints use `fromEuler()`
- Available but unused: `Quaternion::slerp()` (for animation interpolation), `Mat4::lookAt()` (for camera)

**MatrixStack** (`src/data_structures/`):
- RAII-based matrix stack for hierarchical transforms
- `stack.push()` returns a `Frame` that auto-pops on scope exit
- `Frame::operator*=` post-multiplies (local transform applied after parent)
- Nested scopes create parent-child transform relationships

**Shaders** (`shaders/`):
- GLSL 4.0, loaded from files at runtime
- Paths are relative to working directory — run from project root
- Fragment shader uses local-space Y position as a fake brightness gradient
- Per-part color via `color` uniform (Vec3)

**GUI** (`libs/imgui/`):
- Dear ImGui bundled as source, GLFW + OpenGL3 backends
- `ImguiContext` wraps init/shutdown
- Two ImGui windows: "Rotations" (3-axis sliders per joint) and "Scales" (uniform scale per part)

## Code Style

- Tabs for indentation (width 4)
- 100 column limit
- Compile with `-Wall -Wextra -Werror`
