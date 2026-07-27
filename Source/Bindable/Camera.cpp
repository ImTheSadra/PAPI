#include "Camera.h"

namespace Pengine::Bindable{
    Camera::Camera()
    :   shaderMgr(ShaderManager::GetInstance()),
        position(Position(0.5f, 0.5, -3.0f)),
        target(Position(0.0f, 0.0f, 0.0f))
    {
        #ifdef _GL
        int slot = 1;
        #endif
        #ifdef _DX
        int slot = 0;
        #endif

        buffer = std::make_unique<ConstantBuffer<CameraData>>(
            slot, ConstantBuffer<CameraData>::Type::Vertex
        );

        UpdateView();
    }

    void Camera::SetSize(float w, float h, float x, float y){
        #ifdef _DX
        auto matrix = DirectX::XMMatrixIdentity();
        #endif
        #ifdef _GL
        auto matrix = glm::identity<glm::mat4>();
        #endif
        if(is3D){
            #ifdef _DX
            matrix = DirectX::XMMatrixPerspectiveFovLH(
                DirectX::XMConvertToRadians(45.0f),
                w/h, 0.01f, 100.0f
            );
            #endif
            #ifdef _GL
            matrix = glm::perspective(
                glm::radians(45.0f), w/h,
                0.01f, 100.0f
            );
            #endif
        } else {
            #ifdef _DX
            matrix = DirectX::XMMatrixOrthographicOffCenterLH(
                x, x+w, y+h, y,
                0.01f, 100.0f
            );
            #endif
            #ifdef _GL
            matrix = glm::ortho(
                x, x+w, y, y+h,
                0.01f, 100.0f
            );
            #endif
        }

        data.projection = matrix;

        buffer->Update(data);
    }

    void Camera::Bind(){
        buffer->Bind();
    }

    void Camera::Move(Vector delta){
        position += delta;
    }

    void Camera::Move(Position pos){
        position = pos;
    }

    Position Camera::GetPosition(){
        return position;
    }

    void Camera::LookAt(Position pos){
        target = pos;
    }

    void Camera::UpdateView(){
        #ifdef _GL
        glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

        glm::vec3 pos = position.ToGLM();
        glm::vec3 to = target.ToGLM();
        if(is3D){
            to.x = 0.0f;
            pos.x = 0.0f;
        }
        data.view = glm::lookAt(pos, to, up);
        #endif
        #ifdef _DX
        auto up = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
        auto pos = position.ToXMVector();
        auto to = target.ToXMVector();

        data.view = DirectX::XMMatrixLookAtLH(pos, to, up);
        #endif

        buffer->Update(data);
    }
};