#include "../include/Cubelet.hpp"
#include "../include/Exceptions.hpp"
#include <sstream>

// Helper: position as text for error messages
static std::string toString(const Vector3Int& v) {
    std::ostringstream out;
    out << v;
    return out.str();
}

// Helper to cast Face enum to array index
static inline size_t toIdx(Face f) {
    return static_cast<size_t>(f);
}

// Protected constructor used by the derived classes
Cubelet::Cubelet(Vector3Int pos, const std::array<CubeColor, 6>& faces)
    : m_position(pos), m_faces(faces) {
}

// Factory method: the number of non-zero coordinates decides the piece type
std::unique_ptr<Cubelet> Cubelet::create(Vector3Int pos, const std::array<CubeColor, 6>& faces) {
    int nonZero = (pos.x != 0) + (pos.y != 0) + (pos.z != 0);
    switch (nonZero) {
        case 3: return std::make_unique<CornerCubelet>(pos, faces);
        case 2: return std::make_unique<EdgeCubelet>(pos, faces);
        case 1: return std::make_unique<CenterCubelet>(pos, faces);
        default:
            throw InvalidStateException("No visible piece can exist at position " + toString(pos));
    }
}

std::string Cubelet::describe() const {
    std::ostringstream out;
    out << getTypeName() << " at " << m_position << " with " << getStickerCount() << " sticker(s) [";
    bool first = true;
    for (size_t i = 0; i < m_faces.size(); ++i) {
        if (m_faces[i] == CubeColor::None) continue;
        if (!first) out << " ";
        out << colorToChar(m_faces[i]);
        first = false;
    }
    out << "]";
    return out.str();
}

Vector3Int Cubelet::getPosition() const {
    return m_position;
}

CubeColor Cubelet::getFaceColor(Face face) const {
    return m_faces[toIdx(face)];
}

bool Cubelet::hasFace(Face face) const {
    return m_faces[toIdx(face)] != CubeColor::None;
}

bool Cubelet::operator==(const Cubelet& other) const {
    return m_position == other.m_position && m_faces == other.m_faces;
}

bool Cubelet::operator!=(const Cubelet& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Cubelet& cubelet) {
    return os << cubelet.describe();
}

void Cubelet::rotateX(Direction dir) {
    // Rotation around X axis affects Y and Z coordinates
    int oldY = m_position.y;
    int oldZ = m_position.z;

    auto oldFaces = m_faces;
    const size_t UP_IDX    = toIdx(Face::UP);
    const size_t DOWN_IDX  = toIdx(Face::DOWN);
    const size_t FRONT_IDX = toIdx(Face::FRONT);
    const size_t BACK_IDX  = toIdx(Face::BACK);

    if (dir == Direction::CLOCKWISE) {
        // Looking from +X: Y -> -Z, Z -> Y is CCW; standard CW from +X is Y -> Z, Z -> -Y
        m_position.y = oldZ;
        m_position.z = -oldY;

        // UP -> BACK -> DOWN -> FRONT -> UP
        m_faces[BACK_IDX]  = oldFaces[UP_IDX];
        m_faces[DOWN_IDX]  = oldFaces[BACK_IDX];
        m_faces[FRONT_IDX] = oldFaces[DOWN_IDX];
        m_faces[UP_IDX]    = oldFaces[FRONT_IDX];
    } else {
        // Counter-Clockwise
        m_position.y = -oldZ;
        m_position.z = oldY;

        // UP -> FRONT -> DOWN -> BACK -> UP
        m_faces[FRONT_IDX] = oldFaces[UP_IDX];
        m_faces[DOWN_IDX]  = oldFaces[FRONT_IDX];
        m_faces[BACK_IDX]  = oldFaces[DOWN_IDX];
        m_faces[UP_IDX]    = oldFaces[BACK_IDX];
    }
}

void Cubelet::rotateY(Direction dir) {
    // Rotation around Y axis affects X and Z coordinates
    int oldX = m_position.x;
    int oldZ = m_position.z;

    auto oldFaces = m_faces;
    const size_t LEFT_IDX  = toIdx(Face::LEFT);
    const size_t RIGHT_IDX = toIdx(Face::RIGHT);
    const size_t FRONT_IDX = toIdx(Face::FRONT);
    const size_t BACK_IDX  = toIdx(Face::BACK);

    if (dir == Direction::CLOCKWISE) {
        // Looking from +Y down: +Z (Front) goes to -X (Left), etc.
        m_position.x = -oldZ;
        m_position.z = oldX;

        // BACK -> RIGHT -> FRONT -> LEFT -> BACK
        m_faces[RIGHT_IDX] = oldFaces[BACK_IDX];
        m_faces[FRONT_IDX] = oldFaces[RIGHT_IDX];
        m_faces[LEFT_IDX]  = oldFaces[FRONT_IDX];
        m_faces[BACK_IDX]  = oldFaces[LEFT_IDX];
    } else {
        // Counter-Clockwise
        m_position.x = oldZ;
        m_position.z = -oldX;

        // BACK -> LEFT -> FRONT -> RIGHT -> BACK
        m_faces[LEFT_IDX]  = oldFaces[BACK_IDX];
        m_faces[FRONT_IDX] = oldFaces[LEFT_IDX];
        m_faces[RIGHT_IDX] = oldFaces[FRONT_IDX];
        m_faces[BACK_IDX]  = oldFaces[RIGHT_IDX];
    }
}

void Cubelet::rotateZ(Direction dir) {
    // Rotation around Z axis affects X and Y coordinates
    int oldX = m_position.x;
    int oldY = m_position.y;

    auto oldFaces = m_faces;
    const size_t UP_IDX    = toIdx(Face::UP);
    const size_t DOWN_IDX  = toIdx(Face::DOWN);
    const size_t LEFT_IDX  = toIdx(Face::LEFT);
    const size_t RIGHT_IDX = toIdx(Face::RIGHT);

    if (dir == Direction::CLOCKWISE) {
        // Looking from +Z: +Y (UP) goes to +X (RIGHT)
        m_position.x = oldY;
        m_position.y = -oldX;

        // UP -> RIGHT -> DOWN -> LEFT -> UP
        m_faces[RIGHT_IDX] = oldFaces[UP_IDX];
        m_faces[DOWN_IDX]  = oldFaces[RIGHT_IDX];
        m_faces[LEFT_IDX]  = oldFaces[DOWN_IDX];
        m_faces[UP_IDX]    = oldFaces[LEFT_IDX];
    } else {
        // Counter-Clockwise
        m_position.x = -oldY;
        m_position.y = oldX;

        // UP -> LEFT -> DOWN -> RIGHT -> UP
        m_faces[LEFT_IDX]  = oldFaces[UP_IDX];
        m_faces[DOWN_IDX]  = oldFaces[LEFT_IDX];
        m_faces[RIGHT_IDX] = oldFaces[DOWN_IDX];
        m_faces[UP_IDX]    = oldFaces[RIGHT_IDX];
    }
}
