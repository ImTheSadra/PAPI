#ifdef _DX
#include "Graphics.h"
#include "../Bindable/ConstantBuffer.h"
#include "../Bindable/Bindable.h"

namespace Pengine{
    Graphics::~Graphics(){
        
    }

    WTCode Graphics::Init(Window* _window){
        this->window = _window;

        auto size = window->GetSize();
        UINT cdf = 0;
        #ifdef _DEBUG
        cdf |= D3D11_CREATE_DEVICE_DEBUG;
        #endif

        D3D_DRIVER_TYPE drivers[] = {
            D3D_DRIVER_TYPE_HARDWARE,
            D3D_DRIVER_TYPE_WARP,
            D3D_DRIVER_TYPE_REFERENCE};
        UINT numDrivers = ARRAYSIZE(drivers);

        D3D_FEATURE_LEVEL features[] = {
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_1,
            D3D_FEATURE_LEVEL_10_0,
            D3D_FEATURE_LEVEL_9_3};
        UINT numFeatures = ARRAYSIZE(features);

        DXGI_SWAP_CHAIN_DESC sd{};
        sd.BufferCount = 1;
        sd.BufferDesc.Width = size.w;
        sd.BufferDesc.Height = size.h;
        sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        sd.BufferDesc.RefreshRate.Numerator = 60;
        sd.BufferDesc.RefreshRate.Denominator = 1;
        sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sd.OutputWindow = window->GetHandle();
        sd.SampleDesc.Count = 1;
        sd.SampleDesc.Quality = 0;
        sd.Windowed = TRUE;

        HRESULT hr;
        for (UINT dti = 0; dti < numDrivers; dti++)
        {
            driver = drivers[dti];
            hr = D3D11CreateDeviceAndSwapChain(
                nullptr, driver, nullptr, cdf, features, numFeatures,
                D3D11_SDK_VERSION, &sd, &swap, &device, &featureLevel,
                &ctx
            );
            if (hr == DXGI_ERROR_SDK_COMPONENT_MISSING && (cdf & D3D11_CREATE_DEVICE_DEBUG)){
                #ifdef _DEBUG
                wt.Warn("Debug mode is on but the windows sdk doesnt contain DXGI Error component.");
                #endif
                hr = D3D11CreateDeviceAndSwapChain(
                    nullptr, driver, nullptr, 0, features, numFeatures,
                    D3D11_SDK_VERSION, &sd, &swap, &device, &featureLevel,
                    &ctx
                );
            }
            if (SUCCEEDED(hr))
                break;
            if (dti >= numDrivers)
                GFX_Check(hr);
        }
        WTC_CheckHR(hr);

        WTC_TRY(CreateTargets());

        initialized = true;

        SetViewport();

        wt.Succeed("DirectX has initalized on SDL2");
        std::string gpu;
        WTC_TRY(GPU_Info(&gpu));

        wt.Log(gpu.c_str(), false);

        return WTC_SUCCESS;
    }

    WTCode Graphics::CreateTargets(){
        renderTargetView.Reset();
        
        Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
        HRESULT hr = swap->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void **>(backBuffer.GetAddressOf()));
        WTC_CheckHR(hr);

        hr = device->CreateRenderTargetView(backBuffer.Get(), nullptr, &renderTargetView);
        WTC_CheckHR(hr);
        return WTC_SUCCESS;
    }

    WTCode Graphics::Present(){
        if(!initialized){
            wt.Warn("called Graphics::Present before Graphics::Init");
            return WT_SUCCESS;
        }
        
        GFX_Check(swap->Present(1,0));
        GFX_CheckInfo();
        return WTC_SUCCESS;
    }

    void Graphics::SetViewport(int w, int h, int x, int y){
        if(!initialized){
            wt.Error("called Graphics::SetViewport before Graphics::Init");
            return;
        }

        if (w > 0 && h > 0) {
            renderTargetView.Reset();
            swap->ResizeBuffers(0, w, h, DXGI_FORMAT_R8G8B8A8_UNORM, 0);
            CreateTargets();
        }

        D3D11_VIEWPORT vp{};
        vp.Width = static_cast<FLOAT>(w);
        vp.Height = static_cast<FLOAT>(h);
        vp.MinDepth = 0.0f;
        vp.MaxDepth = 1.0f;
        vp.TopLeftX = static_cast<FLOAT>(x);
        vp.TopLeftY = static_cast<FLOAT>(y);
        ctx->RSSetViewports(1, &vp);
    }

    void Graphics::Clear(){
        if (!initialized){
            wt.Warn("called Graphics::GPU_Info before Graphics::Clear");
            return;
        }

        float c[4]{0.4f, 0.4f, 0.4f, 1.0f};
        if(is3D){
            ctx->ClearRenderTargetView(renderTargetView.Get(), c);
            ctx->OMSetRenderTargets(1, renderTargetView.GetAddressOf(), nullptr);
        }

        GFX_CheckInfo();
    }

    void Graphics::Clear(Color color){
        if (!initialized){
            wt.Warn("called Graphics::GPU_Info before Graphics::Clear");
            return;
        }

        float c[4]{color.r, color.g, color.b, color.a};
        if(is3D){
            ctx->ClearRenderTargetView(renderTargetView.Get(), c);
            ctx->OMSetRenderTargets(1, renderTargetView.GetAddressOf(), nullptr);
        }
    }

    WTCode Graphics::GPU_Info(std::string* result){
        if (!initialized){
            *result = "No GPU";
            wt.Warn("called Graphics::GPU_Info before Graphics::Init");
            return WTC_SUCCESS;
        }
        std::stringstream oss;

        ComPtr<IDXGIDevice> dxgiDevice;
        GFXWTC_Check(device->QueryInterface(__uuidof(IDXGIDevice), (void **)&dxgiDevice));
        Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;
        GFXWTC_Check(dxgiDevice->GetAdapter(&adapter));
        DXGI_ADAPTER_DESC desc;
        GFXWTC_Check(adapter->GetDesc(&desc));
        char description[128];
        size_t converted;
        wcstombs_s(&converted, description, sizeof(description), 
                    desc.Description, _TRUNCATE);
        oss << "DirectX GPU:\t" << description << "\n";
        oss << "Video Memory:\t" << desc.DedicatedVideoMemory / (1024 * 1024) << "MB\n";

        D3D_FEATURE_LEVEL cfl = device->GetFeatureLevel();

        std::string fl;
        switch (cfl) {
            case D3D_FEATURE_LEVEL_12_1: fl = "12.1"; break;
            case D3D_FEATURE_LEVEL_12_0: fl = "12.0"; break;
            case D3D_FEATURE_LEVEL_11_1: fl = "11.1"; break;
            case D3D_FEATURE_LEVEL_11_0: fl = "11.0"; break;
            case D3D_FEATURE_LEVEL_10_1: fl = "10.1"; break;
            case D3D_FEATURE_LEVEL_10_0: fl = "10.0"; break;
            case D3D_FEATURE_LEVEL_9_3: fl = "9.3"; break;
            default: fl = "(God Knows...)"; break;
        }

        oss << "Backend:\tDirectX" << fl;

        *result = oss.str();

        return WTC_SUCCESS;
    }
};
#endif