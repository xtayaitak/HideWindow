#include <windows.h>
#include <shellapi.h>
#include <commctrl.h>
#include <string>

#include "config.h"
#include "window_hide.h"
#include "hotkey.h"
#include "tray.h"
#include "../resource.h"

// ─── Global State ─────────────────────────────────────────────────────────────

static HINSTANCE    g_hInst       = nullptr;
static HWND         g_hwnd        = nullptr;
static Config       g_config;
static std::wstring g_iniPath;
static WindowHider  g_hider;
static TrayIcon*    g_tray        = nullptr;
static UINT         g_msgTaskbar  = 0;   // WM_TASKBARCREATED

// ─── Key table for Settings combo box ────────────────────────────────────────

struct KeyEntry { const wchar_t* name; UINT vkey; };

static const KeyEntry s_keys[] = {
    {L"A",'A'},{L"B",'B'},{L"C",'C'},{L"D",'D'},{L"E",'E'},{L"F",'F'},
    {L"G",'G'},{L"H",'H'},{L"I",'I'},{L"J",'J'},{L"K",'K'},{L"L",'L'},
    {L"M",'M'},{L"N",'N'},{L"O",'O'},{L"P",'P'},{L"Q",'Q'},{L"R",'R'},
    {L"S",'S'},{L"T",'T'},{L"U",'U'},{L"V",'V'},{L"W",'W'},{L"X",'X'},
    {L"Y",'Y'},{L"Z",'Z'},
    {L"0",'0'},{L"1",'1'},{L"2",'2'},{L"3",'3'},{L"4",'4'},
    {L"5",'5'},{L"6",'6'},{L"7",'7'},{L"8",'8'},{L"9",'9'},
    {L"F1",VK_F1},{L"F2",VK_F2},{L"F3",VK_F3},{L"F4",VK_F4},
    {L"F5",VK_F5},{L"F6",VK_F6},{L"F7",VK_F7},{L"F8",VK_F8},
    {L"F9",VK_F9},{L"F10",VK_F10},{L"F11",VK_F11},{L"F12",VK_F12},
};
static const int s_keyCount = sizeof(s_keys) / sizeof(s_keys[0]);

static int FindKeyIndex(UINT vkey) {
    for (int i = 0; i < s_keyCount; i++)
        if (s_keys[i].vkey == vkey) return i;
    return 0;
}

// ─── Tooltip helper ───────────────────────────────────────────────────────────

static std::wstring HotkeyStr(UINT mods, UINT vkey) {
    std::wstring s;
    if (mods & MOD_CONTROL) s += L"Ctrl+";
    if (mods & MOD_ALT)     s += L"Alt+";
    if (mods & MOD_SHIFT)   s += L"Shift+";
    if (mods & MOD_WIN)     s += L"Win+";
    for (int i = 0; i < s_keyCount; i++) {
        if (s_keys[i].vkey == vkey) { s += s_keys[i].name; return s; }
    }
    wchar_t tmp[8];
    wsprintfW(tmp, L"0x%X", vkey);
    s += tmp;
    return s;
}

static void UpdateTrayTooltip() {
    std::wstring tip = L"HideWindow\n";
    tip += L"Target: ";
    tip += g_config.processName;
    tip += L"\nHotkey: ";
    tip += HotkeyStr(g_config.modifiers, g_config.vkey);
    tip += g_hider.IsHidden() ? L"\nStatus: Hidden" : L"\nStatus: Visible";
    g_tray->SetTooltip(tip);
}

// ─── Config apply ─────────────────────────────────────────────────────────────

static void ApplyConfig() {
    g_hider.SetTarget(g_config.processName);
    if (!RegisterToggleHotKey(g_hwnd, g_config.modifiers, g_config.vkey)) {
        MessageBoxW(g_hwnd,
            L"Failed to register the hotkey.\n"
            L"It may already be used by another application.\n\n"
            L"Please choose a different hotkey in Settings.",
            L"HideWindow", MB_OK | MB_ICONWARNING);
    }
    UpdateTrayTooltip();
}

// ─── Settings Dialog ──────────────────────────────────────────────────────────

