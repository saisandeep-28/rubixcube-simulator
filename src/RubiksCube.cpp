#include "../include/RubiksCube.hpp"
#include "../include/Algorithm.hpp"
#include "../include/Exceptions.hpp"
#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

RubiksCube::RubiksCube() : m_moveCount(0) {
    initSolvedState();
}

// Deep copy: every cubelet is duplicated through its virtual clone() function,
// so a CornerCubelet stays a CornerCubelet (no slicing).
RubiksCube::RubiksCube(const RubiksCube& other)
    : m_history(other.m_history), m_moveCount(other.m_moveCount) {
    m_cubelets.reserve(other.m_cubelets.size());
    for (const auto& piece : other.m_cubelets) {
        m_cubelets.push_back(piece->clone());
    }
}

// Copy-and-swap assignment: strong exception safety
RubiksCube& RubiksCube::operator=(const RubiksCube& other) {
    if (this != &other) {
        RubiksCube copy(other);
        std::swap(m_cubelets, copy.m_cubelets);
        std::swap(m_history, copy.m_history);
        std::swap(m_moveCount, copy.m_moveCount);
    }
    return *this;
}

void RubiksCube::initSolvedState() {
    m_cubelets.clear();
    m_history.clear();
    m_moveCount = 0;

    // A 3x3x3 cube is formed by coordinates x, y, z in {-1, 0, 1}
    for (int x = -1; x <= 1; ++x) {
        for (int y = -1; y <= 1; ++y) {
            for (int z = -1; z <= 1; ++z) {
                // Skip the hidden internal central piece
                if (x == 0 && y == 0 && z == 0) continue;

                std::array<CubeColor, 6> faces;
                faces.fill(CubeColor::None);

                // Assign solved outer sticker colors based on position
                if (y == 1)  faces[static_cast<size_t>(Face::UP)]    = CubeColor::White;
                if (y == -1) faces[static_cast<size_t>(Face::DOWN)]  = CubeColor::Yellow;
                if (x == -1) faces[static_cast<size_t>(Face::LEFT)]  = CubeColor::Orange;
                if (x == 1)  faces[static_cast<size_t>(Face::RIGHT)] = CubeColor::Red;
                if (z == 1)  faces[static_cast<size_t>(Face::FRONT)] = CubeColor::Green;
                if (z == -1) faces[static_cast<size_t>(Face::BACK)]  = CubeColor::Blue;

                m_cubelets.push_back(Cubelet::create(Vector3Int(x, y, z), faces));
            }
        }
    }
}

const Cubelet* RubiksCube::findCubeletAt(int x, int y, int z) const {
    for (const auto& c : m_cubelets) {
        if (c->getPosition() == Vector3Int(x, y, z)) {
            return c.get();
        }
    }
    return nullptr;
}

Cubelet* RubiksCube::findCubeletAt(int x, int y, int z) {
    for (auto& c : m_cubelets) {
        if (c->getPosition() == Vector3Int(x, y, z)) {
            return c.get();
        }
    }
    return nullptr;
}

void RubiksCube::turn(Face face, Direction dir) {
    // Rotating a face affects only the 9 cubelets lying on that face plane
    for (auto& piece : m_cubelets) {
        Cubelet& cubelet = *piece;
        Vector3Int pos = cubelet.getPosition();

        switch (face) {
            case Face::UP:
                if (pos.y == 1) {
                    cubelet.rotateY(dir);
                }
                break;

            case Face::DOWN:
                if (pos.y == -1) {
                    // Viewing from bottom inverts apparent rotation sense relative to +Y
                    Direction d = (dir == Direction::CLOCKWISE) 
                                      ? Direction::COUNTER_CLOCKWISE 
                                      : Direction::CLOCKWISE;
                    cubelet.rotateY(d);
                }
                break;

            case Face::LEFT:
                if (pos.x == -1) {
                    // Viewing from left inverts apparent rotation sense relative to +X
                    Direction d = (dir == Direction::CLOCKWISE) 
                                      ? Direction::COUNTER_CLOCKWISE 
                                      : Direction::CLOCKWISE;
                    cubelet.rotateX(d);
                }
                break;

            case Face::RIGHT:
                if (pos.x == 1) {
                    cubelet.rotateX(dir);
                }
                break;

            case Face::FRONT:
                if (pos.z == 1) {
                    cubelet.rotateZ(dir);
                }
                break;

            case Face::BACK:
                if (pos.z == -1) {
                    // Viewing from back inverts apparent rotation sense relative to +Z
                    Direction d = (dir == Direction::CLOCKWISE) 
                                      ? Direction::COUNTER_CLOCKWISE 
                                      : Direction::CLOCKWISE;
                    cubelet.rotateZ(d);
                }
                break;
        }
    }

}

