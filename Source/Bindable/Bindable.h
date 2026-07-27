#pragma once
#include "../Graphics/Graphics.h"

#ifdef _GL
#include <GL/gl.h>
#include <GL/glu.h>
#endif

#ifdef _DX
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;
#endif

namespace Pengine{
    class Graphics;
};

namespace Pengine::Bindable{
    class Bindable{
    public:
        Bindable() = default;
        virtual ~Bindable() = default;

        virtual void Bind() = 0;
    private:
    };
};