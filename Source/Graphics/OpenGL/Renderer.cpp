#ifdef P_OGL
#include <PAPI/Graphics/Renderer.h>
#ifdef P_X11
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <GL/glx.h>
#endif
#include <glbox.h>

namespace Pengine::PAPI{
    GL_Renderer::GL_Renderer()
    : tower(WT::WatchTower::Get("GL_Renderer")) {}

    GL_Renderer::~GL_Renderer(){

    }

    WT::Code GL_Renderer::Init(NativeWindow window){
        #ifdef _WIN32
        if(window.system == win32){
            
        }
        #else
        #ifdef P_X11
        if(window.system == X11){
            display = (Display*)window.x11.display;
            xwin = (::Window)window.x11.window;

            XWindowAttributes info;
            if(!XGetWindowAttributes(display, xwin, &info)){
                return WTC_FAIL_MSG("cant get the X11 window Attributes");
            }

            XVisualInfo visualTemplate {};
            visualTemplate.visualid = XVisualIDFromVisual(info.visual);
            int count = 0;

            XVisualInfo* visual = XGetVisualInfo(
                display, 
                VisualIDMask,
                &visualTemplate,
                &count
            );

            if (!visual || count == 0)return WTC_FAIL_MSG("cant get visual info from x11 window");

            context = glXCreateContext(
                display, visual, nullptr, True
            );

            XFree(visual);

            if(!context)return WTC_FAIL_MSG("cant create opengl context on x11 window");

            if (!glXMakeCurrent(display, xwin, context))
            {
                glXDestroyContext(display, context);
                return WTC_FAIL_MSG("could not initialize opengl on x11 window");
            }
        }
        #endif
        #ifdef P_WAYLAND
        if(window.system == wayland){

        }
        #endif
        #endif

        glClearColor(0.23f, 0.2f, 0.2f, 1.0f);

        GL::LoadExtensions();
        if(!GL::loaded){
            return WTC_FAIL_MSG("Could not init GLBox");
        }

        tower.Succeed("Renderer initialized");
        return WTC_SUCCESS;
    }

    WT::Code GL_Renderer::Clear(){
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        return WTC_SUCCESS;
    }

    WT::Code GL_Renderer::Present(){
        #ifdef WIN32

        #else
        #ifdef P_X11
        glXSwapBuffers(display, xwin);
        return WTC_SUCCESS;
        #endif
        
        #endif
    }
};
#endif