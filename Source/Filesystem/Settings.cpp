#include "Filesystem.h"

namespace Pengine::FS{
    #ifdef _EDITOR
    WT::Code OpenEditorSettings(const char* path, EditorSettings& output){
        EditorSettings result;
        
        std::ifstream file(path);
        if(!file)WTC_FAIL("the settings path is not valid.");

        json j;

        if (!std::filesystem::exists(path)) {
            j = json::object();
            output = result;
            return WTC_SUCCESS;
        }

        file >> j;
        
        result.WindowTerminal = j.value("Window.Terminal", false);
        result.WindowSceneEditor = j.value("Window.SceneEditor", true);
        result.WindowEntityEditor = j.value("Window.EntityEditor", false);
        result.WindowComponentEditor = j.value("Window.ComponentEditor", false);
        result.WindowMaterials = j.value("Window.Materials", false);
        result.TerminalErrors = j.value("Termianl.Errors", true);
        result.TerminalLogs = j.value("Termianl.Logs", true);
        result.TerminalWarnings = j.value("Termianl.Warns", true);
        result.TerminalSucceeds = j.value("Termianl.Succeeds", true);
        result.lastProjectPath = j.value("Project.Last", "");

        result.theme = j.value("theme.name", "blue_golden");
        result.lightTheme = j.value("theme.light", false);

        output = result;
        return WTC_SUCCESS;
    };

    void SaveEditorSettings(EditorSettings settings, const char* path){
        json j;

        j["Window.Terminal"]        = settings.WindowTerminal;
        j["Window.SceneEditor"]     = settings.WindowSceneEditor;
        j["Window.EntityEditor"]    = settings.WindowEntityEditor;
        j["Window.ComponentEditor"] = settings.WindowComponentEditor;
        j["Window.Materials"]       = settings.WindowMaterials;

        j["Termianl.Logs"]          = settings.TerminalLogs;
        j["Termianl.Errors"]        = settings.TerminalErrors;
        j["Termianl.Warns"]         = settings.TerminalWarnings;
        j["Termianl.Succeeds"]      = settings.TerminalSucceeds;
        j["Project.Last"]           = settings.lastProjectPath;
        
        j["theme.name"]             = settings.theme;
        j["theme.light"]            = settings.lightTheme;

        std::ofstream file(path, std::ios::binary);

        file << j.dump(4);
    }
    #endif
};