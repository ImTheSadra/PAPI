#pragma once
#include "Bindable.h"
#include "../PUtilities.h"
#include <WatchTower.h>
#include <vector>
#ifdef _EDITOR

#endif

namespace Pengine::Bindable{
    template<typename VertexType>
    class Model : public Bindable{
    public:
        Model(std::vector<VertexType> vertices, std::vector<unsigned int> indices = {});
        Model();
        ~Model();

        void Render();

        void Bind() override;
    private:
        #ifdef _GL
        GLuint vao, vbo, ebo;
        int stride;
        #endif
        #ifdef _DX
        Graphics& gfx;

        ComPtr<ID3D11Buffer> buffer, indexBuffer = nullptr;
        #endif

        WT::WatchTower& wt;
        
        int indicesCount = 0, verticesCount = 0;
        bool hasIndices;

        void Build(std::vector<VertexType> vertices, std::vector<unsigned int> indices = {});
    };
};

#include "ModelGL.inl"
#include "ModelDX.inl"