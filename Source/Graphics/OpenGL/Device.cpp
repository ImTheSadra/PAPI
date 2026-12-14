#ifdef P_OGL
#include <PAPI/Graphics/Device.h>

namespace Pengine::PAPI{
    GL_Device::GL_Device()
        : tower(WT::WatchTower::Get("GL_Device")){}

    GL_Device::~GL_Device(){

    }

    WT::Code GL_Device::Init(){
        //OpenGL has no device. its just to keep the structure of vulkan and directx
        return WTC_SUCCESS;
    }
};

#endif