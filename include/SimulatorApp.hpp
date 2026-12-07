#ifndef SIMULATORAPP_HPP
#define SIMULATORAPP_HPP

#include "RubiksCube.hpp"
#include "CubeRenderer.hpp"
#include "Command.hpp"

/**
 * ============================================================================
 * Class: SimulatorApp
 * OOP Concept: Composition ("Has-A"), Application Controller (MVC Controller).
 * 
 * Description:
 * Manages the application lifecycle:
 * - Window initialization and termination
 * - Event loop and frame rate control
 * - Keyboard input dispatching (U, D, L, R, F, B + Shift/Ctrl, Z undo, X redo)
 * - End-sem: every action is a Command object run by a CommandManager (undo/redo)
 * - Camera updates with unrestricted 360-degree rotation (including upside-down tilt)
 * ============================================================================
 */
class SimulatorApp {
private:
    RubiksCube m_cube;
    CommandManager m_manager;   // declared after m_cube: it holds a reference to it
    CubeRenderer m_renderer;

    const int m_screenWidth = 1120;
    const int m_screenHeight = 740;
    const char* m_title = "Rubik's Cube 3D Simulator - College OOP in C++";

    bool m_shouldExit;

    void handleInput();

public:
    SimulatorApp();
    ~SimulatorApp();

    void run();
};

#endif // SIMULATORAPP_HPP
