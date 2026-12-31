@echo off
if not exist "%~dp0build\pacman.exe" call "%~dp0build.bat" || exit /b 1
"%~dp0build\pacman.exe" %*
