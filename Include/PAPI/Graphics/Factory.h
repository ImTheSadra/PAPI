
#pragma once

#include "Device.h"

namespace Pengine::PAPI {

    class IFactory {
    public:
        virtual ~IFactory() = default;

        virtual WT::Code CreateDevice(
            std::unique_ptr<IDevice>& device,
            const DeviceDesc& desc
        ) = 0;

        virtual WT::Code EnumerateAdapters(
            std::vector<GPUInfo>& adapters
        ) = 0;
    };

    #ifdef P_OGL
    class GL_Factory : public IFactory {
    public:
        WT::Code CreateDevice(
            std::unique_ptr<IDevice>& device,
            const DeviceDesc& desc
        ) override;

        WT::Code EnumerateAdapters(
            std::vector<GPUInfo>& adapters
        ) override; // you should know that opengl wont list them. youll just have one of them
    };
    #endif

}
