#pragma once

#include <cmath>
#include <ostream>
#ifdef _EDITOR
#include <nlohmann/json.hpp>

using json = nlohmann::json;
#endif
#ifdef _GL
#include <glbox.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#endif

#ifdef _DX
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <DirectXMath.h>
#endif

namespace Pengine {
    struct Color {
        float r = 0.0f, g = 0.0f, b = 0.0f, a = 1.0f;
        Color() = default;
        Color(float r, float g, float b, float a = 1.0f)
            : r(r), g(g), b(b), a(a) {}

        Color operator*(const Color& other){
            return Color(r * other.r, g * other.g, b * other.b, a * other.a);
        }

        #ifdef _EDITOR
        // Color(ImVec4 input)
        //     : r(input.x), g(input.y), b(input.z), a(input.w){}

        // ImVec4 GetImGuiVec(){return ImVec4(r,g,b,a);}
        #endif
    };

    struct Vector {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

        Vector() = default;
        Vector(float x, float y, float z = 0.0f) : x(x), y(y), z(z) {}

        Vector operator+(const Vector& other) const {
            return Vector(x + other.x, y + other.y, z + other.z);
        }

        Vector operator-(const Vector& other) const {
            return Vector(x - other.x, y - other.y, z - other.z);
        }

        Vector operator*(float scalar) const {
            return Vector(x * scalar, y * scalar, z * scalar);
        }

        Vector& operator+=(const Vector& other) {
            x += other.x; y += other.y; z += other.z;
            return *this;
        }

        float Length() const {
            return std::sqrt(x * x + y * y + z * z);
        }

        float LengthSquared() const {
            return x * x + y * y + z * z;
        }

        Vector Normalized() const {
            float len = Length();
            if (len > 0.0001f) {
                return Vector(x / len, y / len, z / len);
            }
            return Vector(0, 0, 0);
        }

        float Dot(const Vector& other) const {
            return x * other.x + y * other.y + z * other.z;
        }

        Vector Cross(const Vector& other) const {
            return Vector(
                y * other.z - z * other.y,
                z * other.x - x * other.z,
                x * other.y - y * other.x
            );
        }

        #ifdef _DX
        DirectX::XMFLOAT3 ShaderValue() const {
            return DirectX::XMFLOAT3(x, y, z);
        }
        
        DirectX::XMVECTOR ToXMVector() const {
            return DirectX::XMVectorSet(x, y, z, 0.0f);
        }
        #endif

        #ifdef _GL
        glm::vec3 ShaderValue() const {
            return glm::vec3(x, y, -z);
        }
        
        glm::vec3 ToGLM() const {
            return glm::vec3(x, y, -z);
        }
        #endif
    };

    struct Position {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

        Position() = default;
        Position(float x, float y, float z = 0.0f) : x(x), y(y), z(z) {}
        
        Position(const Vector& v) : x(v.x), y(v.y), z(v.z) {}
        
        float DistanceTo(const Position& other) const {
            float dx = x - other.x;
            float dy = y - other.y;
            float dz = z - other.z;
            return std::sqrt(dx * dx + dy * dy + dz * dz);
        }

        Vector DirectionTo(const Position& other) const {
            Vector delta(other.x - x, other.y - y, other.z - z);
            return delta.Normalized();
        }

        Position& MoveTowards(const Position& target, float maxDistanceDelta) {
            Vector delta(target.x - x, target.y - y, target.z - z);
            float distance = delta.Length();
            if (distance <= maxDistanceDelta) {
                x = target.x; y = target.y; z = target.z;
            } else {
                Vector dir = delta * (1.0f / distance);
                x += dir.x * maxDistanceDelta;
                y += dir.y * maxDistanceDelta;
                z += dir.z * maxDistanceDelta;
            }
            return *this;
        }

        Position operator+(const Vector& offset) const {
            return Position(x + offset.x, y + offset.y, z + offset.z);
        }

        Position& operator+=(const Vector& offset) {
            x += offset.x; y += offset.y; z += offset.z;
            return *this;
        }

        Vector operator-(const Position& other) const {
            return Vector(x - other.x, y - other.y, z - other.z);
        }

