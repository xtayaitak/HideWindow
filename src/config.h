#pragma once
#include <windows.h>
#include <string>

struct Config {
    std::wstring processName;   // e.g. "notepad.exe"
    UINT         modifiers;     // MOD_CONTROL | MOD_ALT | MOD_SHIFT | MOD_WIN
    UINT         vkey;          // Virtual-key code, e.g. 'H'
};

class ConfigManager {
public:
    // Returns the path to config.ini next to the executable
    static std::wstring GetIniPath();

    static Config Load(const std::wstring& iniPath);
    static void   Save(const std::wstring& iniPath, const Config& cfg);
};
