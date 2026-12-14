#pragma once
#include <memory>
#include "Renderer.h"


namespace Pengine::PAPI{
    enum class GPUType {
        Unknown,
        Integrated,
        Discrete,
        Virtual,
        CPU
    };

    struct GPUInfo {
        std::string name;
        std::string vendor;
        std::string driver;

        GPUType type = GPUType::Unknown;

        uint32_t vendorID = 0;
        uint32_t deviceID = 0;

        uint64_t dedicatedVideoMemory = 0;
        uint64_t sharedSystemMemory = 0;
    };

    struct DeviceCapabilities {
        bool geometryShader = false;
        bool tessellationShader = false;
        bool computeShader = false;
        bool multiDrawIndirect = false;
        bool anisotropicFiltering = false;

        uint32_t maxTextureSize = 0;
        uint32_t maxColorAttachments = 0;
        uint32_t maxVertexAttributes = 0;
    };

    struct DeviceDesc{
        
    };

    class IDevice{
    public:
        IDevice() = default;
        virtual ~IDevice() = default;

        virtual WT::Code Init() = 0;

        virtual void Shutdown() = 0;

        virtual GPUInfo GetGPUInfo() const = 0;

        virtual std::unique_ptr<IRenderer> CreateRenderer(NativeWindow window);

        // virtual WT::Code CreateBuffer();
    private:

    };

    #ifdef P_OGL
    class GL_Device : public IDevice{
    public:
        GL_Device();
        ~GL_Device();

        WT::Code Init() override;

        GPUInfo GetGPUInfo() const override;

        std::unique_ptr<IRenderer> CreateRenderer(NativeWindow window) override;
    private:
        WT::WatchTower& tower;
    };
    #endif
};