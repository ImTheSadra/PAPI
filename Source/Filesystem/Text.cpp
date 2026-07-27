#include "Filesystem.h"

namespace Pengine::FS{
    WT::Code ReadText(const char* path, std::string& result){
        std::string content;
    
        std::ifstream file(path, std::ios::binary);
        content.clear();
        
        if (file.is_open()) {
            file.seekg(0, std::ios::end);
            size_t size = file.tellg();
            file.seekg(0, std::ios::beg);
            
            content.resize(size);
            file.read(&content[0], size);
            file.close();
        } else {
            std::stringstream oss;
            oss << path << " is not found to read";
            WT::WatchTower::GetInstance().Warn(oss.str());
            content = "";
        }
        
        result = content;
        return WTC_SUCCESS;
    }

    #ifdef _WIN32
    WT::Code ReadText(int id, std::string& result){
        auto hModule = GetModuleHandle(NULL);
        if (!hModule) {
            result = "";
            return WTC_FAIL("GetModuleHandle failed");
        }
        
        HRSRC hResource = FindResource(hModule, MAKEINTRESOURCE(id), RT_RCDATA);
        if (!hResource) {
            DWORD error = GetLastError();
            std::stringstream ss;
            ss << "FindResource failed for ID " << id << ", error: " << error;
            result = "";
            return WTC_FAIL(ss.str().c_str());
        }
        
        HGLOBAL hLoadedResource = LoadResource(hModule, hResource);
        if (!hLoadedResource) {
            result = "";
            return WTC_FAIL("LoadResource failed");
        }
        
        const char* data = static_cast<const char*>(LockResource(hLoadedResource));
        if (!data) {
            result = "";
            return WTC_FAIL("LockResource failed");
        }
        
        DWORD size = SizeofResource(hModule, hResource);
        if (size <= 0) {
            result = "";
            return WTC_FAIL("SizeofResource failed - resource is empty");
        }
        
        result = std::string(data, size);
        
        return WTC_SUCCESS;
    }
    #endif

    void WriteText(const std::string& data, const char* path){
        std::ofstream file(path, std::ios::out | std::ios::trunc);
    
        if (file.is_open()) {
            file << data;
            file.close();
        } else {
            std::stringstream oss;
            oss << path << " has some problems that we cant write data on it";
            WT::WatchTower::GetInstance().Warn(oss.str());
        }
    }
};