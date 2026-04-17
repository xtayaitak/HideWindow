#pragma once
#include <windows.h>
#include <string>
#include <vector>

class WindowHider {
public:
    WindowHider() = default;

    // Set target process name; automatically restores any hidden windows first.
    void SetTarget(const std::wstring& processName);

    // Toggle between hidden and visible states.
    void Toggle();

    // Unconditionally show all previously hidden windows (used on exit).
    void ShowAll();

    bool IsHidden() const { return !m_hiddenWindows.empty(); }

    const std::wstring& GetTarget() const { return m_processName; }

private:
    struct EnumParam {
        std::wstring       processNameLower;
        std::vector<HWND>* out;
    };

    static BOOL CALLBACK EnumProc(HWND hwnd, LPARAM lp);
    static bool          MatchProcess(DWORD pid, const std::wstring& nameLower);
    static std::wstring  ToLower(std::wstring s);

    void HideAll();

    std::wstring      m_processName;
    std::vector<HWND> m_hiddenWindows;   // handles of currently hidden windows
};
