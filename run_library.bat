@echo off
setlocal

pushd "%~dp0"

where g++ >nul 2>nul
if errorlevel 1 (
    echo [ERROR] g++ not found in PATH.
    echo Install MinGW-w64 and add g++ to PATH, then try again.
    popd
    pause
    exit /b 1
)

echo [INFO] Building Smart AI-Powered Library Management System...
taskkill /IM smart_library.exe /F >nul 2>nul
g++ -std=c++17 -Iinclude src/*.cpp -o smart_library.exe
if errorlevel 1 (
    echo [ERROR] Build failed.
    popd
    pause
    exit /b 1
)

echo [INFO] Build successful. Starting application...
echo.
smart_library.exe

echo.
pause

popd
endlocal