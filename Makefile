# Makefile for Rubik's Cube 3D Simulator (Raylib + OOP C++)
CXX = C:/w64devkit/bin/g++.exe
CXXFLAGS = -std=c++14 -Wall -O2 -Iinclude
LDFLAGS = -Llib -lraylib -lopengl32 -lgdi32 -lwinmm
TARGET = build/rubiks_cube.exe
SRCS = src/Cubelet.cpp src/RubiksCube.cpp src/Algorithm.cpp src/Command.cpp src/MoveParser.cpp src/ConsoleApp.cpp src/CubeRenderer.cpp src/SimulatorApp.cpp src/main.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	@if not exist build mkdir build
	$(CXX) $(CXXFLAGS) $(SRCS) $(LDFLAGS) -o $(TARGET)
	@echo [SUCCESS] Built $(TARGET)

test:
	$(CXX) $(CXXFLAGS) tests/test_endsem.cpp src/Cubelet.cpp src/RubiksCube.cpp src/Algorithm.cpp src/Command.cpp src/MoveParser.cpp -o build/test_endsem.exe
	build/test_endsem.exe

clean:
	@if exist build rmdir /s /q build
	@echo Cleaned build directory.

.PHONY: all clean test
