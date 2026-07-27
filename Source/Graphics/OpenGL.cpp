#ifdef _GL
#include "Graphics.h"
#include "../Bindable/ConstantBuffer.h"
#include "../Bindable/Bindable.h"

namespace Pengine{
    Graphics::~Graphics(){
        // SDL_GL_DeleteContext(ctx);
    }

    WT::Code Graphics::Init(){
        GL::LoadExtensions();
        if(!GL::loaded) {
            return WTC_FAIL("we werent able to load OpenGL extensions (glbox)");
        }

        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

        // glDebugMessageCallback(
        //     OpenGLDebugCallback,
        //     nullptr
        // );

        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glLoadIdentity();
        glFrontFace(GL_CW);

        glClearColor(0.4f, 0.4f, 0.4f, 1.0f);

        initialized = true;

        SetViewport();

        wt.Succeed("OpenGL has initalized");

        std::string gpuData;
        GPU_Info(&gpuData);

        wt.Log(gpuData.c_str(), false);
        return WTC_SUCCESS;
    }

    void Graphics::Clear(){
        auto flags = GL_COLOR_BUFFER_BIT;
        if(is3D) flags |= GL_DEPTH_BUFFER_BIT;
        glClear(flags);
    }

    void Graphics::Clear(Color color){
        glClearColor(color.r, color.g, color.b, color.a);
        auto flags = GL_COLOR_BUFFER_BIT;
        if(is3D) flags |= GL_DEPTH_BUFFER_BIT;
        glClear(flags);
    }

    WT::Code Graphics::Present(){
        if(!hasWindow){
            wt.Warn("when youve initialized OpenGL graphics with no window you cant present it by graphics class. so do it yourself my dear.");
            return WT_SUCCESS;
        }
        if(!initialized){
            wt.Warn("called Graphics::Present before Graphics::Init");
            return WT_SUCCESS;
        }
        WTC_CheckLGL();
        return WTC_SUCCESS;
    }

    void Graphics::SetViewport(int w, int h, int x, int y){
        glViewport(x, y, w, h);
    }

    WT::Code Graphics::GPU_Info(std::string* result){
        std::stringstream oss;
        oss << "OpenGL GPU     : " << glGetString(GL_VENDOR) << "\n" 
            << "OpenGL Version : " << glGetString(GL_VERSION) << "\n"
            << "OpenGL Renderer: " << glGetString(GL_RENDERER) << "\n"
            << "OpenGL Shader  : " << glGetString(GL_SHADING_LANGUAGE_VERSION);
        
        *result = oss.str();

        return WTC_SUCCESS;
    }
};
#endif