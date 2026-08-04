#ifdef _GL
#include "ConstantBuffer.h"

namespace Pengine::Bindable{
    template<typename Data>
    ConstantBuffer<Data>::ConstantBuffer(int slot, Type type) : type(type), slot(slot)
    {
        GL::GenBuffers(1, &buffer);
        if(buffer == 0){
            WT_Error("Failed to generate constant buffer");
            return;
        }

        GL::BindBuffer(GL_UNIFORM_BUFFER, buffer);
        GL::BufferData(GL_UNIFORM_BUFFER, sizeof(Data), nullptr, GL_DYNAMIC_DRAW);
        GL::BindBufferBase(GL_UNIFORM_BUFFER, slot, buffer);

        WT_CheckWTC(Update(Data()));

        // WT_CheckLGL(); fix warning for terminate problem
    }

    template<typename Data>
    ConstantBuffer<Data>::~ConstantBuffer(){
        GL::DeleteBuffers(1, &buffer);
        WT_CheckLGL();
    }

    template<typename Data>
    void ConstantBuffer<Data>::Bind(){
        if(buffer == 0){
            WT_Error("binding a constant buffer which is not initialized");
        }
        GL::BindBufferBase(GL_UNIFORM_BUFFER, slot, buffer);
    }

    template<typename Data>
    WT::Code ConstantBuffer<Data>::Update(const Data& data){
        if(buffer == 0){
            return WTC_FAIL_MSG("binding a constant buffer which is not initialized");
        }
        GL::BindBuffer(GL_UNIFORM_BUFFER, buffer);
        GL::BufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(Data), &data);

        #ifdef _DEBUG
        WTC_CheckLGL();
        #endif
        return WT_SUCCESS;
    }

    template class ConstantBuffer<Material>;
    template class ConstantBuffer<CameraData>;
};
#endif