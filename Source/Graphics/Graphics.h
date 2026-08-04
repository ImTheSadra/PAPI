#pragma once
#include <iostream>
#include <sstream>
#include <memory>

#ifdef _GL
#include <GL/gl.h>
#include <GL/glu.h>
#include <glbox.h>
#endif

#ifdef _DX
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <wrl/client.h>

#pragma comment(lib,"d3d11.lib") 
#pragma comment(lib,"d3dcompiler.lib") 

using Microsoft::WRL::ComPtr;
#endif

#include <WatchTower.h>
#include "../PUtilities.h"

namespace Pengine{
    namespace Bindable{
        class Bindable;

        template<typename Data>
        class ConstantBuffer;
    }

    class Graphics{
    public:
        static Graphics& GetInstance(){
            static Graphics gfx;
            return gfx;
        }

        ~Graphics();
        Graphics(const Graphics&) = delete;
        Graphics &operator=(const Graphics &) = delete;

        WT::Code Init();
        #ifdef _WIN32
        WT::Code Init(HWND window);
        #else

        #endif

        void ToggleDimension(bool value) {this->is3D = value;}
        void ToggleDimension() {is3D = !is3D;}

        void Clear();
        void Clear(Color color);
        WT::Code Present();

        void SetViewport(int w, int h, int x = 0, int y = 0);
        void SetViewport(){
            if(!initialized){
                wt.Error("called Graphics::SetViewport before Graphics::Init");
                return;
            }
        }

        #ifdef _DX
        ID3D11Device* GetDevice() const {return device.Get();}
        ID3D11DeviceContext* GetContext() const {return ctx.Get();}

        WT::Code CreateTargets();
        #endif

        WT::Code GPU_Info(std::string* result);
    private:
        Graphics() = default;

        #ifdef _DX
        ComPtr<ID3D11Device> device;
        ComPtr<ID3D11DeviceContext> ctx;
        ComPtr<IDXGISwapChain> swap;
        ComPtr<ID3D11RenderTargetView> renderTargetView;

        D3D_FEATURE_LEVEL featureLevel;
        D3D_DRIVER_TYPE driver;
        #endif

        #ifdef _WIN32
        HWND window = nullptr;
        #endif

        bool is3D = true;
        bool initialized = false;
        bool hasWindow = false;

        WT::WatchTower& wt = WT::WatchTower::GetInstance();
    };
};