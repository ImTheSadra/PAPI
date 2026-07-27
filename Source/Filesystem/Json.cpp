#include "Filesystem.h"

namespace Pengine::FS{
    WT::Code SaveJson(json data, const char* path){
        std::ofstream file(path);
        if(!file)WTC_FAIL("the path is not valid.");
        
        file << data.dump(4);
        return WT_SUCCESS;
    }

    WT::Code OpenJson(const char* path, json& result){
        std::ifstream file(path);
        if(!file)WTC_FAIL("the path is not valid.");
        json j;
        file >> j;
        result = j;
        return WT_SUCCESS;
    }
}