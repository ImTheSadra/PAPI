#include "Components.h"
#include <algorithm>
#include <stdexcept>

namespace Pengine::ECS::Component {
    
    template<typename T>
    void Storage<T>::Add(Entity entity, std::shared_ptr<T> component) {
        if (Has(entity)) {
            size_t index = entityToIndex[entity];
            components[index] = component;
        } else {
            entityToIndex[entity] = components.size();
            entities.push_back(entity);
            components.push_back(component);
        }
    }
    
    template<typename T>
    std::shared_ptr<T> Storage<T>::Get(Entity entity) {
        if (!Has(entity)) {
            return nullptr;
        }
        size_t index = entityToIndex[entity];
        return components[index];
    }
    
    template<typename T>
    void Storage<T>::Remove(Entity entity) {
        if (!Has(entity)) {
            return;
        }
        
        size_t indexToRemove = entityToIndex[entity];
        size_t lastIndex = components.size() - 1;
        
        if (indexToRemove != lastIndex) {
            Entity lastEntity = entities[lastIndex];
            
            components[indexToRemove] = std::move(components[lastIndex]);
            entities[indexToRemove] = lastEntity;
            
            entityToIndex[lastEntity] = indexToRemove;
        }
        
        components.pop_back();
        entities.pop_back();
        entityToIndex.erase(entity);
    }
    
    template<typename T>
    bool Storage<T>::Has(Entity entity) {
        return entityToIndex.find(entity) != entityToIndex.end();
    }
    
    template<typename T>
    void Storage<T>::RemoveEntity(Entity entity) {
        Remove(entity);
    }
    
    template<typename T>
    std::shared_ptr<T> Storage<T>::begin() {
        return components.empty() ? nullptr : components[0];
    }
    
    template<typename T>
    std::shared_ptr<T> Storage<T>::end() {
        return components.empty() ? nullptr : components.back();
    }
    
    template class Storage<Name>;
    template class Storage<Transform>;
    template class Storage<Rotate>;
}