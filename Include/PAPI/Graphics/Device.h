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
        GPUInfo adapter;
    };

    class IDevice{
    public:
        IDevice(GPUInfo adapter){};
        virtual ~IDevice() = default;

        virtual WT::Code Init() = 0;

        virtual void Shutdown() = 0;

        virtual GPUInfo GetGPUInfo() const = 0;

        virtual WT::Code CreateRenderer(NativeWindow window, std::unique_ptr<IRenderer>& renderer) = 0;

        // virtual WT::Code CreateBuffer();
    private:

    };

    #ifdef P_OGL
    class GL_Device : public IDevice{
    public:
        GL_Device(GPUInfo adapter);
        ~GL_Device();

        WT::Code Init() override;

        GPUInfo GetGPUInfo() const override;

        WT::Code CreateRenderer(NativeWindow window, std::unique_ptr<IRenderer>& renderer) override;

        void Shutdown() override;
    private:
        WT::WatchTower& tower;
    
        GPUInfo gpu;
    };
    #endif
};