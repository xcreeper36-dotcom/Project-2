@echo off
setlocal
if exist "%SystemDrive%\msys64\ucrt64\bin\g++.exe" set "PATH=%SystemDrive%\msys64\ucrt64\bin;%PATH%"
cd /d "%~dp0"
if not exist build mkdir build
call build.bat
if errorlevel 1 exit /b 1
build\graph.exe %*
exit /b %errorlevel%
