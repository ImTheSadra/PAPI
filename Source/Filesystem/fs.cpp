#include "Filesystem.h"
#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>   // readlink()
    #include <limits.h>   // PATH_MAX
#endif

namespace Pengine::FS{
    std::filesystem::path GetHomePath(){
        #ifdef _WIN32
        const char* home = std::getenv("USERPROFILE");
        if (!home) home = std::getenv("HOMEDRIVE");
        if (!home) return "";
        
        std::string path = home;
        const char* homepath = std::getenv("HOMEPATH");
        if (homepath) path += homepath;
        
        return std::filesystem::path(path);
        #else
        const char* home = std::getenv("HOME");
        return home ? std::filesystem::path(home) : std::filesystem::path();
        #endif
    }

    std::filesystem::path GetExecutablePath() {
        #ifdef _WIN32
            char buffer[MAX_PATH];
            GetModuleFileNameA(NULL, buffer, MAX_PATH);
            return std::filesystem::path(buffer);
        #else
            char buffer[PATH_MAX];
            ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
            if (len != -1) {
                buffer[len] = '\0';
                return std::filesystem::path(buffer);
            }
            return std::filesystem::current_path();
        #endif
    }

    std::filesystem::path GetExecutableDirectory() {
        return GetExecutablePath().parent_path();
    }
};