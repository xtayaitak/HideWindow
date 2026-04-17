#pragma once
#include <windows.h>
#include <shellapi.h>
#include <string>

// Message sent to hwnd for tray icon events.
// lParam low-word = mouse message (WM_RBUTTONUP, WM_LBUTTONDBLCLK, ...).
#define WM_TRAY_CALLBACK  (WM_USER + 100)

class TrayIcon {
public:
    TrayIcon(HWND hwnd, const std::wstring& tip);
    ~TrayIcon();

    void SetTooltip(const std::wstring& tip);

    // Re-add icon to tray (call when TaskbarCreated is received).
    void Readd();

private:
    NOTIFYICONDATAW m_nid;
};
