#pragma once

namespace Pengine::PAPI {
    enum WindowSystem {
        Unknown, 
        #ifdef _WIN32
        win32
        #else
        X11, wayland
        #endif
    };

    struct NativeWindow {
        WindowSystem system = WindowSystem::Unknown;

        union {
            #ifdef _WIN32
            struct {
                void* hwnd;
                void* instance;
            } win32;
            #else
            #ifdef P_X11
            struct {
                void* display;
                unsigned long window;
            } x11;
            #endif

            #ifdef P_WAYLAND
            struct {
                void* display;
                void* surface;
            } wayland;
            #endif
            #endif
        };
    };
};