#pragma once
#include "Bindable.h"
#include "../PUtilities.h"

#ifdef _GL
#include <GL/gl.h>
#include <GL/glu.h>
#ifdef _X11
#include <GL/glx.h>
#endif
#endif
#ifdef _DX
#include <d3dcompiler.h>
#endif

namespace Pengine::Bindable{
    class Shader : public Bindable{
    public:
        Shader(
            std::string v_src, std::string p_src, 
            std::vector<ShaderInput::Attribute> attributes, 
            const char* name, int stride
        );

        #ifdef _DX
        Shader(
            std::string source, 
            std::vector<ShaderInput::Attribute> attributes, 
            const char* name, int stride
        );
        #endif

        #ifdef _GL
        GLuint GetProgram() const {return program;}

        void SetUniformBlockSlot(const char* name, int slot);
        #endif

        void Bind() override;

        const char* GetName() const {return name.c_str();}
        void SetName(const char* _name){this->name = _name;}
    private:
        #ifdef _GL
        GLuint program;
        #endif
        #ifdef _DX
        ComPtr<ID3D11PixelShader> p_shader;
        ComPtr<ID3D11VertexShader> v_shader;
        ComPtr<ID3D11InputLayout> inputLayout;
        #endif

        int stride;

        Pengine::Graphics& gfx;
        WT::WatchTower& wt;
        std::string name;
    };
};