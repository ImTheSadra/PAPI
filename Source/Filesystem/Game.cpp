#include "Filesystem.h"

namespace Pengine::FS{
    #ifdef _EDITOR
    WT::Code OpenGame(const char* path, Game& output){
        Game result;
        
        std::ifstream file(path);
        if(!file)WTC_FAIL("the game path is not valid. (missed settings.json)");

        json j;

        file >> j;

        if (
            !j.contains("name") || 
            !j.contains("default-scene")
        ){
            WT_Error("the scene source file needs more information... you should recreate or manually fix it");
        }

        result.name = j.value("name", "A Cool Game");
        result.defaultScene = j.value("default-scene", "start");

        output = result;
        return WTC_SUCCESS;
    };

    void SaveGame(const char* path, Game game){
        json j;

        j["name"] = game.name;
        j["default-scene"] = game.defaultScene;

        std::ofstream file(path, std::ios::binary);

        file << j.dump(4);
    }

    void CompileGame(Game game, const char* path){
        std::ofstream file(path, std::ios::binary);

        GameHeader header;
        memcpy(header.magic, "GBC1", 4);
        header.version = (uint32_t)0.1f;
        file.write(reinterpret_cast<char*>(&header), sizeof(header));
        
        size_t nameLen = game.name.size();
        file.write(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
        file.write(game.name.c_str(), nameLen);

        size_t sceneLen = game.defaultScene.size();
        file.write(reinterpret_cast<char*>(&sceneLen), sizeof(sceneLen));
        file.write(game.defaultScene.c_str(), sceneLen);
    }
    #else
    Game LoadGame(const char* path){
        std::ifstream file(path, std::ios::binary);

        GameHeader header;
        file.read(reinterpret_cast<char*>(&header), sizeof(header));

        if(
            header.magic[0] != 'G' &&
            header.magic[0] != 'B' &&
            header.magic[0] != 'C'
        ){
            std::stringstream oss;
            oss << "Can not read the game file (" << path << ") cause its not a real game file";
            WT_Error(oss.str().c_str());
        }

        if (header.version != 0.1f){
            std::stringstream oss;
            oss << "Can not read the game file (" << path << ") cause its version is not match with current GBC";
            WT_Error(oss.str().c_str());
        }

        Game game;

        return game;
    }
    #endif
};