void RubiksCube::rotateFace(Face face, Direction dir) {
    turn(face, dir);
    m_history.push_back(Move(face, dir));
    m_moveCount++;
}

// Overload taking a Move object
void RubiksCube::rotateFace(const Move& move) {
    rotateFace(move.face, move.direction);
}

Move RubiksCube::undoLastMove() {
    if (m_history.empty()) {
        throw EmptyHistoryException("Nothing to undo: no moves have been made");
    }
    Move last = m_history.back();
    turn(last.face, (!last).direction);   // apply the inverse move
    m_history.pop_back();
    m_moveCount--;
    return last;
}

void RubiksCube::scramble(int moves) {
    static bool seeded = false;
    if (!seeded) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        seeded = true;
    }

    int lastFace = -1;   // sentinel: no previous face yet
    for (int i = 0; i < moves; ++i) {
        int faceIndex;
        // Avoid repeating the same face consecutively
        do {
            faceIndex = std::rand() % 6;
        } while (faceIndex == lastFace);
        lastFace = faceIndex;
        Face f = static_cast<Face>(faceIndex);

        Direction d = (std::rand() % 2 == 0) ? Direction::CLOCKWISE : Direction::COUNTER_CLOCKWISE;
        rotateFace(f, d);
    }
}

void RubiksCube::reset() {
    initSolvedState();
}

bool RubiksCube::isSolved() const {
    // Solved when every face grid is a single colour (equal to its centre sticker)
    const Face allFaces[6] = { Face::UP, Face::DOWN, Face::LEFT, Face::RIGHT, Face::FRONT, Face::BACK };
    for (Face f : allFaces) {
        Grid3<CubeColor> grid = getFaceGrid(f);
        if (!grid.allEqualTo(grid(1, 1))) {
            return false;
        }
    }
    return true;
}

int RubiksCube::getMoveCount() const {
    return m_moveCount;
}

const std::vector<Move>& RubiksCube::getHistory() const {
    return m_history;
}

const std::vector<std::unique_ptr<Cubelet>>& RubiksCube::getCubelets() const {
    return m_cubelets;
}

CubeColor RubiksCube::getStickerColor(Face face, int row, int col) const {
    // Map standard (row, col) grid coordinates [0..2] to 3D Cartesian coordinates
    int x = 0, y = 0, z = 0;

    switch (face) {
        case Face::UP: // y = 1; row: Back to Front (z: -1..1); col: Left to Right (x: -1..1)
            y = 1;
            z = -1 + row;
            x = -1 + col;
            break;

        case Face::DOWN: // y = -1; row: Front to Back (z: 1..-1); col: Left to Right (x: -1..1)
            y = -1;
            z = 1 - row;
            x = -1 + col;
            break;

        case Face::FRONT: // z = 1; row: Top to Bottom (y: 1..-1); col: Left to Right (x: -1..1)
            z = 1;
            y = 1 - row;
            x = -1 + col;
            break;

        case Face::BACK: // z = -1; row: Top to Bottom (y: 1..-1); col: Right to Left (x: 1..-1)
            z = -1;
            y = 1 - row;
            x = 1 - col;
            break;

        case Face::LEFT: // x = -1; row: Top to Bottom (y: 1..-1); col: Back to Front (z: -1..1)
            x = -1;
            y = 1 - row;
            z = -1 + col;
            break;

        case Face::RIGHT: // x = 1; row: Top to Bottom (y: 1..-1); col: Front to Back (z: 1..-1)
            x = 1;
            y = 1 - row;
            z = 1 - col;
            break;
    }

    const Cubelet* c = findCubeletAt(x, y, z);
    if (c == nullptr) {
        throw InvalidStateException("Missing cubelet while reading a sticker");
    }
    return c->getFaceColor(face);
}

