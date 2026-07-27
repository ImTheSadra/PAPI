#pragma once
#include "Bindable.h"
#include <memory>
#include "../PUtilities.h"

namespace Pengine::Bindable{
    template<typename Data>
    class ConstantBuffer : public Bindable{
    public:
        enum Type{
            Pixel, Vertex
        };
        ConstantBuffer(int slot, Type = Vertex);
        ~ConstantBuffer();

        Data& GetData() {return data;}
        void SetName(const char* _name){this->name = _name;}
        const char* GetName(){return name.c_str();}

        WT::Code Update(const Data& data);
        void Bind() override;
    private:
        Data data;
        Type type;
        std::string name;
        int slot;
        #ifdef _GL
        GLuint buffer;
        #endif
        #ifdef _DX
        ComPtr<ID3D11Buffer> buffer;

        Graphics& gfx;
        #endif
    };
};