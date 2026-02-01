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
GlfwContext → GlfwWindow → GlewContext → ShaderProgram → Cube
```
All init classes use RAII. Members in `HumanGL` are declared in this order to ensure correct initialization/destruction sequence.

**Math library** (`src/math/`):
- `Vec3`, `Mat4`, `Quaternion` — custom implementations, no GLM dependency
- `Mat4` uses column-major order (OpenGL convention)
- `Mat4::rotate()` takes a `Quaternion`, not Euler angles

**MatrixStack** (`src/data_structures/`):
- RAII-based matrix stack for hierarchical transforms
- `stack.push()` returns a `Frame` that auto-pops on scope exit
- Use `frame *= Mat4::translate(...)` to accumulate transforms

**Shaders** (`shaders/`):
- GLSL 4.0, loaded from files at runtime
- Paths are relative to working directory — run from project root

## Code Style

- Tabs for indentation (width 4)
- 100 column limit
- Compile with `-Wall -Wextra -Werror`
