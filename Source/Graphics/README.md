# Pengine::Graphics – Hardware Abstraction for OpenGL & DirectX 11

**Pengine::Graphics** is a singleton‑based graphics manager that provides a common interface for rendering initialization, clearing, presenting, and viewport management across two backends:

- **OpenGL** (via SDL_GLContext) – when `_GL` is defined
- **DirectX 11** – when `_DX` is defined

It integrates with `Pengine::Window` (from the Platform module) and uses `WatchTower` for error logging and `WTCode` result propagation. The class is designed to be easy to use and extend, with a focus on immediate mode rendering (no complicated scene graph).

---

## Features

- ✅ **Singleton access** – `Graphics::GetInstance()`
- ✅ **Initialization** – pass a valid `Window*`, the graphics API is set up automatically based on compile‑time flags
- ✅ **Clear screen** – with a default color or a custom `Color`
- ✅ **Present / swap buffers** – `Present()` shows the rendered frame
- ✅ **Viewport control** – set custom viewport dimensions or auto‑fit to window size
- ✅ **2D / 3D toggle** – `ToggleDimension()` – a hint for your own rendering logic (does not affect the underlying API)
- ✅ **GPU info retrieval** – get a human‑readable string describing the graphics adapter / OpenGL vendor
- ✅ **DirectX 11 specific** – access to `ID3D11Device`, `ID3D11DeviceContext`, and automatic creation of render targets and swap chain
- ✅ **OpenGL specific** – access to the `SDL_GLContext`
- ✅ **Error handling** – all methods that can fail return `WTCode` and log errors via `WatchTower`

---

## Dependencies

| Library / Module     | Purpose                                       |
|----------------------|-----------------------------------------------|
| SDL2                 | Windowing and OpenGL context creation         |
| OpenGL (if `_GL`)    | OpenGL headers and `glbox.h` (helper library) |
| DirectX 11 (if `_DX`)| `d3d11.h`, `dxgi.h`, `wrl/client.h`           |

> ⚠️ The `Color` struct is expected to be defined in `Utilities.h`. A typical definition could be:
> ```cpp
> struct Color { float r, g, b, a; };
> ```

---

## API Reference

### `static Graphics& GetInstance()`

Returns the singleton instance. Use this to access all graphics methods.

### `~Graphics()`

Destructor – cleans up graphics resources (OpenGL context or DirectX COM objects).

### `WTCode Init(Window* window)`

Initializes the graphics API for the given window.

- **Parameters**:
  - `window` – a valid `Pengine::Window` pointer (must be already created)
- **Returns**:
  - `WTC_SUCCESS` on success
  - A failing `WTCode` on error (e.g., cannot create OpenGL context or DirectX device)
- **Remarks**:
  - On OpenGL: creates an SDL GL context and makes it current.
  - On DirectX: creates device, swap chain, and render target view. The swap chain uses the window’s handle (HWND on Windows) and the window’s initial size.

### `void ToggleDimension(bool value)`

Set the 3D mode flag explicitly. When `true`, your rendering code can assume perspective projection, etc.

### `void ToggleDimension()`

Flip the 3D mode flag.

> **Note**: This flag does **not** affect the graphics backend – it’s for your own high‑level logic.

### `void Clear()`

Clears the current render target with a default color.

### `void Clear(Color color)`

Clears the current render target with the specified `color`.

### `WTCode Present()`

Presents the back buffer to the screen (swaps buffers on OpenGL, calls `swap->Present()` on DX11).

### `void SetViewport(int w, int h, int x = 0, int y = 0)`

Manually sets the viewport dimensions and position.

### `void SetViewport()`

Automatically sets the viewport to the full size of the current window (calls `window->GetSize()`).  
If `initialized` is false or `window` is null, logs an error and returns early (no exception).

### `#ifdef _GL` – `SDL_GLContext GetContext() const`

Returns the SDL OpenGL context (for calling raw OpenGL functions). Only available when `_GL` is defined.

### `#ifdef _DX` – `ID3D11Device* GetDevice() const`

Returns the DirectX 11 device pointer (as `ComPtr` internal, but returns raw pointer). Use it to create resources (buffers, textures, shaders).

### `#ifdef _DX` – `ID3D11DeviceContext* GetContext() const`

Returns the immediate device context for DirectX rendering commands.

### `#ifdef _DX` – `WTCode CreateTargets()`

Re‑creates the render target view (e.g., after a window resize). Called internally by `Init`, but you may need to call it again if you handle `WM_SIZE` manually. Returns `WTCode` success/failure.

### `WTCode GPU_Info(std::string* result)`

Fills the provided string with information about the graphics hardware.

- **OpenGL** – returns vendor, renderer, version strings.
- **DirectX** – returns adapter description, feature level, VRAM (approx).

Returns `WTC_SUCCESS` on success, or a failing code if the info cannot be retrieved.

---

## Usage Examples

### 1. Basic Initialization & Loop (OpenGL)

```cpp
#include "Graphics/Graphics.h"
#include "Platform/Window.h"
#include "WatchTower/Tower.h"

int main() {
    Pengine::WatchTower::GetInstance().Init();
    SDL_Init(SDL_INIT_VIDEO);

    Pengine::Window wnd("My Game", 800, 600);
    
    auto& gfx = Pengine::Graphics::GetInstance();
    if (!gfx.Init(&wnd)) {
        // handle the error
        return -1;
    }

    bool running = true;
    SDL_Event e;
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
        }

        gfx.Clear(Pengine::Color{0.2f, 0.3f, 0.5f, 1.0f});
        // ... your rendering calls using raw OpenGL or a renderer ...
        
        gfx.Present();
    }

    SDL_Quit();
    return 0;
}
```