INT_PTR CALLBACK SettingsDlgProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM /*lParam*/) {
    switch (msg) {

    case WM_INITDIALOG: {
        SetDlgItemTextW(hDlg, IDC_PROCESS_NAME, g_config.processName.c_str());

        CheckDlgButton(hDlg, IDC_HOTKEY_CTRL,  (g_config.modifiers & MOD_CONTROL) ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, IDC_HOTKEY_ALT,   (g_config.modifiers & MOD_ALT)     ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, IDC_HOTKEY_SHIFT, (g_config.modifiers & MOD_SHIFT)   ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, IDC_HOTKEY_WIN,   (g_config.modifiers & MOD_WIN)     ? BST_CHECKED : BST_UNCHECKED);

        HWND hCombo = GetDlgItem(hDlg, IDC_HOTKEY_KEY);
        for (int i = 0; i < s_keyCount; i++) {
            int idx = (int)SendMessageW(hCombo, CB_ADDSTRING, 0, (LPARAM)s_keys[i].name);
            SendMessageW(hCombo, CB_SETITEMDATA, (WPARAM)idx, (LPARAM)s_keys[i].vkey);
        }
        SendMessageW(hCombo, CB_SETCURSEL, (WPARAM)FindKeyIndex(g_config.vkey), 0);
        return TRUE;
    }

    case WM_COMMAND:
        switch (LOWORD(wParam)) {

        case IDOK: {
            // Read and trim process name
            wchar_t buf[MAX_PATH] = {};
            GetDlgItemTextW(hDlg, IDC_PROCESS_NAME, buf, MAX_PATH);
            std::wstring procName = buf;
            while (!procName.empty() && (procName.front() == L' ' || procName.front() == L'\t'))
                procName.erase(procName.begin());
            while (!procName.empty() && (procName.back() == L' ' || procName.back() == L'\t'))
                procName.pop_back();

            if (procName.empty()) {
                SetDlgItemTextW(hDlg, IDC_STATUS_TEXT,
                    L"Error: process name cannot be empty.");
                return TRUE;
            }

            // Read modifiers
            UINT mods = 0;
            if (IsDlgButtonChecked(hDlg, IDC_HOTKEY_CTRL))  mods |= MOD_CONTROL;
            if (IsDlgButtonChecked(hDlg, IDC_HOTKEY_ALT))   mods |= MOD_ALT;
            if (IsDlgButtonChecked(hDlg, IDC_HOTKEY_SHIFT)) mods |= MOD_SHIFT;
            if (IsDlgButtonChecked(hDlg, IDC_HOTKEY_WIN))   mods |= MOD_WIN;

            if (mods == 0) {
                SetDlgItemTextW(hDlg, IDC_STATUS_TEXT,
                    L"Error: select at least one modifier (Ctrl/Alt/Shift/Win).");
                return TRUE;
            }

            // Read key
            HWND hCombo = GetDlgItem(hDlg, IDC_HOTKEY_KEY);
            int  sel    = (int)SendMessageW(hCombo, CB_GETCURSEL, 0, 0);
            UINT vkey   = (UINT)SendMessageW(hCombo, CB_GETITEMDATA, (WPARAM)sel, 0);

            g_config.processName = procName;
            g_config.modifiers   = mods;
            g_config.vkey        = vkey;
            ConfigManager::Save(g_iniPath, g_config);
            ApplyConfig();
            EndDialog(hDlg, IDOK);
            return TRUE;
        }

        case IDCANCEL:
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static void ShowSettings() {
    DialogBoxW(g_hInst, MAKEINTRESOURCEW(IDD_SETTINGS), NULL, SettingsDlgProc);
}

// ─── Tray context menu ────────────────────────────────────────────────────────

static void ShowTrayMenu() {
    HMENU hMenu = LoadMenuW(g_hInst, MAKEINTRESOURCEW(IDR_TRAY_MENU));
    if (!hMenu) return;
    HMENU hSub = GetSubMenu(hMenu, 0);

    // Update toggle item label based on current state
    const wchar_t* toggleLabel = g_hider.IsHidden() ? L"Show Windows" : L"Hide Windows";
    MENUITEMINFOW mii = {};
    mii.cbSize     = sizeof(mii);
    mii.fMask      = MIIM_STRING;
    mii.dwTypeData = const_cast<LPWSTR>(toggleLabel);
    SetMenuItemInfoW(hSub, ID_TRAY_TOGGLE, FALSE, &mii);

    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(g_hwnd);
    TrackPopupMenu(hSub, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN | TPM_RIGHTALIGN,
                   pt.x, pt.y, 0, g_hwnd, NULL);
    PostMessageW(g_hwnd, WM_NULL, 0, 0);

    DestroyMenu(hMenu);
}

// ─── Main window procedure ────────────────────────────────────────────────────

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    // Re-add tray icon after Explorer restart
    if (msg == g_msgTaskbar && g_tray) {
        g_tray->Readd();
        return 0;
    }

    switch (msg) {

    case WM_HOTKEY:
        if ((int)wParam == HOTKEY_ID_TOGGLE) {
            g_hider.Toggle();
            UpdateTrayTooltip();
        }
        return 0;

    case WM_TRAY_CALLBACK:
        switch (LOWORD(lParam)) {
        case WM_LBUTTONDBLCLK:
            ShowSettings();
            break;
        case WM_RBUTTONUP:
            ShowTrayMenu();
            break;
        }
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_TRAY_TOGGLE:
            g_hider.Toggle();
            UpdateTrayTooltip();
            break;
        case ID_TRAY_SETTINGS:
            ShowSettings();
            break;
        case ID_TRAY_EXIT:
            DestroyWindow(hwnd);
            break;
        }
        return 0;

    case WM_DESTROY:
        // Restore any hidden windows before exiting
        if (g_hider.IsHidden())
            g_hider.ShowAll();
        UnregisterToggleHotKey(hwnd);
        delete g_tray;
        g_tray = nullptr;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ─── Entry point ──────────────────────────────────────────────────────────────

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int) {
    g_hInst = hInstance;

    // Single-instance guard
    HANDLE hMutex = CreateMutexW(NULL, TRUE, L"HideWindow_SingleInstance_7F3A");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        MessageBoxW(NULL, L"HideWindow is already running.",
                    L"HideWindow", MB_OK | MB_ICONINFORMATION);
        CloseHandle(hMutex);
        return 0;
    }

    // Initialize common controls (for dialogs)
    INITCOMMONCONTROLSEX icex = { sizeof(icex), ICC_WIN95_CLASSES };
    InitCommonControlsEx(&icex);

    // Register message for tray icon restoration after Explorer restart
    g_msgTaskbar = RegisterWindowMessageW(L"TaskbarCreated");

    // Load configuration
    g_iniPath = ConfigManager::GetIniPath();
    g_config  = ConfigManager::Load(g_iniPath);

    // Register message-window class
    WNDCLASSEXW wc  = {};
    wc.cbSize       = sizeof(wc);
    wc.lpfnWndProc  = MainWndProc;
    wc.hInstance    = hInstance;
    wc.lpszClassName = L"HideWindowMsgWnd";
    RegisterClassExW(&wc);

    // Create a tool-window (invisible, no taskbar button, no Alt+Tab entry)
    g_hwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW,
        L"HideWindowMsgWnd", L"HideWindow",
        WS_POPUP,
        0, 0, 0, 0,
        NULL, NULL, hInstance, NULL
    );
    if (!g_hwnd) {
        MessageBoxW(NULL, L"CreateWindow failed.", L"HideWindow", MB_OK | MB_ICONERROR);
        return 1;
    }

    // Create tray icon
    g_tray = new TrayIcon(g_hwnd, L"HideWindow");

    // Apply loaded configuration
    ApplyConfig();

    // First-run: if no config file exists yet, open Settings automatically
    {
        DWORD attr = GetFileAttributesW(g_iniPath.c_str());
        if (attr == INVALID_FILE_ATTRIBUTES) {
            ShowSettings();
        }
    }

    // Message loop
    MSG m;
    while (GetMessageW(&m, NULL, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }

    ReleaseMutex(hMutex);
    CloseHandle(hMutex);
    return (int)m.wParam;
}
