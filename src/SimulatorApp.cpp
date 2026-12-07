#include "../include/SimulatorApp.hpp"
#include "../include/Exceptions.hpp"
#include "raylib.h"
#include <memory>

SimulatorApp::SimulatorApp() 
    : m_manager(m_cube), m_shouldExit(false) {
    // Enable 4x Multi-Sample Anti-Aliasing for crisp 3D edges
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(m_screenWidth, m_screenHeight, m_title);
    SetTargetFPS(60);
}

SimulatorApp::~SimulatorApp() {
    CloseWindow();
}

void SimulatorApp::handleInput() {
    // 1. Exit trigger: Clicking [X] EXIT button OR pressing ESC key
    if (m_renderer.isExitClicked() || IsKeyPressed(KEY_ESCAPE)) {
        m_shouldExit = true;
        return;
    }

    // 2. 360-degree rotation triggers:
    // One-click 360° spin: Button or key 'T'
    if (m_renderer.isSpin360Clicked() || IsKeyPressed(KEY_T)) {
        m_renderer.trigger360Spin();
    }
    // Auto 360° turntable spin: Button or key 'A'
    if (m_renderer.isAutoSpinClicked() || IsKeyPressed(KEY_A)) {
        m_renderer.toggleAutoSpin();
    }

    // 3. Scramble trigger: Button, key 'S', or SPACE
    if (m_renderer.isScrambleClicked() || IsKeyPressed(KEY_S) || IsKeyPressed(KEY_SPACE)) {
        m_manager.execute(std::make_unique<ScrambleCommand>(20));
    }

    // 4. Reset trigger: Button, ENTER, or BACKSPACE
    if (m_renderer.isResetClicked() || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_BACKSPACE)) {
        m_manager.reset();
    }

    // 4b. Undo / Redo (end-sem): button or keys Z / X. An empty history is not an
    //     error for the user, so the exception is caught and ignored here.
    try {
        if (m_renderer.isUndoClicked() || IsKeyPressed(KEY_Z)) {
            m_manager.undo();
        }
        if (m_renderer.isRedoClicked() || IsKeyPressed(KEY_X)) {
            m_manager.redo();
        }
    } catch (const EmptyHistoryException&) {
        // nothing to undo or redo
    }

    // 5. Dedicated Keyboard Face Rotations:
    // Holding SHIFT produces Counter-Clockwise turns (e.g. Shift + U = U')
    // SHIFT or CTRL held = anticlockwise
    bool isShift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT) ||
                   IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
    Direction dir = isShift ? Direction::COUNTER_CLOCKWISE : Direction::CLOCKWISE;

    // On-screen move buttons (face order U, D, L, R, F, B; odd index = anticlockwise)
    int clicked = m_renderer.getClickedMove();
    if (clicked >= 0) {
        static const Face faces[6] = { Face::UP, Face::DOWN, Face::LEFT, Face::RIGHT, Face::FRONT, Face::BACK };
        Direction clickDir = (clicked % 2 == 0) ? Direction::CLOCKWISE : Direction::COUNTER_CLOCKWISE;
        m_manager.execute(std::make_unique<FaceTurnCommand>(Move(faces[clicked / 2], clickDir)));
    } else if (IsKeyPressed(KEY_U)) {
        m_manager.execute(std::make_unique<FaceTurnCommand>(Move(Face::UP, dir)));
    } else if (IsKeyPressed(KEY_D)) {
        m_manager.execute(std::make_unique<FaceTurnCommand>(Move(Face::DOWN, dir)));
    } else if (IsKeyPressed(KEY_L)) {
        m_manager.execute(std::make_unique<FaceTurnCommand>(Move(Face::LEFT, dir)));
    } else if (IsKeyPressed(KEY_R)) {
        m_manager.execute(std::make_unique<FaceTurnCommand>(Move(Face::RIGHT, dir)));
    } else if (IsKeyPressed(KEY_F)) {
        m_manager.execute(std::make_unique<FaceTurnCommand>(Move(Face::FRONT, dir)));
    } else if (IsKeyPressed(KEY_B)) {
        m_manager.execute(std::make_unique<FaceTurnCommand>(Move(Face::BACK, dir)));
    }
}

void SimulatorApp::run() {
    while (!WindowShouldClose() && !m_shouldExit) {
        float dt = GetFrameTime();
        handleInput();
        m_renderer.update(dt);
        m_renderer.render(m_cube);
    }
}
