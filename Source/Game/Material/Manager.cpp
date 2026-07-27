#include "Manager.h"

namespace Pengine{
    MaterialManager::MaterialManager()
    : wt(WT::WatchTower::GetInstance()), shaderMgr(ShaderManager::GetInstance()){}

    void MaterialManager::Init(){
        auto buffer = std::make_shared<
            Bindable::ConstantBuffer<Material>
        >(0, Bindable::ConstantBuffer<Material>::Type::Pixel);

        buffer->SetName("Default");
        auto data = Material(0.7f, 0.7f, 0.7f, 1.0f);
        buffer->Update(data);

        materials.push_back(buffer);
    }

    void MaterialManager::Bind(int id){
        if(id < 0)return;

        materials.at(id)->Bind();
    }

    int MaterialManager::New(){
        auto buffer = std::make_shared<
            Bindable::ConstantBuffer<Material>
        >(0);

        buffer->SetName("New Material");
        materials.push_back(buffer);
        return materials.size()-1;
    }

    void MaterialManager::Update(int id, const Material& data){
        if(id < 0)return;
        materials.at(id)->Update(data);
    }

    #ifdef _EDITOR
    void MaterialManager::DrawUI(){
        ImGui::Begin("Materials", nullptr, ImGuiWindowFlags_NoCollapse);
        
        if(selected >= 0){
            if(selected == 0){
                ImGui::Text("You cant edit the default material");
            } else {
                auto& buffer = materials.at(selected);
                auto& data = buffer->GetData();

                static char nameBuffer[256] = "";
                strcpy(nameBuffer, buffer->GetName());

                if(ImGui::InputText("Name", nameBuffer, sizeof(nameBuffer))){
                    if(strlen(nameBuffer) > 0)buffer->SetName(nameBuffer);
                    else {buffer->SetName("No Name");}
                }
                
                ImVec4 color(data.r, data.g, data.b, data.a);

                if(ImGui::ColorPicker4(
                    "Color", (float*)&color, 
                    ImGuiColorEditFlags_DisplayRGB    |
                    ImGuiColorEditFlags_NoSidePreview |
                    ImGuiColorEditFlags_NoSmallPreview
                )){
                    data.r = color.x;
                    data.g = color.y;
                    data.b = color.z;
                    data.a = color.w;

                    buffer->Update(data);
                }
            }

            ImGui::Separator();
        }
        if(ImGui::Button("New")){New();}
        ImGui::Separator();
        ImGui::BeginChild("MaterialsScrollArea", ImVec2(0, 0), true);
        
        for(int id = 0; id < materials.size(); id++){
            bool isSelected = id == selected;
            auto& buffer = materials.at(id);
            ImGui::PushID(id);
            if (ImGui::Selectable(buffer->GetName(), isSelected)) {
                selected = id;
            }
            ImGui::PopID();
        }

        ImGui::EndChild();
        ImGui::End();
    }

    void MaterialManager::LoadJson(json data){
        for(auto& buff : data){
            auto buffer = std::make_shared<Bindable::ConstantBuffer<Material>>(
                0, Bindable::ConstantBuffer<Material>::Type::Pixel
            );
            buffer->SetName(buff.value("name", "No Name").c_str());
            buffer->Update(Material(buff["data"]));
            materials.push_back(buffer);
        }
    }

    json MaterialManager::ToJson(){
        json data = json::array();

        for (auto& buffer : materials){
            json buff;
            buff["name"] = buffer->GetName();
            buff["data"] = buffer->GetData().ToJson();
            
            data.push_back(buff);
        }

        return data;
    }
    #endif
};