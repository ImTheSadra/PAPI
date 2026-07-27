#pragma once
#include "ECS.h"
#include <vector>
#include <unordered_map>
#include <memory>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace Pengine::ECS::Component{
    struct Component {
        virtual const char* GetType(){
            return typeid(this).name();
        }

        static const char* GetName(){
            return "Default Type";
        }

        #ifdef _EDITOR
        virtual json GetData(){
            json j;
            j["type"] = GetType();
            return j;
        }
        #else

        #endif
    };

    struct Name : public Component {
        static const char* GetName(){
            return "Name";
        }
        std::string data;
        Name(const char* name) : data(name){}
        Name(std::string name) : data(name){}
    };

    struct Transform : public Component{
        static const char* GetName(){
            return "Transform";
        }
        Transform(float x, float y, float z)
            : xyz(x,y,z){}
        float xyz[3];
    };

    struct Rotate : public Component{
        static const char* GetName(){
            return "Rotation";
        }
        Rotate(float x, float y, float z)
            : xyz(x,y,z) {}
        float xyz[3];
    };

    struct Mesh : public Component {
        static const char* GetName(){
            return "Mesh";
        }
    };

    //Storage
    struct IStorage {
        virtual ~IStorage() = default;
        virtual void RemoveEntity(Entity entity) = 0;
        virtual bool Has(Entity entity) {return false;}
        virtual const char* GetName(){return "nullptr";}
        #ifdef _EDITOR
        virtual void DrawUI(Entity entity) = 0;
        #endif
    };

    template<typename T>
    class Storage : public IStorage{
    private:
        std::vector<std::shared_ptr<T>>     components;
        std::vector<Entity>                 entities;
        std::unordered_map<Entity, size_t>  entityToIndex;
    public:
        void Add(Entity entity, std::shared_ptr<T> component);
        std::shared_ptr<T> Get(Entity entity);
        void Remove(Entity entity);
        bool Has(Entity entity);
        void RemoveEntity(Entity entity) override;

        const char* GetName() override {return T::GetName();}

        std::shared_ptr<T> begin();
        std::shared_ptr<T> end();

        #ifdef _EDITOR
        void DrawUI(Entity entity) override {};
        #else

        #endif
    };
};