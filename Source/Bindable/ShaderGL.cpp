#ifdef _GL
#include "Shader.h"

#include <GL/gl.h>
#include <GL/glu.h>

namespace Pengine::Bindable{
    Shader::Shader(
        std::string v_src, std::string p_src, 
        std::vector<ShaderInput::Attribute> attributes, 
        const char* name, int stride
    ) : name(name), gfx(Pengine::Graphics::GetInstance()), 
        wt(WT::WatchTower::GetInstance()), stride(stride)
    {
        if(!GL::loaded){
            WT_Error("you are using a graphical thing when OpenGL is not loaded yet");
        }
        GLuint vt = GL::CreateShader(GL_VERTEX_SHADER);
        const char* v_source = v_src.c_str();
        GL::ShaderSource(vt, 1, &v_source, nullptr);
        GL::CompileShader(vt);

        GLint success;
        GL::GetShaderiv(vt, GL_COMPILE_STATUS, &success);
        if(!success){
            char info[512];
            GL::GetShaderInfoLog(vt, 512, nullptr, info);
            WT_Error_Message(info);
        }

        GLuint px = GL::CreateShader(GL_FRAGMENT_SHADER);
        const char* p_source = p_src.c_str();
        GL::ShaderSource(px, 1, &p_source, nullptr);
        GL::CompileShader(px);

        GL::GetShaderiv(px, GL_COMPILE_STATUS, &success);
        if(!success){
            char info[512];
            GL::GetShaderInfoLog(px, 512, nullptr, info);
            WT_Error_Message(info);
        }

        program = GL::CreateProgram();
        GL::AttachShader(program, vt);
        GL::AttachShader(program, px);
        GL::LinkProgram(program);

        GL::GetProgramiv(program, GL_LINK_STATUS, &success);
        if(!success){
            char info[512];
            GL::GetProgramInfoLog(program, 512, nullptr, info);
            WT_Error_Message(info);
        }
        GL::DeleteShader(vt);
        GL::DeleteShader(px);

        WT_CheckLGL();
    }

    void Shader::Bind(){
        if(!program){
            static bool logged = false;
            if(!logged){
                WT_CheckLGL(); logged = true;
            }
            return;
        }
        GL::UseProgram(program);
    }

    void Shader::SetUniformBlockSlot(const char* name, int slot){
        if(!program){
            WT_CheckLGL();
        }

        GLuint block = GL::GetUniformBlockIndex(program, name);

        if(block == GL_INVALID_INDEX)WT_Error("you are using an invalid uniform block name");

        GL::UniformBlockBinding(program, block, slot);
    }
};
#endif