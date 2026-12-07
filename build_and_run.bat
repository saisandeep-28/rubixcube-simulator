@echo off
setlocal
cd /d "%~dp0"

echo ========================================================
echo  Rubik's Cube Simulator - Build and Run
echo ========================================================

:: ---- 0. Make sure this file is inside the project folder ---------------
if not exist "src\main.cpp" (
    echo.
    echo [ERROR] Cannot find src\main.cpp in this folder:
    echo     %cd%
    echo.
    echo Move build_and_run.bat into the "rubix cube simulator" project folder,
    echo the one that contains the src, include and lib folders, then run it again.
    echo.
    pause
    exit /b 1
)
if not exist "lib\libraylib.a" (
    echo.
    echo [ERROR] Cannot find lib\libraylib.a. The lib folder is missing or incomplete.
    echo.
    pause
    exit /b 1
)

:: ---- 1. Find a C++ compiler -------------------------------------------
set "CXX="
where g++ >nul 2>nul && set "CXX=g++"
if not defined CXX if exist "C:\w64devkit\bin\g++.exe" set "CXX=C:\w64devkit\bin\g++.exe"
if not defined CXX if exist "C:\msys64\ucrt64\bin\g++.exe" set "CXX=C:\msys64\ucrt64\bin\g++.exe"
if not defined CXX if exist "C:\msys64\mingw64\bin\g++.exe" set "CXX=C:\msys64\mingw64\bin\g++.exe"
if not defined CXX if exist "C:\MinGW\bin\g++.exe" set "CXX=C:\MinGW\bin\g++.exe"

if not defined CXX (
    echo.
    echo [ERROR] g++ compiler not found.
    echo Install w64devkit to C:\w64devkit or add g++ to your PATH, then run again.
    echo.
    pause
    exit /b 1
)
echo Using compiler: %CXX%

:: ---- 2. Build ---------------------------------------------------------
if not exist build mkdir build

"%CXX%" -std=c++14 -Wall -O2 -Iinclude ^
    src/Cubelet.cpp src/RubiksCube.cpp src/Algorithm.cpp src/Command.cpp src/MoveParser.cpp ^
    src/ConsoleApp.cpp src/CubeRenderer.cpp src/SimulatorApp.cpp src/main.cpp ^
    -Llib -lraylib -lopengl32 -lgdi32 -lwinmm ^
    -o build/rubiks_cube.exe

if errorlevel 1 (
    echo.
    echo [ERROR] Build failed. Check the compiler messages above.
    echo.
    pause
    exit /b 1
)

echo.
echo [SUCCESS] Built build\rubiks_cube.exe
echo.

:: ---- 3. Choose how to run ---------------------------------------------
:menu
echo  1) Run 3D window
echo  2) Run console (terminal) mode
echo  3) Run the self-test program (63 checks)
echo  4) Quit
set "choice="
set /p choice=Choose 1, 2, 3 or 4: 

if "%choice%"=="1" (
    build\rubiks_cube.exe
    goto menu
)
if "%choice%"=="2" (
    build\rubiks_cube.exe --cli
    goto menu
)
if "%choice%"=="3" (
    "%CXX%" -std=c++14 -Wall -Iinclude tests/test_endsem.cpp src/Cubelet.cpp src/RubiksCube.cpp src/Algorithm.cpp src/Command.cpp src/MoveParser.cpp -o build/test_endsem.exe
    if errorlevel 1 ( echo [ERROR] Test build failed. ) else ( build\test_endsem.exe )
    goto menu
)
if "%choice%"=="4" goto end
echo Invalid choice.
goto menu

:end
endlocal
