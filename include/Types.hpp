#ifndef TYPES_HPP
#define TYPES_HPP

#include <string>
#include <iostream>

/**
 * ============================================================================
 * Project: Rubik's Cube Simulator in C++ (OOP Viva & College Project)
 * File: Types.hpp
 * Description: Common data structures, enumerations, and vector math helpers.
 * OOP Concept: Strong Typing, Scoped Enums, and Value Semantics.
 * Note: PascalCase used for enum items to adhere to C++ Core Guidelines and
 *       prevent preprocessor collisions with Raylib C macros.
 * ============================================================================
 */

// Strongly typed enum representing the physical sticker colors
enum class CubeColor {
    White,   // Standard UP face
    Yellow,  // Standard DOWN face
    Green,   // Standard FRONT face
    Blue,    // Standard BACK face
    Red,     // Standard RIGHT face
    Orange,  // Standard LEFT face
    None     // Internal, hidden faces
};

// Strongly typed enum representing the 6 outer faces of the Rubik's Cube
enum class Face {
    UP,      // +Y axis
    DOWN,    // -Y axis
    LEFT,    // -X axis
    RIGHT,   // +X axis
    FRONT,   // +Z axis
    BACK     // -Z axis
};

// Strongly typed enum representing rotation direction
enum class Direction {
    CLOCKWISE,
    COUNTER_CLOCKWISE
};

// Discrete 3D integer coordinate representing a cubelet's position
struct Vector3Int {
    int x;
    int y;
    int z;

    Vector3Int() : x(0), y(0), z(0) {}
    Vector3Int(int px, int py, int pz) : x(px), y(py), z(pz) {}

    bool operator==(const Vector3Int& other) const {
        return x == other.x && y == other.y && z == other.z;
    }

    bool operator!=(const Vector3Int& other) const {
        return !(*this == other);
    }

    // ---- End-sem extension: arithmetic operator overloading ----
    Vector3Int operator+(const Vector3Int& other) const {
        return Vector3Int(x + other.x, y + other.y, z + other.z);
    }

    Vector3Int operator-(const Vector3Int& other) const {
        return Vector3Int(x - other.x, y - other.y, z - other.z);
    }

    // Unary minus: the point opposite through the origin
    Vector3Int operator-() const {
        return Vector3Int(-x, -y, -z);
    }

    Vector3Int& operator+=(const Vector3Int& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};

// Encapsulates a single cube move (Face + Direction)
struct Move {
    Face face;
    Direction direction;

    Move(Face f, Direction d) : face(f), direction(d) {}

    std::string toNotation() const {
        std::string s;
        switch (face) {
            case Face::UP:    s = "U"; break;
            case Face::DOWN:  s = "D"; break;
            case Face::LEFT:  s = "L"; break;
            case Face::RIGHT: s = "R"; break;
            case Face::FRONT: s = "F"; break;
            case Face::BACK:  s = "B"; break;
        }
        if (direction == Direction::COUNTER_CLOCKWISE) {
            s += "'";
        }
        return s;
    }

    // ---- End-sem extension ----
    bool operator==(const Move& other) const {
        return face == other.face && direction == other.direction;
    }

    bool operator!=(const Move& other) const {
        return !(*this == other);
    }

    // Logical-not operator is overloaded to mean "the inverse move": !R gives R'
    Move operator!() const {
        return Move(face, direction == Direction::CLOCKWISE
                              ? Direction::COUNTER_CLOCKWISE
                              : Direction::CLOCKWISE);
    }
};

inline char colorToChar(CubeColor c) {
    switch (c) {
        case CubeColor::White:  return 'W';
        case CubeColor::Yellow: return 'Y';
        case CubeColor::Green:  return 'G';
        case CubeColor::Blue:   return 'B';
        case CubeColor::Red:    return 'R';
        case CubeColor::Orange: return 'O';
        case CubeColor::None:   return '.';
    }
    return '?';
}

inline std::string colorToString(CubeColor c) {
    switch (c) {
        case CubeColor::White:  return "White";
        case CubeColor::Yellow: return "Yellow";
        case CubeColor::Green:  return "Green";
        case CubeColor::Blue:   return "Blue";
        case CubeColor::Red:    return "Red";
        case CubeColor::Orange: return "Orange";
        case CubeColor::None:   return "None";
    }
    return "Unknown";
}

inline std::string faceToString(Face f) {
    switch (f) {
        case Face::UP:    return "UP";
        case Face::DOWN:  return "DOWN";
        case Face::LEFT:  return "LEFT";
        case Face::RIGHT: return "RIGHT";
        case Face::FRONT: return "FRONT";
        case Face::BACK:  return "BACK";
    }
    return "UNKNOWN";
}

// ---- End-sem extension: stream insertion operators (non-member overloads) ----
inline std::ostream& operator<<(std::ostream& os, const Vector3Int& v) {
    return os << "(" << v.x << ", " << v.y << ", " << v.z << ")";
}

inline std::ostream& operator<<(std::ostream& os, const Move& m) {
    return os << m.toNotation();
}

inline std::ostream& operator<<(std::ostream& os, Face f) {
    return os << faceToString(f);
}

inline std::ostream& operator<<(std::ostream& os, CubeColor c) {
    return os << colorToChar(c);
}

inline std::ostream& operator<<(std::ostream& os, Direction d) {
    return os << (d == Direction::CLOCKWISE ? "CLOCKWISE" : "COUNTER_CLOCKWISE");
}

#endif // TYPES_HPP
