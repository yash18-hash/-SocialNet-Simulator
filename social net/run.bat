@echo off
echo ===========================
echo Compiling your program...
echo ===========================

:: Compile your main.cpp (adjust filename if needed)
g++ -std=c++17 main.cpp -o socialnet.exe

if %errorlevel% neq 0 (
    echo ❌ Compilation failed!
    pause
    exit /b
)

echo.
echo ===========================
echo Running your program...
echo ===========================
echo.

:: Run with input.txt as stdin
socialnet.exe < input.txt

echo.
echo ===========================
echo Program finished!
echo ===========================
pause
