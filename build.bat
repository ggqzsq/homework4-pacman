@echo off
setlocal
set "GCC="
for %%C in (gcc.exe) do set "GCC=%%~$PATH:C"
if not defined GCC if exist "%ProgramFiles%\CodeBlocks\MinGW\bin\gcc.exe" set "GCC=%ProgramFiles%\CodeBlocks\MinGW\bin\gcc.exe"
if not defined GCC if exist "%ProgramFiles(x86)%\CodeBlocks\MinGW\bin\gcc.exe" set "GCC=%ProgramFiles(x86)%\CodeBlocks\MinGW\bin\gcc.exe"
if not defined GCC if exist "C:\msys64\mingw64\bin\gcc.exe" set "GCC=C:\msys64\mingw64\bin\gcc.exe"
if not defined GCC if exist "C:\mingw64\bin\gcc.exe" set "GCC=C:\mingw64\bin\gcc.exe"
if not defined GCC (
    echo GCC not found. Add MinGW bin to PATH or set GCC manually.
    exit /b 1
)
if not exist "%~dp0build" mkdir "%~dp0build"
"%GCC%" -std=c11 -Wall -Wextra -Wpedantic -O2 "%~dp0src\pacman.c" -o "%~dp0build\pacman.exe"
if errorlevel 1 exit /b 1
echo Build OK: %~dp0build\pacman.exe
