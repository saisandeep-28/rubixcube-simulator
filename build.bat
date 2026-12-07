@echo off
echo ========================================================
echo Building Rubik's Cube 3D Simulator (Raylib + OOP C++)
echo ========================================================

if not exist build mkdir build

:: Use C:\w64devkit\bin\g++.exe if available, otherwise fallback to g++
set CXX=g++
if exist C:\w64devkit\bin\g++.exe (
    set CXX=C:\w64devkit\bin\g++.exe
)

echo Using compiler: %CXX%

%CXX% -std=c++14 -Wall -O2 -Iinclude src/Cubelet.cpp src/RubiksCube.cpp src/Algorithm.cpp src/Command.cpp src/MoveParser.cpp src/ConsoleApp.cpp src/CubeRenderer.cpp src/SimulatorApp.cpp src/main.cpp -Llib -lraylib -lopengl32 -lgdi32 -lwinmm -o build/rubiks_cube.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo [SUCCESS] 3D Application compiled successfully!
    echo Executable created: build\rubiks_cube.exe
    echo.
    echo To launch:
    echo   build\rubiks_cube.exe        -^> Opens full 3D Raylib window
    echo   build\rubiks_cube.exe --cli  -^> Opens Terminal mode
    echo.
) else (
    echo.
    echo [ERROR] Build failed. Please check the compiler errors above.
    echo.
)
