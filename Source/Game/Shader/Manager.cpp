// Manager.cpp
#include "Manager.h"
#include <sstream>
#include <algorithm>
#include <RCM.h>

namespace Pengine {
ShaderManager::~ShaderManager(){
    
}

void ShaderManager::Load(){
    std::string vsrc = RCM::ReadString(3001);
    std::string psrc = RCM::ReadString(3000);

    if(vsrc.empty() || psrc.empty()){
        wt.Error("shader builtin sources are empty");
    }

    auto p3_shader = std::make_shared<Bindable::Shader>(
        vsrc.c_str(), psrc.c_str(),
        ShaderInput::P3::GetAttributes(),
        "P3", sizeof(ShaderInput::P3)
    );

    #ifdef _GL
    p3_shader->SetUniformBlockSlot("Material", 0);
    p3_shader->SetUniformBlockSlot("Camera", 1);
    #endif

    shaders.emplace("P3", p3_shader);

    std::stringstream oss;
    oss << "Shader manager successfully created " << shaders.size() << " shaders.";
    wt.Succeed(oss.str());
}

std::shared_ptr<Bindable::Shader> ShaderManager::Get(const char* name) {
    auto it = shaders.find(name);
    if (it != shaders.end()) {
        return it->second;
    }
    std::stringstream oss;
    oss << name << " is not in shader list";
    wt.Warn(oss.str().c_str());
    return nullptr;
}

std::vector<std::string> ShaderManager::GetNames() {
    std::vector<std::string> result;
    result.reserve(shaders.size());
    
    for (const auto& pair : shaders) {
        result.push_back(pair.first);
    }
    
    return result;
}

void ShaderManager::Bind(const char* name){
    Get(name)->Bind();
    currentShader = name;
}
};