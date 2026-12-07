#include "../include/CubeRenderer.hpp"
#include <cmath>
#include <string>

// Undefine Raylib color macros that conflict with CubeColor enum values
#if defined(WHITE)
#undef WHITE
#endif
#if defined(YELLOW)
#undef YELLOW
#endif
#if defined(GREEN)
#undef GREEN
#endif
#if defined(BLUE)
#undef BLUE
#endif
#if defined(RED)
#undef RED
#endif
#if defined(ORANGE)
#undef ORANGE
#endif

CubeRenderer::CubeRenderer() 
    : m_cameraAngleH(0.75f), m_cameraAngleV(0.55f), m_cameraDistance(9.0f),
      m_autoSpin(false), m_spin360RemainingAngle(0.0f) {
    m_camera.position = { 0.0f, 0.0f, 0.0f };
    m_camera.target = { 0.0f, 0.0f, 0.0f };
    m_camera.up = { 0.0f, 1.0f, 0.0f };
    m_camera.fovy = 45.0f;
    m_camera.projection = CAMERA_PERSPECTIVE;

    // Define compact UI buttons (Screen size: 1120 x 740)
    // 1. Top-Right Exit button
    m_exitBtn = { 1120.0f - 105.0f, 12.0f, 90.0f, 36.0f };

    // 2. Compact Bottom Toolbar (Horizontally centered at bottom, height: 32px)
    // Total bar width: 120 + 10 + 110 + 10 + 125 + 10 + 130 = 515px
    float startX = (1120.0f - 515.0f) * 0.5f;
    float barY = 740.0f - 44.0f;

    m_scrambleBtn = { startX,                  barY, 120.0f, 32.0f };
    m_resetBtn    = { startX + 130.0f,         barY, 110.0f, 32.0f };
    m_spin360Btn  = { startX + 250.0f,         barY, 125.0f, 32.0f };
    m_autoSpinBtn = { startX + 385.0f,         barY, 130.0f, 32.0f };

    // 3. Left-side move panel: one row per face, [X] clockwise and [X'] anticlockwise
    for (int i = 0; i < 6; ++i) {
        float y = 118.0f + i * 40.0f;
        m_moveBtns[i * 2]     = { 15.0f, y, 60.0f, 34.0f };
        m_moveBtns[i * 2 + 1] = { 83.0f, y, 60.0f, 34.0f };
    }
    m_undoBtn = { 15.0f, 366.0f, 60.0f, 34.0f };
    m_redoBtn = { 83.0f, 366.0f, 60.0f, 34.0f };

    update(0.0f);
}

Color CubeRenderer::toRaylibColor(CubeColor color) const {
    if (color == CubeColor::White)  return Color{ 245, 245, 245, 255 };
    if (color == CubeColor::Yellow) return Color{ 255, 215, 0, 255 };
    if (color == CubeColor::Green)  return Color{ 20, 180, 50, 255 };
    if (color == CubeColor::Blue)   return Color{ 25, 110, 240, 255 };
    if (color == CubeColor::Red)    return Color{ 220, 25, 35, 255 };
    if (color == CubeColor::Orange) return Color{ 255, 125, 10, 255 };
    return Color{ 25, 25, 28, 255 };
}

void CubeRenderer::trigger360Spin() {
    const float TWO_PI = 6.28318530718f;
    m_spin360RemainingAngle = TWO_PI;
}

void CubeRenderer::toggleAutoSpin() {
    m_autoSpin = !m_autoSpin;
}

bool CubeRenderer::isAutoSpinning() const {
    return m_autoSpin;
}

