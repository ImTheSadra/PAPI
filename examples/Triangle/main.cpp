#include <iostream>
#include <SDL3/SDL.h>
#include <PAPI/PAPI.h>

SDL_Window* window;
bool running = true;
Pengine::PAPI::GL_Factory factory;
std::unique_ptr<Pengine::PAPI::IDevice> device;
std::unique_ptr<Pengine::PAPI::IRenderer> renderer;

void CreateWindow(){
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "x11");

    if(!SDL_Init(SDL_INIT_VIDEO)){
        std::cout << "[!]" << SDL_GetError() << std::endl;
        return;
    }

    window = SDL_CreateWindow("PAPI - Triangle test", 700, 700, SDL_WINDOW_RESIZABLE);
    if(!window)std::cout << SDL_GetError() << std::endl;

    SDL_ShowWindow(window);
    SDL_RaiseWindow(window);
}

void GameSetup(){
    std::vector<Pengine::PAPI::GPUInfo> adapters;
    factory.EnumerateAdapters(adapters);
    factory.CreateDevice(device, {adapters.at(0)});


    auto props = SDL_GetWindowProperties(window);

    Pengine::PAPI::NativeWindow win{};

    win.system = Pengine::PAPI::WindowSystem::X11;
    win.x11.display = SDL_GetPointerProperty(
        props,
        SDL_PROP_WINDOW_X11_DISPLAY_POINTER,
        nullptr
    );

    win.x11.window = SDL_GetNumberProperty(
        props,
        SDL_PROP_WINDOW_X11_WINDOW_NUMBER,
        0
    );

    device->CreateRenderer(win, renderer);
}

void GameDraw(){
    
}

int main(){
    CreateWindow();

    if(!window)return 1;

    SDL_Event event;
    while (running){
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT)running = false;
        }

        renderer->Clear();

        renderer->Present();
    }

    return 0;
}
