#include "hotkey.h"

bool RegisterToggleHotKey(HWND hwnd, UINT modifiers, UINT vkey) {
    UnregisterHotKey(hwnd, HOTKEY_ID_TOGGLE);
    return RegisterHotKey(hwnd, HOTKEY_ID_TOGGLE, modifiers, vkey) != 0;
}

void UnregisterToggleHotKey(HWND hwnd) {
    UnregisterHotKey(hwnd, HOTKEY_ID_TOGGLE);
}