Grid3<CubeColor> RubiksCube::getFaceGrid(Face face) const {
    Grid3<CubeColor> grid;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            grid(r, c) = getStickerColor(face, r, c);
        }
    }
    return grid;
}

bool RubiksCube::operator==(const RubiksCube& other) const {
    const Face allFaces[6] = { Face::UP, Face::DOWN, Face::LEFT, Face::RIGHT, Face::FRONT, Face::BACK };
    for (Face f : allFaces) {
        if (getFaceGrid(f) != other.getFaceGrid(f)) {
            return false;
        }
    }
    return true;
}

bool RubiksCube::operator!=(const RubiksCube& other) const {
    return !(*this == other);
}

RubiksCube& RubiksCube::operator<<(const Move& move) {
    rotateFace(move);
    return *this;   // returning *this allows chaining: cube << R << U
}

RubiksCube& RubiksCube::operator<<(const Algorithm& algorithm) {
    for (const Move& m : algorithm) {
        rotateFace(m);
    }
    return *this;
}

std::ostream& operator<<(std::ostream& os, const RubiksCube& cube) {
    cube.printNet(os);
    return os;
}

// ANSI color styling helper for the terminal net
static void printColorSquare(std::ostream& os, CubeColor c) {
    char ch = colorToChar(c);
    // Use ANSI background colors with bright text for clear visualization
    switch (c) {
        case CubeColor::White:
            os << "\033[97;47m " << ch << " \033[0m"; // White
            break;
        case CubeColor::Yellow:
            os << "\033[30;43m " << ch << " \033[0m"; // Yellow
            break;
        case CubeColor::Green:
            os << "\033[97;42m " << ch << " \033[0m"; // Green
            break;
        case CubeColor::Blue:
            os << "\033[97;44m " << ch << " \033[0m"; // Blue
            break;
        case CubeColor::Red:
            os << "\033[97;41m " << ch << " \033[0m"; // Red
            break;
        case CubeColor::Orange:
            os << "\033[97;45m " << ch << " \033[0m"; // Magenta/Orange
            break;
        default:
            os << " . ";
            break;
    }
}

void RubiksCube::printNet(std::ostream& os) const {
    const std::string pad = "         "; // 9 spaces indent for UP and DOWN

    os << "\n--- Rubik's Cube 2D Net Representation ---\n\n";

    // 1. UP Face (3 rows)
    for (int r = 0; r < 3; ++r) {
        os << pad;
        for (int c = 0; c < 3; ++c) {
            printColorSquare(os, getStickerColor(Face::UP, r, c));
        }
        if (r == 1) os << "   <- [U]p face (White)";
        os << "\n";
    }

    // 2. Middle band: LEFT, FRONT, RIGHT, BACK side-by-side
    for (int r = 0; r < 3; ++r) {
        // LEFT
        for (int c = 0; c < 3; ++c) printColorSquare(os, getStickerColor(Face::LEFT, r, c));
        os << " ";
        // FRONT
        for (int c = 0; c < 3; ++c) printColorSquare(os, getStickerColor(Face::FRONT, r, c));
        os << " ";
        // RIGHT
        for (int c = 0; c < 3; ++c) printColorSquare(os, getStickerColor(Face::RIGHT, r, c));
        os << " ";
        // BACK
        for (int c = 0; c < 3; ++c) printColorSquare(os, getStickerColor(Face::BACK, r, c));

        if (r == 1) os << "   <- [L]eft, [F]ront, [R]ight, [B]ack";
        os << "\n";
    }

    // 3. DOWN Face (3 rows)
    for (int r = 0; r < 3; ++r) {
        os << pad;
        for (int c = 0; c < 3; ++c) {
            printColorSquare(os, getStickerColor(Face::DOWN, r, c));
        }
        if (r == 1) os << "   <- [D]own face (Yellow)";
        os << "\n";
    }
    os << "-------------------------------------------\n";
}
