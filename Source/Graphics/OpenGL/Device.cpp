#ifdef P_OGL
#include <PAPI/Graphics/Device.h>

namespace Pengine::PAPI{
    GL_Device::GL_Device(GPUInfo adapter): 
        tower(WT::WatchTower::Get("GL_Device")),
        IDevice(adapter), gpu(adapter)
    {}

    GL_Device::~GL_Device(){

    }

    WT::Code GL_Device::Init(){
        //OpenGL has no device. its just to keep the structure of vulkan and directx
        return WTC_SUCCESS;
    }

    void GL_Device::Shutdown(){

    }

    WT::Code GL_Device::CreateRenderer(NativeWindow window, std::unique_ptr<IRenderer>& renderer){
        renderer = std::move(std::make_unique<GL_Renderer>());

        return renderer->Init(window);
    }

    GPUInfo GL_Device::GetGPUInfo() const {return gpu;}
};

#endif