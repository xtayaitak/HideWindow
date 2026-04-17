cmake_minimum_required(VERSION 3.15)
project(HideWindow LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.cpp
    src/config.cpp
    src/window_hide.cpp
    src/hotkey.cpp
    src/tray.cpp
    app.rc
)

# WIN32 = GUI subsystem (no console window)
add_executable(HideWindow WIN32 ${SOURCES})

target_include_directories(HideWindow PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}          # for resource.h
)

# WINVER/NTDDI: target Vista+ to enable QueryFullProcessImageNameW and modern APIs
target_compile_definitions(HideWindow PRIVATE
    UNICODE _UNICODE
    _WIN32_WINNT=0x0600
    WINVER=0x0600
)

target_link_libraries(HideWindow PRIVATE
    user32
    shell32
    comctl32
)

if(MSVC)
    target_compile_options(HideWindow PRIVATE /W3 /utf-8)
    target_compile_definitions(HideWindow PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
    # MinGW / GCC
    target_compile_options(HideWindow PRIVATE -Wall -Wextra)
    target_link_options(HideWindow PRIVATE -mwindows)
endif()
