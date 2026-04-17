#include "window_hide.h"
#include <wctype.h>

// ─── Private helpers ─────────────────────────────────────────────────────────

std::wstring WindowHider::ToLower(std::wstring s) {
    for (wchar_t& c : s) c = (wchar_t)towlower(c);
    return s;
}

bool WindowHider::MatchProcess(DWORD pid, const std::wstring& nameLower) {
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) return false;

    wchar_t buf[MAX_PATH] = {};
    DWORD   size = MAX_PATH;
    bool    matched = false;

    if (QueryFullProcessImageNameW(hProc, 0, buf, &size)) {
        const wchar_t* slash = wcsrchr(buf, L'\\');
        std::wstring fname = slash ? (slash + 1) : buf;
        matched = (ToLower(fname) == nameLower);
    }
    CloseHandle(hProc);
    return matched;
}

BOOL CALLBACK WindowHider::EnumProc(HWND hwnd, LPARAM lp) {
    auto* p = reinterpret_cast<EnumParam*>(lp);

    // Only visible, un-owned top-level windows
    if (!IsWindowVisible(hwnd))               return TRUE;
    if (GetWindow(hwnd, GW_OWNER) != NULL)    return TRUE;

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0) return TRUE;

    if (MatchProcess(pid, p->processNameLower))
        p->out->push_back(hwnd);

    return TRUE;
}

// ─── Public interface ─────────────────────────────────────────────────────────

void WindowHider::SetTarget(const std::wstring& processName) {
    ShowAll();   // restore current hidden windows before switching
    m_processName = processName;
}

void WindowHider::HideAll() {
    if (m_processName.empty()) return;

    EnumParam p;
    p.processNameLower = ToLower(m_processName);
    p.out = &m_hiddenWindows;

    EnumWindows(EnumProc, reinterpret_cast<LPARAM>(&p));

    for (HWND h : m_hiddenWindows)
        ShowWindow(h, SW_HIDE);
}

void WindowHider::ShowAll() {
    for (HWND h : m_hiddenWindows) {
        if (IsWindow(h)) {
            ShowWindow(h, SW_SHOW);
            SetForegroundWindow(h);
        }
    }
    m_hiddenWindows.clear();
}

void WindowHider::Toggle() {
    if (!m_hiddenWindows.empty())
        ShowAll();
    else
        HideAll();
}
