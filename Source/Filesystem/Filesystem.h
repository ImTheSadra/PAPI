#pragma once
#include <fstream>
#include <sstream>
#include <WatchTower.h>
#include "../PUtilities.h"
#include <iostream>
#include <cstring>
#include <nlohmann/json.hpp>
#include <vector>
#include <filesystem>

using json = nlohmann::json;

namespace Pengine::FS{
    struct Game{
        std::string name;
        std::string defaultScene;
    };

    struct GameHeader{
        char magic[4];
        uint32_t version;
    };

    std::filesystem::path GetHomePath();

    std::filesystem::path GetExecutablePath();
    std::filesystem::path GetExecutableDirectory();

    WT::Code ReadText(const char* path, std::string& result);
    #ifdef _WIN32
    WT::Code ReadText(int file, std::string& result);
    #endif
    void Write(const std::string& data, const char* path);

    #ifdef _EDITOR
    WT::Code OpenGame(const char* path, Game& result);
    void SaveGame(Game game, const char* path);
    void CompileGame(Game game, const char* path);

    WT::Code OpenEditorSettings(const char* path, EditorSettings& reuslt);
    void SaveEditorSettings(EditorSettings settings, const char* path);

    WT::Code SaveJson(json data, const char* path);
    WT::Code OpenJson(const char* path, json& result);

    #else
    WT::Code LoadGame(const char* path, Game& result);
    #endif
};