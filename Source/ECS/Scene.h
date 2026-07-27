#pragma once
#include <vector>
#include <memory>
#include <typeindex>
#include <typeinfo>
#include "ECS.h"
#include "Components.h"
#ifdef _EDITOR
#include <imgui.h>
#endif

namespace Pengine::ECS{
    class Scene{
    public:
        Scene(const char* name, int id, bool is3D = true);
        ~Scene();

        void SetName(const char* newName){name = newName;}
        std::string GetName() {return name;}

        int GetID() const {return id;}

        Entity CreateEntity();
        void DestroyEntity(Entity entity);

        template <typename T>
        void AddComponent(Entity entity, std::shared_ptr<T> component);

        template <typename T>
        void RemoveComponent(Entity entity);

        template <typename T>
        std::shared_ptr<T> GetComponent(Entity entity);

        bool IsAlive(Entity entity){
            return entity < next && !IsDead(entity);
        }

        bool IsDead(Entity entity){
            return std::find(freeEntities.begin(), freeEntities.end(), entity) != freeEntities.end();
        }

        size_t CountEntities() const {
            return (size_t)(next - freeEntities.size());
        }

        #ifdef _EDITOR
        void DrawUI(Entity& SelectedEntity);
        void DrawComponentsUI(Entity selected);
        #endif

        bool Is3D() {return is3D;}
    private:
        Entity next = 0;
        std::vector<Entity> freeEntities{};

        std::unordered_map<std::type_index, std::shared_ptr<Component::IStorage>> storages;

        template <typename T>
        std::shared_ptr<Component::Storage<T>> GetStorage();

        std::string name;
        int id;
        
        bool is3D = true;
    };
};