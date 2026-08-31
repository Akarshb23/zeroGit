@echo off
REM ZeroGit - One Command Build Script for Windows
REM Zero external runtime dependencies. Built using C++17 and CMake.

echo ===================================================
echo [ZeroGit] Building Zero-Dependency Version Control Engine
echo ===================================================

if not exist build mkdir build

cmake -B build -S .
if %ERRORLEVEL% neq 0 (
    echo [ERROR] CMake configuration failed!
    exit /b %ERRORLEVEL%
)

cmake --build build --config Release
if %ERRORLEVEL% neq 0 (
    echo [ERROR] Build failed!
    exit /b %ERRORLEVEL%
)

echo.
echo ===================================================
echo [SUCCESS] ZeroGit built successfully!
echo Executable: %~dp0build\zerogit.exe
echo Run '%~dp0build\zerogit.exe' to get started.
echo ===================================================
