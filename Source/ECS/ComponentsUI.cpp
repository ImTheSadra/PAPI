#ifdef _EDITOR

#include "Scene.h"

namespace Pengine::ECS::Component{
    template<>
    void Storage<Transform>::DrawUI(Entity entity){
        auto component = this->Get(entity);
        ImGui::DragFloat3("Position", component->xyz, 0.1f, -600.0f, 600.0f);
    }

    template<>
    void Storage<Name>::DrawUI(Entity entity){
        auto component = this->Get(entity);
        
        char buffer[256];
        
        strncpy(buffer, component->data.c_str(), sizeof(buffer));
        buffer[sizeof(buffer) - 1] = '\0'; 
        
        if(ImGui::InputText("", buffer, sizeof(buffer))){
            component->data = buffer;
        }
    }

    template<>
    void Storage<Rotate>::DrawUI(Entity entity){
        auto component = this->Get(entity);
        ImGui::DragFloat3("Rotation", component->xyz, 0.1f, -600.0f, 600.0f);
    }

    template class Storage<Name>;
    template class Storage<Transform>;
    template class Storage<Rotate>;
};

#endif
