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
All init classes use RAII. Members in `HumanGL` are declared in this order to ensure correct initialization/destruction sequence.

**Math library** (`src/math/`):
- `Vec3`, `Mat4`, `Quaternion` — custom implementations, no GLM dependency
- `Mat4` uses column-major order (OpenGL convention)
- Use `Quaternion::fromAxisAngle()` + `.toMatrix()` for rotations, not Euler angles

**MatrixStack** (`src/data_structures/`):
- RAII-based matrix stack for hierarchical transforms
- `stack.push()` returns a `Frame` that auto-pops on scope exit
- Use `frame *= Mat4::translate(...)` to accumulate transforms
- Nested scopes create parent-child transform relationships (see `renderFrame()` for body hierarchy)

**Hierarchical body rendering** (in `HumanGL::renderFrame()`):
```cpp
auto body_frame = stack.push();      // Root transform (whole body rotation)
body_frame *= rotation_matrix;
{
    auto torso_frame = stack.push(); // Child inherits parent transform
    torso_frame *= Mat4::scale(...);
    // draw torso
}
{
    auto head_frame = stack.push();  // Another child of body
    head_frame *= Mat4::translate(...); // Position relative to torso
    // draw head
}
```

**GUI** (`libs/imgui/`):
- Dear ImGui bundled as source, GLFW + OpenGL3 backends
- `ImguiContext` wraps init/shutdown
- Each frame: `NewFrame()` → build UI → `Render()` → `RenderDrawData()`

**Shaders** (`shaders/`):
- GLSL 4.0, loaded from files at runtime
- Paths are relative to working directory — run from project root

## Code Style

- Tabs for indentation (width 4)
- 100 column limit
- Compile with `-Wall -Wextra -Werror`
