@echo off
chcp 65001 >nul
set GAME_DIR=%~dp0
set SYSLAB_GCC=C:\Program Files\MWORKS\Syslab 2026a\Tools\SyslabCC\mingw64\bin\g++.exe

if exist "%SYSLAB_GCC%" (
    "%SYSLAB_GCC%" -o "%GAME_DIR%FlappyBird.exe" "%GAME_DIR%FlappyBird.cpp" -I"%GAME_DIR%easyx_include" -L"%GAME_DIR%easyx_include" -leasyx -lwinmm -mwindows
    if %errorlevel% equ 0 (
        echo Compilation successful!
    ) else (
        echo Compilation failed.
    )
) else (
    echo Syslab compiler not found, trying MSVC...
    call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
    cl.exe "%GAME_DIR%FlappyBird.cpp" /Fe:"%GAME_DIR%FlappyBird.exe" /I "%GAME_DIR%easyx_include" /link /LIBPATH:"%GAME_DIR%easyx_include" easyx.lib winmm.lib /SUBSYSTEM:WINDOWS
    if %errorlevel% equ 0 (
        echo Compilation successful!
    ) else (
        echo Compilation failed.
    )
)
pause
