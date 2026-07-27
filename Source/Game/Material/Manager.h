#pragma once
#include <WatchTower.h>
#include "../../PUtilities.h"
// #include "../../Editor/Nodes/Node.h"
#include "../../Bindable/ConstantBuffer.h"
#include "../Shader/Manager.h"

#ifdef _EDITOR
#include <imgui.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
#endif

namespace Pengine{
    class MaterialManager{
    public:
        static MaterialManager& GetInstance(){
            static MaterialManager mgr;
            return mgr;
        }

        void Init();

        void Bind(int id);

        std::vector<std::shared_ptr<Bindable::ConstantBuffer<Material>>>& ListMaterials() {return materials;}
        const Material& Get(int id) const {return materials.at(id)->GetData();}
        int New();
        void Update(int id, const Material& data);

        #ifdef _EDITOR
        void DrawUI();

        json ToJson();
        void LoadJson(json data);

        void Clear(){materials = std::vector<std::shared_ptr<Bindable::ConstantBuffer<Material>>>();}
        #endif
    private:
        MaterialManager();
        WT::WatchTower& wt;

        std::vector<
            std::shared_ptr<Bindable::ConstantBuffer<Material>>
        > materials{};

        #ifdef _EDITOR
        int selected = -1;
        #endif

        ShaderManager& shaderMgr;
    };
};