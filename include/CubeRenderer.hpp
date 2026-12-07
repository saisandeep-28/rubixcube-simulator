#ifndef CUBERENDERER_HPP
#define CUBERENDERER_HPP

#include "raylib.h"
#include "Types.hpp"
#include "RubiksCube.hpp"

/**
 * ============================================================================
 * Class: CubeRenderer
 * OOP Concept: Separation of Concerns (View in MVC), Abstraction.
 * 
 * Description:
 * Manages 3D visualization and minimalist UI using Raylib:
 * - Full 360° Spherical Orbit Camera (mouse drag, scroll zoom, arrows, full upside-down tilt)
 * - 3D Cubelet and colored sticker geometry rendering (unobstructed central view)
 * - Sleek, compact on-screen buttons (Exit, Scramble, Reset, 360° Spin, Auto-Spin)
 * - Non-intrusive status and telemetry HUD.
 * ============================================================================
 */
class CubeRenderer {
private:
    Camera3D m_camera;
    float m_cameraAngleH;    // Horizontal orbit angle (radians, unlimited 360°)
    float m_cameraAngleV;    // Vertical pitch angle (radians, full 360° upside-down)
    float m_cameraDistance;  // Distance from cube center

    // 360-degree rotation features
    bool m_autoSpin;               // Continuous 360° turntable spin
    float m_spin360RemainingAngle; // Remaining angle for one-click 360° spin

    // Geometry parameters
    const float m_cubeletSize = 1.0f;
    const float m_spacing = 1.06f;
    const float m_stickerThickness = 0.02f;
    const float m_stickerMargin = 0.12f;

    // Compact on-screen button hitboxes (minimal footprint)
    Rectangle m_exitBtn;
    Rectangle m_scrambleBtn;
    Rectangle m_resetBtn;
    Rectangle m_spin360Btn;
    Rectangle m_autoSpinBtn;

    // On-screen move buttons: index = faceIndex*2 + (0 clockwise | 1 anticlockwise)
    // Face order: U, D, L, R, F, B
    Rectangle m_moveBtns[12];

    // End-sem: undo and redo buttons (below the move panel)
    Rectangle m_undoBtn;
    Rectangle m_redoBtn;

    // Convert domain CubeColor to Raylib Color
    Color toRaylibColor(CubeColor color) const;

    // Draw individual 3D cubelet and its colored face stickers
    void drawCubelet(const Cubelet& cubelet) const;

    // Draw compact button helper
    bool drawButton(Rectangle rect, const char* text, Color baseColor, Color hoverColor, int fontSize = 13) const;

    // Draw sleek non-intrusive HUD (clean & unobstructed)
    void drawHUD(const RubiksCube& cube) const;

public:
    CubeRenderer();

    // Updates camera with unrestricted 360° vertical and horizontal orbit
    void update(float dt);

    // 360° spin controls
    void trigger360Spin();
    void toggleAutoSpin();
    bool isAutoSpinning() const;

    // UI Click query methods
    bool isExitClicked() const;
    bool isScrambleClicked() const;
    bool isResetClicked() const;
    bool isSpin360Clicked() const;
    bool isAutoSpinClicked() const;
    bool isUndoClicked() const;
    bool isRedoClicked() const;

    // Returns 0..11 for a clicked move button (see m_moveBtns), or -1 if none
    int getClickedMove() const;

    // Renders the full 3D scene and unobtrusive HUD
    void render(const RubiksCube& cube) const;
};

#endif // CUBERENDERER_HPP
