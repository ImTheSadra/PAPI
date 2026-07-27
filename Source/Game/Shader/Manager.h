#pragma once
#include "../../Bindable/Shader.h"
#include "../../Filesystem/Filesystem.h"
#include <vector>
#include <unordered_map>
#include <filesystem>

#ifdef _EDITOR
#include <imgui.h>
#endif

namespace Pengine{
    class ShaderManager {
    public:
        ~ShaderManager();
        static ShaderManager& GetInstance(){
            static ShaderManager instance;
            return instance;
        }

        void Load();

        std::shared_ptr<Bindable::Shader> Get(const char* name);
        std::vector<std::string> GetNames();

        void Bind(const char* name);
    private:
        ShaderManager() : wt(WT::WatchTower::GetInstance()){}
        std::unordered_map<std::string, std::shared_ptr<Bindable::Shader>> shaders;
        WT::WatchTower& wt;

        std::string currentShader = "";
    };
};