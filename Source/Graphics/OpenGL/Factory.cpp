#ifdef P_OGL
#include <glbox.h>
#include <PAPI/Graphics/Factory.h>

namespace Pengine::PAPI {
    WT::Code GL_Factory::CreateDevice(
        std::unique_ptr<IDevice>& device,
        const DeviceDesc& desc
    ) {
        auto newDevice = std::make_unique<GL_Device>();

        auto result = newDevice->Init();

        if (!result)return result;

        device = std::move(newDevice);

        return WTC_SUCCESS;
    }

    WT::Code GL_Factory::EnumerateAdapters(std::vector<GPUInfo>& adapters){
        GPUInfo info;

        info.name = reinterpret_cast<const char*>(
            glGetString(GL_RENDERER)
        );

        info.vendor = reinterpret_cast<const char*>(
            glGetString(GL_VENDOR)
        );

        info.driver = reinterpret_cast<const char*>(
            glGetString(GL_VERSION)
        );
    }
};
#endif
