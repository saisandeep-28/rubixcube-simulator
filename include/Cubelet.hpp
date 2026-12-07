#ifndef CUBELET_HPP
#define CUBELET_HPP

#include "Types.hpp"
#include <array>
#include <memory>
#include <string>

/**
 * ============================================================================
 * Class: Cubelet (abstract base class) and its derived classes
 * Mid-sem concepts kept : Encapsulation, Abstraction, Invariant Management.
 * End-sem concepts added: Inheritance, Abstract Classes, Pure Virtual
 *                         Functions, Runtime Polymorphism, Virtual Destructor,
 *                         Virtual Copy ("clone"), Factory Method, operator
 *                         overloading (==, !=, <<).
 *
 * Hierarchy:
 *            Cubelet  (abstract)
 *           /    |    \
 *   CornerCubelet EdgeCubelet CenterCubelet
 *
 * Description:
 * Cubelet still stores the position and six sticker colours and still knows how
 * to rotate itself. What changed is that the kind of piece (corner, edge or
 * centre) is now expressed through derived classes and virtual functions
 * instead of an if/else on coordinates. RubiksCube stores base-class pointers
 * (std::unique_ptr<Cubelet>), so calls such as piece->getTypeName() are bound
 * at run time to the correct derived version.
 * ============================================================================
 */
class Cubelet {
private:
    Vector3Int m_position;             // Position (x, y, z) where each in {-1, 0, 1}
    std::array<CubeColor, 6> m_faces;  // Colour on each face (UP, DOWN, LEFT, RIGHT, FRONT, BACK)

protected:
    // Protected constructor: only derived classes can build the base part.
    Cubelet(Vector3Int pos, const std::array<CubeColor, 6>& faces);

    // Protected copy operations: stop accidental object slicing of a Cubelet.
    // Copies are made through the virtual clone() function instead.
    Cubelet(const Cubelet& other) = default;
    Cubelet& operator=(const Cubelet& other) = default;

public:
    // Virtual destructor: deleting a derived piece through a Cubelet pointer is safe.
    virtual ~Cubelet() = default;

    // Factory method: chooses the correct derived class from the position.
    // Throws InvalidStateException for a position that is not a valid piece.
    static std::unique_ptr<Cubelet> create(Vector3Int pos, const std::array<CubeColor, 6>& faces);

    // ---- Pure virtual functions: every concrete piece MUST supply these ----
    virtual std::unique_ptr<Cubelet> clone() const = 0;
    virtual std::string getTypeName() const = 0;
    virtual int getStickerCount() const = 0;

    // ---- Virtual functions with a default: derived classes override ----
    virtual bool isCorner() const { return false; }
    virtual bool isEdge() const { return false; }
    virtual bool isCenter() const { return false; }

    // Template-method style: builds text from the virtual getTypeName()
    virtual std::string describe() const;

    // Getters - const correctness
    Vector3Int getPosition() const;
    CubeColor getFaceColor(Face face) const;
    bool hasFace(Face face) const;

    // Rotations around primary axes (same for every piece, so not virtual)
    void rotateX(Direction dir);
    void rotateY(Direction dir);
    void rotateZ(Direction dir);

    // Operator overloading: two cubelets are equal when position and stickers match
    bool operator==(const Cubelet& other) const;
    bool operator!=(const Cubelet& other) const;
};

// Non-member operator<<: prints describe(), which dispatches virtually
std::ostream& operator<<(std::ostream& os, const Cubelet& cubelet);

// ----------------------------------------------------------------------------
// Derived classes (single inheritance, public). 'final' forbids further
// derivation; 'override' makes the compiler check the base signature.
// ----------------------------------------------------------------------------
class CornerCubelet final : public Cubelet {
public:
    CornerCubelet(Vector3Int pos, const std::array<CubeColor, 6>& faces)
        : Cubelet(pos, faces) {}

    std::unique_ptr<Cubelet> clone() const override { return std::make_unique<CornerCubelet>(*this); }
    std::string getTypeName() const override { return "Corner"; }
    int getStickerCount() const override { return 3; }
    bool isCorner() const override { return true; }
};

class EdgeCubelet final : public Cubelet {
public:
    EdgeCubelet(Vector3Int pos, const std::array<CubeColor, 6>& faces)
        : Cubelet(pos, faces) {}

    std::unique_ptr<Cubelet> clone() const override { return std::make_unique<EdgeCubelet>(*this); }
    std::string getTypeName() const override { return "Edge"; }
    int getStickerCount() const override { return 2; }
    bool isEdge() const override { return true; }
};

class CenterCubelet final : public Cubelet {
public:
    CenterCubelet(Vector3Int pos, const std::array<CubeColor, 6>& faces)
        : Cubelet(pos, faces) {}

    std::unique_ptr<Cubelet> clone() const override { return std::make_unique<CenterCubelet>(*this); }
    std::string getTypeName() const override { return "Center"; }
    int getStickerCount() const override { return 1; }
    bool isCenter() const override { return true; }
};

#endif // CUBELET_HPP
