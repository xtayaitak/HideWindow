#include "config.h"

std::wstring ConfigManager::GetIniPath() {
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(NULL, path, MAX_PATH);
    wchar_t* slash = wcsrchr(path, L'\\');
    if (slash) {
        wcscpy(slash + 1, L"config.ini");
    } else {
        wcscpy(path, L"config.ini");
    }
    return path;
}

Config ConfigManager::Load(const std::wstring& iniPath) {
    Config cfg;

    wchar_t buf[MAX_PATH] = {};
    GetPrivateProfileStringW(L"Target", L"ProcessName", L"notepad.exe",
                              buf, MAX_PATH, iniPath.c_str());
    cfg.processName = buf;

    cfg.modifiers = (UINT)GetPrivateProfileIntW(L"HotKey", L"Modifiers",
                                                 MOD_CONTROL | MOD_ALT,
                                                 iniPath.c_str());
    cfg.vkey = (UINT)GetPrivateProfileIntW(L"HotKey", L"VirtualKey",
                                            'H',
                                            iniPath.c_str());
    return cfg;
}

void ConfigManager::Save(const std::wstring& iniPath, const Config& cfg) {
    WritePrivateProfileStringW(L"Target", L"ProcessName",
                                cfg.processName.c_str(), iniPath.c_str());

    wchar_t num[16];
    wsprintfW(num, L"%u", cfg.modifiers);
    WritePrivateProfileStringW(L"HotKey", L"Modifiers", num, iniPath.c_str());

    wsprintfW(num, L"%u", cfg.vkey);
    WritePrivateProfileStringW(L"HotKey", L"VirtualKey", num, iniPath.c_str());
}
