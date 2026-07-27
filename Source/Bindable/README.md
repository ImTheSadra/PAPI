# Pengine::Bindable – Abstract Rendering Resources

**Pengine::Bindable** is a hardware‑agnostic abstraction layer for rendering resources. It provides:

- **Shaders** (vertex + pixel/fragment)
- **Models** (vertex and index buffers, vertex array objects)
- **Constant Buffers** (uniform buffers for per‑object or per‑frame data)
- **Camera** (a specialized constant buffer for view/projection matrices)

The library supports **two backends** – OpenGL (`_GL`) and DirectX 11 (`_DX`) – and the same C++ code works on both, switching at compile time.

> 💡 “Bindable” means any object that can be bound to the graphics pipeline (e.g., `Bind()` method). The backend handles the actual API calls.

---

## Features

- ✅ **Unified interface** – `Bind()`, `GetName()`, etc. All bindables inherit from `Bindable` base.
- ✅ **Shader compilation** – loads vertex/pixel shader pairs (or single DX shader with multiple entry points)
- ✅ **Vertex format description** – `ShaderInput::Attribute` describes the vertex layout (position, normal, texcoord, etc.)
- ✅ **Model (mesh) class** – template‑based for any vertex type; handles vertex and index buffers, and OpenGL VAOs.
- ✅ **Constant buffers** – updateable CPU‑side data that is sent to the GPU (e.g., transformation matrices, lighting parameters)
- ✅ **Camera bindable** – automatically updates a constant buffer with view/projection matrices; supports 2D and 3D modes.

---

## Dependencies

- **Pengine::Graphics** – for device/context access (DX11) or OpenGL context
- **Pengine::WatchTower** – error handling
- **Utilities.h** – probably contains `Vector`, `Position`, `CameraData` structs
- **Backend libraries**:
  - OpenGL: `GL/gl.h`, `GL/glu.h`, and optionally `GL/glx.h` for X11
  - DirectX 11: `d3d11.h`, `d3dcompiler.h`, `wrl/client.h`

The `ShaderInput::Attribute` and `CameraData` must be defined elsewhere (likely in `Utilities.h` or `Bindable.h`).

---

## Core Classes

### `class Shader : public Bindable`

Represents a GPU program (vertex + pixel shader).  
- **OpenGL**: compiles two separate shaders (vertex and fragment) and links them into a GL program.
- **DX11**: compiles a single HLSL source with two entry points (`"VS"` and `"PS"`), creates vertex shader, pixel shader, and an input layout matching the vertex attributes.

#### Constructors

```cpp
// OpenGL & DX11 shared: separate vertex and pixel source strings
Shader(std::string v_src, std::string p_src,
       std::vector<ShaderInput::Attribute> attributes,
       const char* name, int stride);

#ifdef _DX
// DX11 only: single source with two entry points
Shader(std::string source,
       std::vector<ShaderInput::Attribute> attributes,
       const char* name, int stride);
#endif
```