#ifdef _EDITOR
#include "Scene.h"
#include <imgui.h>

namespace Pengine::ECS{
    void Scene::DrawUI(Entity& SelectedEntity) {
        ImGui::Begin("Entities", nullptr, ImGuiWindowFlags_NoCollapse);
        
        // Toolbar
        if (ImGui::Button("+")) {
            Entity newEntity = CreateEntity();
            SelectedEntity = newEntity;
        }
        ImGui::SameLine();
        
        if (ImGui::Button("-")) {
            if (SelectedEntity != INVALID_ENTITY && IsAlive(SelectedEntity)) {
                DestroyEntity(SelectedEntity);
                SelectedEntity = INVALID_ENTITY;
            }
        }
        ImGui::SameLine();
        
        ImGui::SameLine();
        ImGui::TextDisabled("(%zu)", CountEntities());
        
        ImGui::Separator();
        
        ImGui::BeginChild("EntitiesScrollArea", ImVec2(0, 0), true);
        
        for (Entity i = 0; i < next; i++) {
            if (IsDead(i)) continue;
            
            std::string entityName = GetComponent<Component::Name>(i)->data;
            
            ImGui::PushID(static_cast<int>(i));
            
            bool selected = (i == SelectedEntity);

            if (ImGui::Selectable(entityName.c_str(), selected, ImGuiSelectableFlags_AllowDoubleClick)) {
                SelectedEntity = i;
            }
            
            if (ImGui::BeginPopupContextItem()) {
                SelectedEntity = i;
                ImGui::EndPopup();
            }
            
            ImGui::PopID();
        }
        
        ImGui::EndChild();
        ImGui::End();
    }

    void Scene::DrawComponentsUI(Entity selected){
        if(IsDead(selected))return;
        ImGui::Begin("Components", nullptr, ImGuiWindowFlags_NoCollapse);

        if (ImGui::Button("Add Component"))
            ImGui::OpenPopup("AddComponentPopup");

        bool anyNew = false;
        
        if (ImGui::BeginPopup("AddComponentPopup")) {
            auto transforms = GetStorage<Component::Transform>();
            if(!transforms->Has(selected)){
                if(ImGui::Selectable("Transform")){
                    transforms->Add(selected, std::make_shared<Component::Transform>(0.0f, 0.0f, 0.0f));
                }
                anyNew = true;
            }
            auto rotations = GetStorage<Component::Rotate>();
            if(!rotations->Has(selected)){
                if(ImGui::Selectable("Rotations")){
                    rotations->Add(selected, std::make_shared<Component::Rotate>(0.0f, 0.0f, 0.0f));
                }
                anyNew = true;
            }

            if(!anyNew)ImGui::Text("this entity has all of the supported components");

            ImGui::EndPopup();
        }

        ImGui::Separator();


        for(auto cs : storages){
            if(!cs.second->Has(selected))continue;

            ImGui::PushID(cs.first.hash_code());
            if(ImGui::CollapsingHeader(cs.second->GetName())){
                cs.second->DrawUI(selected);

                if(cs.second->GetName() == "Name")ImGui::BeginDisabled();
                if(ImGui::Button("Delete")){
                    cs.second->RemoveEntity(selected);    
                }
                if(cs.second->GetName() == "Name")ImGui::EndDisabled();
            }

            ImGui::PopID();
        }

        ImGui::End();
    }
};
#endif