void CubeRenderer::update(float dt) {
    // 1. One-shot 360-degree rotation animation
    if (m_spin360RemainingAngle > 0.0f) {
        float step = 4.0f * dt; // Smooth spin speed (~1.5s for full 360°)
        if (step > m_spin360RemainingAngle) step = m_spin360RemainingAngle;
        m_cameraAngleH += step;
        m_spin360RemainingAngle -= step;
    }

    // 2. Continuous 360-degree auto turntable spin
    if (m_autoSpin) {
        m_cameraAngleH += 0.8f * dt;
    }

    // 3. Arrow keys full 360° rotation (unrestricted tilt & orbit)
    if (IsKeyDown(KEY_LEFT)) {
        m_cameraAngleH -= 2.2f * dt;
    }
    if (IsKeyDown(KEY_RIGHT)) {
        m_cameraAngleH += 2.2f * dt;
    }
    if (IsKeyDown(KEY_UP)) {
        m_cameraAngleV += 2.0f * dt;
    }
    if (IsKeyDown(KEY_DOWN)) {
        m_cameraAngleV -= 2.0f * dt;
    }

    // 4. Mouse orbit drag (Left or Right button drag)
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        Vector2 mouse = GetMousePosition();
        // Ignore drag only if clicking directly on top-right buttons or bottom bar
        bool overTopRight = (mouse.x > 800.0f && mouse.y < 55.0f);
        bool overMovePanel = (mouse.x < 155.0f && mouse.y > 100.0f && mouse.y < 410.0f);
        bool overBottomBar = (mouse.y > 690.0f);

        if (!overTopRight && !overBottomBar && !overMovePanel) {
            Vector2 delta = GetMouseDelta();
            m_cameraAngleH -= delta.x * 0.007f;
            m_cameraAngleV += delta.y * 0.007f;
        }
    }

    // 5. Scroll wheel zoom
    float wheel = GetMouseWheelMove();
    if (wheel != 0.0f) {
        m_cameraDistance -= wheel * 0.8f;
        if (m_cameraDistance < 4.5f) m_cameraDistance = 4.5f;
        if (m_cameraDistance > 20.0f) m_cameraDistance = 20.0f;
    }

    // Keep angles within 2*PI range to prevent numerical overflow
    const float TWO_PI = 6.28318530718f;
    m_cameraAngleH = std::fmod(m_cameraAngleH, TWO_PI);
    m_cameraAngleV = std::fmod(m_cameraAngleV, TWO_PI);

    // Dynamic spherical coordinates allowing true 360° vertical upside-down tumbling
    float cosV = std::cos(m_cameraAngleV);
    float sinV = std::sin(m_cameraAngleV);
    float cosH = std::cos(m_cameraAngleH);
    float sinH = std::sin(m_cameraAngleH);

    m_camera.position.x = m_cameraDistance * cosV * sinH;
    m_camera.position.y = m_cameraDistance * sinV;
    m_camera.position.z = m_cameraDistance * cosV * cosH;
    m_camera.target = { 0.0f, 0.0f, 0.0f };

    // Dynamic up vector ensures smooth camera rendering across poles and upside down
    m_camera.up.x = -sinH * sinV;
    m_camera.up.y = cosV;
    m_camera.up.z = -cosH * sinV;
}

