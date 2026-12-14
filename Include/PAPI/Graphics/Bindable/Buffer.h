#pragma once
#include "Bindable.h"
#include <WatchTower.h>

namespace Pengine::PAPI{
    enum class BufferUsage{
        IndexBuffer, VertexBuffer
    };
    
    class Buffer : public IBindable {
    public:
        Buffer(BufferUsage usage);
        ~Buffer();

        void Update(
            const void* data,
            size_t size,
            size_t offset
        );

        void Bind() override;
    private:
        WT::WatchTower& tower;
    
        BufferUsage usage;
    };
};