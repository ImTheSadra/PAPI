#pragma once
#include "Bindable.h"
#include "../Utilities.h"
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

        #ifdef _EDITOR
        json ToJson() const {return data;}
        void LoadJson(const json& _data){Build(_data);}
        #endif
    private:
        #ifdef _GL
        GLuint vao, vbo, ebo;
        int stride;
        #endif
        #ifdef _DX
        Graphics& gfx;

        ComPtr<ID3D11Buffer> buffer, indexBuffer = nullptr;
        #endif
        #ifdef _EDITOR
        json data;
        #endif

        WatchTower& wt;
        
        int indicesCount = 0, verticesCount = 0;
        bool hasIndices;

        void Build(std::vector<VertexType> vertices, std::vector<unsigned int> indices = {});
        void Build(const json& data);
    };
};

#include "ModelGL.inl"
#include "ModelDX.inl"