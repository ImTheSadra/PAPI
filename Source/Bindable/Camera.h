#pragma once
#include "ConstantBuffer.h"
#include "../Game/Shader/Manager.h"
#include <memory>

namespace Pengine::Bindable{
    class Camera : Bindable{
    public:
        Camera();

        void Bind();

        void SetSize(float w, float h, float x = 0, float y = 0);

        void Move(Vector delta);
        void Move(Position pos);
        void LookAt(Position pos);

        void Set3D(bool _3D){this->is3D = _3D;}
        bool Is3D() const {return is3D;}

        Position GetPosition();

        void UpdateView();
    private:
        std::unique_ptr<ConstantBuffer<CameraData>> buffer;

        bool is3D = true;

        Position position, target;

        ShaderManager& shaderMgr;

        CameraData data;
    };
};