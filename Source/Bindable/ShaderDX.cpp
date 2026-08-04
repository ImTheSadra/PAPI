#ifdef _DX
#include "Shader.h"

namespace Pengine::Bindable{
Shader::Shader(
    std::string v_src, std::string p_src, 
    std::vector<ShaderInput::Attribute> attributes, 
    const char* name, int stride
) : gfx(Pengine::Graphics::GetInstance()), 
    name(name), wt(WT::WatchTower::GetInstance()), 
    stride(stride)
{
    ID3DBlob* error   = nullptr;
    ID3DBlob* vsource = nullptr;
    ID3DBlob* psource = nullptr;

    UINT flags = 0;
    #ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
    #endif

    D3D_SHADER_MACRO macros[] = {
        #ifdef _DEBUG
        {"_DEBUG", "1"},
        #endif
        {nullptr, nullptr}
    };

    auto device = gfx.GetDevice();

    HRESULT hr = D3DCompile(
        v_src.c_str(), v_src.size(),
        nullptr, macros, nullptr,
        "main", "vs_5_0",
        flags, 0, &vsource, &error
    );

    if(FAILED(hr)){
        if(error){
            std::stringstream oss;
            oss << v_src << "\n\n";
            oss << (const char*)error->GetBufferPointer();
            WT_Error(oss.str().c_str());
        }
        else GFX_CheckAll(hr, device);
    }

    GFX_CheckAll(
        device->CreateVertexShader(
            vsource->GetBufferPointer(), vsource->GetBufferSize(),
            nullptr, &v_shader
        ), device
    );

    if(error)error->Release();

    hr = D3DCompile(
        p_src.c_str(), p_src.size(),
        nullptr, macros, nullptr,
        "main", "ps_5_0",
        flags, 0, &psource, &error
    );

    if(FAILED(hr)){
        if(error){
            std::stringstream oss;
            oss << p_src << "\n\n";
            oss << (const char*)error->GetBufferPointer();
            WT_Error(oss.str().c_str());
        }
        else GFX_CheckAll(hr, device);
    }

    GFX_CheckAll(
        device->CreatePixelShader(
            psource->GetBufferPointer(), psource->GetBufferSize(),
            nullptr, &p_shader
        ), device
    );

    std::vector<D3D11_INPUT_ELEMENT_DESC> inputs{};
    inputs.reserve(attributes.size());

    for (auto& attribute : attributes){
        D3D11_INPUT_ELEMENT_DESC element;
        element.SemanticName            = attribute.name.c_str();
        element.SemanticIndex           = attribute.index;
        element.Format                  = attribute.format;
        element.InputSlot               = attribute.slot;
        element.AlignedByteOffset       = D3D11_APPEND_ALIGNED_ELEMENT;
        element.InputSlotClass          = D3D11_INPUT_PER_VERTEX_DATA; // fix it later!!!
        element.InstanceDataStepRate    = 0;

        inputs.push_back(element);
    }

    GFX_CheckAll(device->CreateInputLayout(
        inputs.data(), (UINT)inputs.size(), 
        vsource->GetBufferPointer(),
        vsource->GetBufferSize(),
        &inputLayout
    ), device);

    if(error)error->Release();
    if(vsource)vsource->Release();
    if(psource)psource->Release();
}

Shader::Shader(
    std::string source, 
    std::vector<ShaderInput::Attribute> attributes, 
    const char* name, int stride
) : gfx(Pengine::Graphics::GetInstance()), 
    name(name), wt(WT::WatchTower::GetInstance()),
    stride(stride)
{
    ID3DBlob* error   = nullptr;
    ID3DBlob* vsource = nullptr;
    ID3DBlob* psource = nullptr;

    UINT flags = 0;
    #ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
    #endif

    D3D_SHADER_MACRO macros[] = {
        #ifdef _DEBUG
        {"_DEBUG", "1"},
        #endif
        {nullptr, nullptr}
    };

    auto device = gfx.GetDevice();

    HRESULT hr = D3DCompile(
        source.c_str(), source.size(),
        nullptr, macros, nullptr,
        "vs_main", "vs_5_0",
        flags, 0, &vsource, &error
    );

    if(FAILED(hr)){
        if(error){
            std::stringstream oss;
            oss << source << "\n\n";
            oss << (const char*)error->GetBufferPointer();
            WT_Error(oss.str().c_str());
        }
        else GFX_CheckAll(hr, device);
    }

    GFX_CheckAll(
        device->CreateVertexShader(
            vsource->GetBufferPointer(), vsource->GetBufferSize(),
            nullptr, &v_shader
        ), device
    );

    if(error)error->Release();

    hr = D3DCompile(
        source.c_str(), source.size(),
        nullptr, macros, nullptr,
        "ps_main", "ps_5_0",
        flags, 0, &psource, &error
    );

    if(FAILED(hr)){
        if(error){
            std::stringstream oss;
            oss << source << "\n\n";
            oss << (const char*)error->GetBufferPointer();
            WT_Error(oss.str().c_str());
        }
        else GFX_CheckAll(hr, device);
    }

    GFX_CheckAll(
        device->CreatePixelShader(
            psource->GetBufferPointer(), psource->GetBufferSize(),
            nullptr, &p_shader
        ), device
    );

    std::vector<D3D11_INPUT_ELEMENT_DESC> inputs{};
    inputs.reserve(attributes.size());

    for (auto& attribute : attributes){
        D3D11_INPUT_ELEMENT_DESC element;
        element.SemanticName            = attribute.name.c_str();
        element.SemanticIndex           = attribute.index;
        element.Format                  = attribute.format;
        element.InputSlot               = attribute.slot;
        element.AlignedByteOffset       = D3D11_APPEND_ALIGNED_ELEMENT;
        element.InputSlotClass          = D3D11_INPUT_PER_VERTEX_DATA; // fix it later!!!
        element.InstanceDataStepRate    = 0;

        inputs.push_back(element);
    }

    GFX_CheckAll(device->CreateInputLayout(
        inputs.data(), (UINT)inputs.size(), 
        vsource->GetBufferPointer(),
        vsource->GetBufferSize(),
        &inputLayout
    ), device);

    if(error)error->Release();
    if(vsource)vsource->Release();
    if(psource)psource->Release();
}

void Shader::Bind(){
    if(!v_shader && !p_shader){
        static bool logged = false;
        if(!logged){
            GFX_CheckBD(gfx.GetDevice());
            logged = true;
        }
        return;
    }

    auto ctx = gfx.GetContext();
    
    ctx->VSSetShader(v_shader.Get(), nullptr, 0);
    ctx->PSSetShader(p_shader.Get(), nullptr, 0);
    ctx->IASetInputLayout(inputLayout.Get());
}

};
#endif