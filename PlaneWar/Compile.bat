@echo off
chcp 65001 >nul
set GAME_DIR=%~dp0

echo Compiling with Syslab MinGW GCC...
set SYSLAB_GCC=C:\Program Files\MWORKS\Syslab 2026a\Tools\SyslabCC\mingw64\bin\g++.exe
if exist "%SYSLAB_GCC%" (
    "%SYSLAB_GCC%" -o "%GAME_DIR%PlaneWar.exe" "%GAME_DIR%main.cpp" -I"%GAME_DIR%easyx_include" -L"%GAME_DIR%easyx_include" -leasyx -lwinmm -mwindows
    if %errorlevel% equ 0 (
        echo Compilation successful!
        goto end
    ) else (
        echo Syslab GCC failed, trying MSVC...
    )
)

echo Compiling with MSVC...
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
cl.exe "%GAME_DIR%main.cpp" /Fe:"%GAME_DIR%PlaneWar.exe" /I "%GAME_DIR%easyx_include" /link /LIBPATH:"%GAME_DIR%easyx_include" easyx.lib winmm.lib /SUBSYSTEM:WINDOWS
if %errorlevel% equ 0 (
    echo Compilation successful!
    goto end
) else (
    echo Compilation failed.
)

:end
pause
