# HideWindow

[English](#english) | [中文](#中文)

---

## English

A lightweight Windows tray utility that hides and restores all top-level windows of a target process via a global hotkey.

### Features

- **One-key toggle** — press the global hotkey anywhere to instantly hide or restore all main windows of the target process.
- **System tray** — the app lives in the notification area, never in the taskbar.
- **Configurable** — set the target process name and hotkey through the built-in Settings dialog.
- **Multi-window support** — hides every visible top-level window owned by the process (e.g. multiple editor tabs or game windows).
- **Safe exit** — hidden windows are automatically restored when the app exits.
- **Explorer restart recovery** — the tray icon reappears automatically if Windows Explorer restarts.
- **Single instance** — launching a second copy shows a warning instead of running twice.

### Default Hotkey

`Ctrl + Alt + H` — hides / restores windows of `notepad.exe`.
Both the process name and the hotkey can be changed in **Settings**.

### Usage

1. Run `HideWindow.exe`.
   On first launch (no `config.ini` found), the Settings dialog opens automatically.
2. Enter the **target process name** (e.g. `chrome.exe`, `game.exe`).
3. Select the desired **modifier keys** (Ctrl / Alt / Shift / Win) and a **trigger key**.
4. Click **OK**. The hotkey takes effect immediately.
5. Press the hotkey at any time to toggle the target windows.
6. Right-click the tray icon for the context menu:
   - **Hide / Show Windows** — manual toggle
   - **Settings…** — open configuration dialog
   - **Exit** — quit and restore all hidden windows

### Build

**Requirements:** CMake ≥ 3.15, MinGW-w64 **or** MSVC (Visual Studio 2019+), Windows 8+.

**MinGW (recommended for small binary):**
```bash
cmake -B build -G "MinGW Makefiles"
cmake --build build
```

**MSVC:**
```bash
cmake -B build
cmake --build build --config Release
```

The output binary is `build/HideWindow.exe`.
Copy `config.ini` to the same directory as the executable if you want to pre-configure it before the first run.

---

## 中文

一个轻量的 Windows 托盘工具，通过全局热键隐藏和恢复指定进程的所有主窗口。

### 功能

- **一键切换** — 在任意窗口下按下全局热键，立即隐藏或恢复目标进程的所有主窗口。
- **系统托盘** — 程序常驻通知区域，不占用任务栏空间。
- **可配置** — 通过内置的设置对话框修改目标进程名和快捷键。
- **多窗口支持** — 隐藏该进程拥有的所有可见顶层窗口（如多个编辑器标签页或游戏窗口）。
- **安全退出** — 程序退出时自动恢复所有已隐藏的窗口。
- **Explorer 重启恢复** — Windows 资源管理器崩溃重启后托盘图标自动重新出现。
- **单实例运行** — 重复启动时弹出提示，不会运行两个副本。

### 默认快捷键

`Ctrl + Alt + H` — 隐藏 / 恢复 `notepad.exe` 的窗口。
进程名和快捷键均可在**设置**中修改。

### 使用方法

1. 运行 `HideWindow.exe`。
   首次启动（未找到 `config.ini`）时设置对话框会自动弹出。
2. 填写**目标进程名**（如 `chrome.exe`、`game.exe`）。
3. 勾选所需的**修饰键**（Ctrl / Alt / Shift / Win）并选择**触发键**。
4. 点击 **OK**，热键立即生效。
5. 随时按下热键来切换目标窗口的显示状态。
6. 右键点击托盘图标可打开菜单：
   - **Hide / Show Windows** — 手动切换
   - **Settings…** — 打开设置对话框
   - **Exit** — 退出并恢复所有已隐藏的窗口

### 编译

**环境要求：** CMake ≥ 3.15，MinGW-w64 **或** MSVC（Visual Studio 2019+），Windows 8 及以上。

**MinGW（推荐，生成体积小）：**
```bash
cmake -B build -G "MinGW Makefiles"
cmake --build build
```

**MSVC：**
```bash
cmake -B build
cmake --build build --config Release
```

编译产物为 `build/HideWindow.exe`。
如需在首次运行前预配置，将 `config.ini` 复制到与可执行文件相同的目录即可。