        #ifdef _DX
        DirectX::XMFLOAT3 ShaderValue() const {
            return DirectX::XMFLOAT3(x, y, z);
        }
        
        DirectX::XMVECTOR ToXMVector() const {
            return DirectX::XMVectorSet(x, y, z, 1.0f);
        }
        #endif

        #ifdef _GL
        glm::vec3 ShaderValue() const {
            return glm::vec3(x, y, -z);
        }
        
        glm::vec3 ToGLM() const {
            return glm::vec3(x, y, -z);
        }
        #endif
    };

    inline Vector operator*(float scalar, const Vector& vec) {
        return vec * scalar;
    }

    inline std::ostream& operator<<(std::ostream& os, const Vector& v) {
        os << "(" << v.x << ", " << v.y << ", " << v.z << ")";
        return os;
    }

    inline std::ostream& operator<<(std::ostream& os, const Position& p) {
        os << "[" << p.x << ", " << p.y << ", " << p.z << "]";
        return os;
    }



    struct Vertex3D{
        float   position[3];
        float   texCoord[2];
        float   normals[3];
    };

    struct Vertex2D{
        float   position[2];
        float   texCoord[2];
        float   normals[2];
    };

    namespace ShaderInput{
        struct Attribute{
            int slot;
            #ifdef _DX
            std::string name;
            int index;
            DXGI_FORMAT format;
            bool perVertex = true;
            int offset;
            #endif

            #ifdef _GL
            int count;
            GLenum type;
            void* offset;
            #endif
        };

        struct P3{
            float position[3];
            
            P3() : position{0, 0, 0} {}
            P3(float x, float y, float z) : position{x, y, z} {}
            
            static std::vector<Attribute> GetAttributes() {
                #ifdef _GL
                return {
                    {0, 3, GL_FLOAT, offsetof(P3, position)}
                };
                #endif
                #ifdef _DX
                return {
                    {0, "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, true, offsetof(P3, position)}
                };
                #endif
            }

            #ifdef _EDITOR
            json ToJson(){
                json data;
                data["posx"] = position[0];
                data["posy"] = position[1];
                data["posz"] = position[2];
                return data;
            }
            void LoadJson(json data){
                position[0] = data["posx"];
                position[1] = data["posy"];
                position[2] = data["posz"];
            }
            #endif
        };
    };

    struct CameraData{
        #ifdef _DX
        DirectX::XMMATRIX projection, view;
        #endif
        #ifdef _GL
        glm::mat4 projection, view;
        #endif
    };

    struct ObjectBuffer{
        #ifdef _DX
        DirectX::XMMATRIX translation = DirectX::XMMatrixIdentity();
        #endif
        #ifdef _GL
        glm::mat4 translation = glm::identity<glm::mat4>();
        #endif
    };

    struct Material{
        float r = 0.5f,g=0.5f,b=0.5f,a=1.0f;

        Material(){}
        Material(float r, float g, float b, float a)
            : r(r), g(g), b(b), a(a) {

        }

        #ifdef _EDITOR
        json ToJson(){
            json data;
            data["color"] = json::array({r,g,b,a});
            return data;
        }

        Material(json data){
            auto arr = data.value("color", json::array({0.5f, 0.5f, 0.5f, 1.0f}));
            r = arr[0]; g = arr[1]; b = arr[2]; a = arr[3];
        }

        // ImVec4 GetImGuiVec(){return ImVec4(r,g,b,a);}
        // void SetByImVec(ImVec4 input){
        //     r = input.x; g = input.y; b = input.z; a = input.w;
        // }
        #endif
    };

    #ifdef _EDITOR
    struct EditorSettings{
        bool WindowTerminal = false;
        bool WindowSceneEditor = false;
        bool WindowComponentEditor = false;
        bool WindowEntityEditor = false;
        bool WindowMaterials = false;
        
        bool TerminalErrors = true;
        bool TerminalLogs = true;
        bool TerminalWarnings = true;
        bool TerminalSucceeds = true;

        //themes : 
        // - red_yellow
        // - yellow_blue
        // - blue_red
        // - pink_yellow
        // - purple_yellow
        // - green_yellow
        // - blue_golden
        std::string theme = "blue_golden";
        bool lightTheme = false;

        std::string lastProjectPath = "";
    };
    #endif
}