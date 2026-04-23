@echo off
set "VC_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat"

if not exist "%VC_PATH%" (
    echo Visual Studio 2022 vcvarsall.bat bulunamadi!
    exit /b 1
)

call "%VC_PATH%" x64

echo Derleme basliyor (DirectX 9)...
cl.exe /nologo /Zi /MD /std:c++17 /I "imgui" /I "." ^
    main.cpp gui.cpp ^
    imgui\imgui*.cpp ^
    /link /OUT:MenuTestDX9.exe user32.lib gdi32.lib d3d9.lib

if %ERRORLEVEL% equ 0 (
    echo Derleme basarili! 
    echo.
    echo Manuel olarak calistirmak icin:
    echo     MenuTestDX9.exe
    echo.
) else (
    echo Derleme sirasinda hata olustu!
)
pause
