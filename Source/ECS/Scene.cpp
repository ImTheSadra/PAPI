#include "Scene.h"

namespace Pengine::ECS{
    Scene::Scene(const char* name, int id, bool is3D) 
    : next(0), name(name), id(id), is3D(is3D){
        
    }

    Scene::~Scene(){
        
    }

    Entity Scene::CreateEntity(){
        Entity e;
        if(!freeEntities.empty()){
            e = freeEntities.back();
            freeEntities.pop_back();
        } else {
            e = next++;
        }
        AddComponent<Component::Name>(e, std::make_shared<Component::Name>("No Name"));
        return e;
    }

    void Scene::DestroyEntity(Entity entity){
        for (auto& [type, storage] : storages){
            storage->RemoveEntity(entity);
        }
        freeEntities.push_back(entity);
    }

    template <typename T>
    void Scene::AddComponent(Entity entity, std::shared_ptr<T> component){
        GetStorage<T>()->Add(entity, component);
    }

    template <typename T>
    void Scene::RemoveComponent(Entity entity){
        GetStorage<T>()->Remove(entity);
    }

    template <typename T>
    std::shared_ptr<T> Scene::GetComponent(Entity entity){
        auto storage = GetStorage<T>();
        if (storage && storage->Has(entity)) {
            return storage->Get(entity);
        }
        return nullptr; 
    }


    template <typename T>
    std::shared_ptr<Component::Storage<T>> Scene::GetStorage(){
        std::type_index type = std::type_index(typeid(T));
            
        auto it = storages.find(type);
        if (it == storages.end()) {
            auto newStorage = std::make_shared<Component::Storage<T>>();
            storages[type] = newStorage;
            return newStorage;
        }

        return std::dynamic_pointer_cast<Component::Storage<T>>(it->second);
    }

    template void Scene::AddComponent<Component::Name>(Entity, std::shared_ptr<Component::Name>);
    template void Scene::RemoveComponent<Component::Name>(Entity);
    template std::shared_ptr<Component::Name> Scene::GetComponent<Component::Name>(Entity);
    template std::shared_ptr<Component::Storage<Component::Name>> Scene::GetStorage<Component::Name>();

    template void Scene::AddComponent<Component::Rotate>(Entity, std::shared_ptr<Component::Rotate>);
    template void Scene::RemoveComponent<Component::Rotate>(Entity);
    template std::shared_ptr<Component::Rotate> Scene::GetComponent<Component::Rotate>(Entity);
    template std::shared_ptr<Component::Storage<Component::Rotate>> Scene::GetStorage<Component::Rotate>();

    template void Scene::AddComponent<Component::Transform>(Entity, std::shared_ptr<Component::Transform>);
    template void Scene::RemoveComponent<Component::Transform>(Entity);
    template std::shared_ptr<Component::Transform> Scene::GetComponent<Component::Transform>(Entity);
    template std::shared_ptr<Component::Storage<Component::Transform>> Scene::GetStorage<Component::Transform>();
};