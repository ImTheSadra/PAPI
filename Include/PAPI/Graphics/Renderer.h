#pragma once
#include "../Core/Window.h"
#include <WatchTower.h>

#ifdef P_X11
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#ifdef P_OGL
#include <GL/glx.h>
#endif
#endif

#ifdef P_OGL
#include <glbox.h>
#endif

namespace Pengine::PAPI{
    class IRenderer {
    public:
        IRenderer(){};
        ~IRenderer(){};

        virtual WT::Code Init(NativeWindow window) = 0;
        
        virtual WT::Code Clear() = 0;
        virtual WT::Code Present() = 0;
    private:

    };

    #ifdef P_OGL
    class GL_Renderer : public IRenderer{
    public:
        GL_Renderer();
        ~GL_Renderer();

        WT::Code Init(NativeWindow window) override;
        WT::Code Clear() override;
        WT::Code Present() override;
    private:
        WT::WatchTower tower;

        GLXContext context;

        #ifdef P_X11
        Display* display;
        ::Window xwin;
        #endif
    };
    #endif
};