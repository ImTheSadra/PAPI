// Manager.cpp
#include "Manager.h"
#include <sstream>
#include <algorithm>

#include "papi_normal_resources.h"

namespace Pengine {
ShaderManager::~ShaderManager(){
    
}

void ShaderManager::Load(){
    #ifdef _DX
    std::ifstream file(papi_normal_P3_px_hlsl, std::ios::binary);
    if (!file) wt.Error("cannot load shader P3.px source");
    std::string psrc((std::istreambuf_iterator<char>(file)),
                     std::istreambuf_iterator<char>());

    std::ifstream file_(papi_normal_P3_vx_hlsl, std::ios::binary);
    if (!file_) wt.Error("cannot load shader P3.vx source");
    std::string vsrc((std::istreambuf_iterator<char>(file_)),
                     std::istreambuf_iterator<char>());
    #endif
    #ifdef _GL
    std::ifstream file(papi_normal_P3_px_glsl, std::ios::binary);
    if (!file) wt.Error("cannot load shader P3.px source");
    std::string psrc((std::istreambuf_iterator<char>(file)),
                     std::istreambuf_iterator<char>());

    std::ifstream file_(papi_normal_P3_vx_glsl, std::ios::binary);
    if (!file_) wt.Error("cannot load shader P3.vx source");
    std::string vsrc((std::istreambuf_iterator<char>(file_)),
                     std::istreambuf_iterator<char>());
    #endif

    if(vsrc.empty() || psrc.empty()){
        wt.Error("shader builtin sources are empty");
    }

    auto p3_shader = std::make_shared<Bindable::Shader>(
        vsrc, psrc,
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