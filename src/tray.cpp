#include "tray.h"

TrayIcon::TrayIcon(HWND hwnd, const std::wstring& tip) {
    ZeroMemory(&m_nid, sizeof(m_nid));
    m_nid.cbSize           = sizeof(m_nid);
    m_nid.hWnd             = hwnd;
    m_nid.uID              = 1;
    m_nid.uFlags           = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    m_nid.uCallbackMessage = WM_TRAY_CALLBACK;
    m_nid.hIcon            = LoadIcon(NULL, IDI_APPLICATION);

    lstrcpynW(m_nid.szTip, tip.c_str(), 128);
    Shell_NotifyIconW(NIM_ADD, &m_nid);
}

TrayIcon::~TrayIcon() {
    Shell_NotifyIconW(NIM_DELETE, &m_nid);
}

void TrayIcon::SetTooltip(const std::wstring& tip) {
    m_nid.uFlags = NIF_TIP;
    lstrcpynW(m_nid.szTip, tip.c_str(), 128);
    Shell_NotifyIconW(NIM_MODIFY, &m_nid);
}

void TrayIcon::Readd() {
    m_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    Shell_NotifyIconW(NIM_ADD, &m_nid);
}
