@echo off
setlocal
if exist "%SystemDrive%\msys64\ucrt64\bin\g++.exe" set "PATH=%SystemDrive%\msys64\ucrt64\bin;%PATH%"
cd /d "%~dp0"
if not exist build mkdir build
g++ -std=c++20 -Wall -Wextra -Wpedantic -Werror -finput-charset=UTF-8 -fexec-charset=UTF-8 src/Application.cpp ^
 src/Config.cpp src/DependencyFetcher.cpp src/DependencyGraph.cpp src/Order.cpp src/Visualize.cpp src/main.cpp ^
 -o build/graph.exe
exit /b %errorlevel%
