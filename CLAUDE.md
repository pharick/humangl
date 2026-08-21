# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

```bash
# Fetch vendored ImGui (run once after cloning)
git submodule update --init --recursive

# Configure (run once or after CMakeLists.txt changes)
cmake -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

# Build
cmake --build build

# Run (must run from project root for shader and animation paths)
./build/humangl
```

## Dependencies

- GLFW 3.3 or newer
- GLEW
- OpenGL
- C++20 compiler
- Dear ImGui (git submodule at `libs/imgui`, built as a separate static library without `-Werror`)

## Architecture

**Initialization chain** (order matters for OpenGL context):
```
GlfwContext → GlfwWindow → GlewContext → ImguiContext → ShaderProgram → Cube → AnimationPlayer
```
All init classes use RAII. Members in `App` are declared in this order to ensure correct initialization/destruction sequence. Any init failure throws `std::runtime_error`, caught in `main()` which prints to stderr and exits nonzero.

**Data flow**: `App` owns a `RotationMap`, `ScaleMap`, `Human`, and `AnimationPlayer`. `RotationMap` is `std::array<std::optional<Quaternion>, kBodyPartCount>`; `ScaleMap` is `std::array<float, kBodyPartCount>`; both are indexed via `bodyPartIndex(BodyPart)`. The GUI edits per-joint Euler angles (`rotation_eulers_`, the source of truth for sliders) and converts them to quaternions in `rotations_` on change — sliders are not derived from quaternions, because the Euler decomposition can't represent yaw beyond ±90°. During playback the `AnimationPlayer` produces a separate `RotationMap` each frame (`animated_rotations_`); `App::renderFrame_()` draws the animated map when the Animation tab is active, otherwise the manual pose. To add a new controllable joint: add a `BodyPart` enum value, add its name to `bodyPartFromString()` in `Human.cpp`, add it to the model tree in `buildHumanModel()`, and add sliders in `App::renderRotationSliders_()` / `App::renderGui_()`.

**Human model**: The body is a data-driven tree of `ModelNode` structs built in `buildHumanModel()`. Each node stores its `BodyPart`, `baseSize`, an optional `RenderInfo` (`color` + `renderOffset`; nodes without it, like the `Body` root, are invisible pivots), `selfJointOffsetFract`, and a vector of `ChildJoint` children. `Human::drawNode_()` recursively traverses this tree, applying rotations/scales from the maps and rendering each part by reusing a single `Cube` instance with different model matrices.

**Key `ModelNode` fields**:
- `selfJointOffsetFract` — offset from parent joint to this part's pivot, as a fraction of this part's own scaled size (arms use it to hang outside the torso edge; thighs to sit inside the hip span)
- `jointOffsetFract` (in `ChildJoint`) — offset from parent's center to the child joint, as a fraction of parent's scaled size
- `renderOffset` (in `RenderInfo`) — offset for the rendered cube relative to the joint pivot (e.g., `{0, -0.5, 0}` to hang a limb below its pivot)

**Body hierarchy** (parent → children):
```
Body (Y-axis rotation + position, invisible pivot at hip level)
├── Torso (3-axis, renders upward from hip pivot)
│   ├── Head (3-axis)
│   ├── Left Upper Arm (3-axis) → Left Forearm (3-axis)
│   └── Right Upper Arm (3-axis) → Right Forearm (3-axis)
├── Left Thigh (3-axis) → Left Lower Leg (3-axis)
└── Right Thigh (3-axis) → Right Lower Leg (3-axis)
```
Torso rotation only affects the upper body (head + arms). Legs are siblings of the torso under the Body node, so they stay planted.

**Animation** (`src/animation/`):
- `AnimationLoader` parses `.anim` files; `AnimationPlayer` owns the clip library (loaded from `animations/` at startup; malformed files are warned about on stderr and skipped), playback state, and its own ImGui controls.
- `.anim` format (line-based text, `#` comments): `duration <seconds>`, then `@keyframe <time>` headers each followed by `<joint_name> <pitch> <yaw> <roll>` lines in degrees. Joint names are the snake_case strings in `bodyPartFromString()` (`Human.cpp`). Clip name comes from the filename stem. Rotations are converted to quaternions at load; playback interpolates with `Quaternion::slerp()` and wraps for looping. A joint present on only one side of a keyframe pair is held, not blended toward identity.

**Math library** (`src/math/`):
- `Vec3`, `Mat4`, `Quaternion` — custom implementations, no GLM dependency
- `Mat4` uses column-major order (OpenGL convention), indexed `m[col][row]`
- Rotation constructors: `Quaternion::fromAxisAngle()` (single-axis), `fromEuler(pitch, yaw, roll)` / `fromEulerDegrees(Vec3)` (3-axis joints) — all convert via `.toMatrix()`. `toEuler()`/`toEulerDegrees()` invert `fromEuler` (ZYX intrinsic) with a gimbal-lock branch at yaw ±90°.
- Body root uses `fromAxisAngle()` (Y-axis only); all joints use `fromEuler()`
- `Quaternion::slerp()` drives animation interpolation. Available but unused: `Mat4::lookAt()` (for camera)

**MatrixStack** (`src/data_structures/`):
- RAII-based matrix stack for hierarchical transforms
- `stack.push()` returns a `Frame` that auto-pops on scope exit
- `Frame::operator*=` post-multiplies (local transform applied after parent)
- Nested scopes create parent-child transform relationships
- A `Frame` may only be multiplied/read while it is the innermost live frame (asserted via a stored depth)

**Shaders** (`shaders/`):
- GLSL 4.0, loaded from files at runtime
- Paths are relative to working directory — run from project root
- Fragment shader uses local-space Y position as a fake brightness gradient
- Per-part color via `color` uniform (Vec3)

**GUI** (`libs/imgui/`):
- Dear ImGui bundled as a git submodule, GLFW + OpenGL3 backends (`ImguiContext` wraps init/shutdown and passes `"#version 400"` explicitly)
- Two ImGui windows: "Controls" (position/body-rotation sliders plus Manual and Animation tabs — Manual has 3-axis rotation sliders per joint, Animation has clip selection/playback and a disabled read-only copy of the sliders) and "Scales" (uniform scale per part)
- Switching to the Manual tab pauses playback (playhead survives); Stop is explicit

## Code Style

- Tabs for indentation (width 4)
- 100 column limit
- Compile with `-Wall -Wextra -Werror` (project code only; vendored ImGui is exempt)
