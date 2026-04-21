@echo off
setlocal

echo =================================
echo Typing Speed Game - Windows Build
echo =================================
echo.

where gcc >nul 2>nul
if errorlevel 1 (
    echo Error: gcc is not installed or not in PATH.
    exit /b 1
)

if not exist build mkdir build

set "INCLUDE_FLAG="
set "LIB_FLAG="
set "RAYLIB_LIB=-lraylib"
set "COPY_DLL=0"
set "BUNDLED_RAYLIB=..\zombie-survival-game\raylib-3.7\raylib-3.7.0_win32_mingw-w64"

if not "%RAYLIB_ROOT%"=="" (
    set "INCLUDE_FLAG=-I""%RAYLIB_ROOT%\include"""
    set "LIB_FLAG=-L""%RAYLIB_ROOT%\lib"""
) else (
    if exist "%BUNDLED_RAYLIB%\include\raylib.h" if exist "%BUNDLED_RAYLIB%\lib\libraylibdll.a" (
        set "INCLUDE_FLAG=-I""%BUNDLED_RAYLIB%\include"""
        set "LIB_FLAG=-L""%BUNDLED_RAYLIB%\lib"""
        set "RAYLIB_LIB=-lraylibdll"
        set "COPY_DLL=1"
    )
)

gcc -std=c11 -Wall -Wextra -pedantic -O2 -Isrc %INCLUDE_FLAG% src\main.c src\game.c src\ui.c src\utils.c src\audio.c %LIB_FLAG% %RAYLIB_LIB% -lopengl32 -lgdi32 -lwinmm -lm -o build\typing_speed_game.exe

if errorlevel 1 (
    echo Build failed.
    exit /b 1
)

if "%COPY_DLL%"=="1" (
    copy /Y "%BUNDLED_RAYLIB%\lib\raylib.dll" "build\raylib.dll" >nul
    if exist "%BUNDLED_RAYLIB%\lib\libwinpthread-1.dll" (
        copy /Y "%BUNDLED_RAYLIB%\lib\libwinpthread-1.dll" "build\libwinpthread-1.dll" >nul
    )
)

echo.
echo Build complete: build\typing_speed_game.exe
echo Run with: build\typing_speed_game.exe
echo.
