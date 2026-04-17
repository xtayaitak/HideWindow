#pragma once
#include <windows.h>

#define HOTKEY_ID_TOGGLE  1

// Register the global toggle hotkey on hwnd.
// Automatically unregisters any previously registered hotkey first.
// Returns true on success.
bool RegisterToggleHotKey(HWND hwnd, UINT modifiers, UINT vkey);

void UnregisterToggleHotKey(HWND hwnd);
