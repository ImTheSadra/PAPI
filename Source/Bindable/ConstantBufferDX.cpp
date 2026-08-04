#ifdef _DX
#include "ConstantBuffer.h"

namespace Pengine::Bindable{
    template<typename Data>
    ConstantBuffer<Data>::ConstantBuffer(int slot, Type type) : type(type), gfx(Graphics::GetInstance()), slot(slot)
    {
        auto device = gfx.GetDevice();

        D3D11_BUFFER_DESC bufferDesc = {};
        bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
        bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        bufferDesc.ByteWidth = sizeof(Data);
        bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

        GFX_CheckAll(device->CreateBuffer(&bufferDesc, nullptr, buffer.GetAddressOf()), device);

        Update(Data());
    }

    template<typename Data>
    ConstantBuffer<Data>::~ConstantBuffer(){

    }

    template<typename Data>
    void ConstantBuffer<Data>::Bind(){
        auto ctx = gfx.GetContext();

        if(type == Type::Vertex){
            ctx->VSSetConstantBuffers(slot, 1, buffer.GetAddressOf());  
        } else if(type == Type::Pixel){   
            ctx->PSSetConstantBuffers(slot, 1, buffer.GetAddressOf()); 
        }
    }

    template<typename Data>
    WT::Code ConstantBuffer<Data>::Update(const Data& _data){
        auto ctx = gfx.GetContext();
        auto device = gfx.GetDevice();

        D3D11_MAPPED_SUBRESOURCE mappedResource;
        GFXWTC_CheckAll(ctx->Map(buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource), device);
        memcpy(mappedResource.pData, &_data, sizeof(_data));
        ctx->Unmap(buffer.Get(), 0);
        return WTC_SUCCESS;
    }

    template class ConstantBuffer<Material>;
    template class ConstantBuffer<CameraData>;
};
#endif