bool CubeRenderer::drawButton(Rectangle rect, const char* text, Color baseColor, Color hoverColor, int fontSize) const {
    Vector2 mouse = GetMousePosition();
    bool isHover = CheckCollisionPointRec(mouse, rect);
    Color col = isHover ? hoverColor : baseColor;

    DrawRectangleRounded(rect, 0.25f, 4, col);
    DrawRectangleRoundedLines(rect, 0.25f, 4, 1.2f, isHover ? RAYWHITE : Color{ 70, 85, 110, 255 });

    int textW = MeasureText(text, fontSize);
    int textX = static_cast<int>(rect.x + (rect.width - textW) / 2.0f);
    int textY = static_cast<int>(rect.y + (rect.height - fontSize) / 2.0f);

    DrawText(text, textX, textY, fontSize, RAYWHITE);
    return isHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool CubeRenderer::isExitClicked() const {
    return CheckCollisionPointRec(GetMousePosition(), m_exitBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool CubeRenderer::isScrambleClicked() const {
    return CheckCollisionPointRec(GetMousePosition(), m_scrambleBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool CubeRenderer::isResetClicked() const {
    return CheckCollisionPointRec(GetMousePosition(), m_resetBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool CubeRenderer::isSpin360Clicked() const {
    return CheckCollisionPointRec(GetMousePosition(), m_spin360Btn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool CubeRenderer::isAutoSpinClicked() const {
    return CheckCollisionPointRec(GetMousePosition(), m_autoSpinBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool CubeRenderer::isUndoClicked() const {
    return CheckCollisionPointRec(GetMousePosition(), m_undoBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool CubeRenderer::isRedoClicked() const {
    return CheckCollisionPointRec(GetMousePosition(), m_redoBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

int CubeRenderer::getClickedMove() const {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return -1;
    Vector2 mouse = GetMousePosition();
    for (int i = 0; i < 12; ++i) {
        if (CheckCollisionPointRec(mouse, m_moveBtns[i])) return i;
    }
    return -1;
}

void CubeRenderer::drawCubelet(const Cubelet& cubelet) const {
    Vector3Int logicalPos = cubelet.getPosition();
    Vector3 pos = {
        logicalPos.x * m_spacing,
        logicalPos.y * m_spacing,
        logicalPos.z * m_spacing
    };

    // Draw dark cubelet core plastic body
    Color bodyColor = { 28, 28, 32, 255 };
    Color edgeColor = { 10, 10, 12, 255 };
    DrawCube(pos, m_cubeletSize, m_cubeletSize, m_cubeletSize, bodyColor);
    DrawCubeWires(pos, m_cubeletSize, m_cubeletSize, m_cubeletSize, edgeColor);

    float stickerW = m_cubeletSize - m_stickerMargin * 2.0f;
    float halfSize = m_cubeletSize * 0.5f;
    float halfThick = m_stickerThickness * 0.5f;

    // Draw colored sticker quads on exposed faces
    if (cubelet.hasFace(Face::UP)) {
        Vector3 sPos = { pos.x, pos.y + halfSize + halfThick, pos.z };
        DrawCube(sPos, stickerW, m_stickerThickness, stickerW, toRaylibColor(cubelet.getFaceColor(Face::UP)));
    }
    if (cubelet.hasFace(Face::DOWN)) {
        Vector3 sPos = { pos.x, pos.y - halfSize - halfThick, pos.z };
        DrawCube(sPos, stickerW, m_stickerThickness, stickerW, toRaylibColor(cubelet.getFaceColor(Face::DOWN)));
    }
    if (cubelet.hasFace(Face::FRONT)) {
        Vector3 sPos = { pos.x, pos.y, pos.z + halfSize + halfThick };
        DrawCube(sPos, stickerW, stickerW, m_stickerThickness, toRaylibColor(cubelet.getFaceColor(Face::FRONT)));
    }
    if (cubelet.hasFace(Face::BACK)) {
        Vector3 sPos = { pos.x, pos.y, pos.z - halfSize - halfThick };
        DrawCube(sPos, stickerW, stickerW, m_stickerThickness, toRaylibColor(cubelet.getFaceColor(Face::BACK)));
    }
    if (cubelet.hasFace(Face::RIGHT)) {
        Vector3 sPos = { pos.x + halfSize + halfThick, pos.y, pos.z };
        DrawCube(sPos, m_stickerThickness, stickerW, stickerW, toRaylibColor(cubelet.getFaceColor(Face::RIGHT)));
    }
    if (cubelet.hasFace(Face::LEFT)) {
        Vector3 sPos = { pos.x - halfSize - halfThick, pos.y, pos.z };
        DrawCube(sPos, m_stickerThickness, stickerW, stickerW, toRaylibColor(cubelet.getFaceColor(Face::LEFT)));
    }
}

void CubeRenderer::drawHUD(const RubiksCube& cube) const {
    Color hudWhite = Color{ 245, 245, 245, 255 };
    Color hudSky   = Color{ 102, 191, 255, 255 };

    // =========================================================================
    // 1. TOP-LEFT: Compact Title & Move Counter
    // =========================================================================
    Rectangle titleBox = { 15.0f, 12.0f, 290.0f, 36.0f };
    DrawRectangleRounded(titleBox, 0.25f, 4, Color{ 15, 18, 25, 210 });
    DrawRectangleRoundedLines(titleBox, 0.25f, 4, 1.2f, Color{ 55, 70, 95, 255 });

    DrawText("Rubik's Cube 3D", 26, 20, 16, hudWhite);
    std::string movesStr = "| Moves: " + std::to_string(cube.getMoveCount());
    DrawText(movesStr.c_str(), 175, 20, 15, hudSky);

    // Subtle single-line keyboard hint
    DrawText("Keyboard: [U] [D] [L] [R] [F] [B]  |  SHIFT or CTRL + key = anticlockwise (R')  |  [Z] undo  [X] redo", 18, 54, 12, Color{ 180, 195, 215, 240 });

    // Move panel: clockwise (left column) and anticlockwise (right column)
    const char* cw[6]  = { "U", "D", "L", "R", "F", "B" };
    const char* ccw[6] = { "U'", "D'", "L'", "R'", "F'", "B'" };
    DrawText("Clockwise", 18, 100, 11, Color{ 180, 195, 215, 240 });
    DrawText("Anticlockwise", 80, 100, 11, Color{ 180, 195, 215, 240 });
    for (int i = 0; i < 6; ++i) {
        drawButton(m_moveBtns[i * 2],     cw[i],  Color{ 35, 75, 140, 230 },  Color{ 55, 110, 205, 255 }, 16);
        drawButton(m_moveBtns[i * 2 + 1], ccw[i], Color{ 120, 55, 130, 230 }, Color{ 165, 80, 180, 255 }, 16);
    }

    drawButton(m_undoBtn, "Undo (Z)", Color{ 150, 100, 30, 230 }, Color{ 200, 140, 45, 255 }, 13);
    drawButton(m_redoBtn, "Redo (X)", Color{ 30, 120, 120, 230 }, Color{ 45, 165, 165, 255 }, 13);

    // =========================================================================
    // 2. TOP-RIGHT: Solved Status Badge & Exit Button
    // =========================================================================
    bool solved = cube.isSolved();
    Rectangle statusBadge = { 1120.0f - 295.0f, 12.0f, 180.0f, 36.0f };
    Color badgeBg = solved ? Color{ 25, 140, 50, 230 } : Color{ 180, 35, 35, 230 };
    DrawRectangleRounded(statusBadge, 0.25f, 4, badgeBg);
    DrawRectangleRoundedLines(statusBadge, 0.25f, 4, 1.2f, RAYWHITE);

    const char* statusText = solved ? "STATUS: SOLVED" : "STATUS: UNSOLVED";
    int sw = MeasureText(statusText, 15);
    DrawText(statusText, static_cast<int>(statusBadge.x + (statusBadge.width - sw) / 2.0f), 22, 15, hudWhite);

    // [X] EXIT Button
    drawButton(m_exitBtn, "[X] EXIT", Color{ 190, 30, 40, 255 }, Color{ 235, 50, 60, 255 }, 15);

    // =========================================================================
    // 3. BOTTOM: Compact Toolbar (Floating at bottom edge, 0% cube obstruction)
    // =========================================================================
    drawButton(m_scrambleBtn, "Scramble (S)", Color{ 30, 120, 65, 230 }, Color{ 45, 165, 85, 255 }, 13);
    drawButton(m_resetBtn, "Reset (Enter)", Color{ 130, 95, 25, 230 }, Color{ 180, 135, 30, 255 }, 13);
    drawButton(m_spin360Btn, "360° Spin (T)", Color{ 35, 75, 140, 230 }, Color{ 55, 110, 205, 255 }, 13);

    const char* autoText = m_autoSpin ? "Auto 360°: ON" : "Auto 360°: OFF";
    Color autoCol = m_autoSpin ? Color{ 0, 145, 135, 240 } : Color{ 45, 55, 75, 230 };
    drawButton(m_autoSpinBtn, autoText, autoCol, Color{ 20, 175, 165, 255 }, 13);

    // Minimal hint banner above the bottom bar
    DrawText("Drag mouse or Arrow Keys to freely tilt & rotate 360° upside down | Scroll to zoom | ESC to exit",
             270, 740 - 64, 11, Color{ 140, 155, 175, 200 });
}

void CubeRenderer::render(const RubiksCube& cube) const {
    BeginDrawing();
    ClearBackground(Color{ 18, 20, 26, 255 });

    // 3D Scene Rendering
    BeginMode3D(m_camera);
    for (const auto& cubelet : cube.getCubelets()) {   // unique_ptr<Cubelet>
        drawCubelet(*cubelet);
    }
    EndMode3D();

    // 2D Non-intrusive HUD Rendering
    drawHUD(cube);

    EndDrawing();
}
