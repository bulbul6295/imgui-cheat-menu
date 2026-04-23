@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo Derleme basliyor (Loader - DirectX 9)...

cl.exe /nologo /EHsc /std:c++17 /I"..\imgui" ^
    loader_main.cpp ^
    loader_gui.cpp ^
    ..\imgui\imgui.cpp ^
    ..\imgui\imgui_demo.cpp ^
    ..\imgui\imgui_draw.cpp ^
    ..\imgui\imgui_impl_dx9.cpp ^
    ..\imgui\imgui_impl_win32.cpp ^
    ..\imgui\imgui_tables.cpp ^
    ..\imgui\imgui_widgets.cpp ^
    /Fe:Loader.exe ^
    /link user32.lib d3d9.lib Advapi32.lib /SUBSYSTEM:CONSOLE

if %errorlevel% neq 0 (
    echo Derleme sirasinda hata olustu!
    pause
    exit /b 1
)

echo Derleme basarili! Loader.exe calistiriliyor...
start Loader.exe
pause
