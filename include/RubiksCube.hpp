#ifndef RUBIKSCUBE_HPP
#define RUBIKSCUBE_HPP

#include "Types.hpp"
#include "Cubelet.hpp"
#include "Grid3.hpp"
#include <iostream>
#include <memory>
#include <vector>

class Algorithm;  // forward declaration: full definition is in Algorithm.hpp

/**
 * ============================================================================
 * Class: RubiksCube
 * Mid-sem concepts kept : Composition ("Has-A"), Encapsulation, State Management.
 * End-sem concepts added: Polymorphic container (base-class pointers), deep copy
 *                         (copy constructor and copy assignment), operator
 *                         overloading (==, !=, <<, friend operator<<),
 *                         exceptions, function overloading, class templates.
 *
 * Description:
 * Manages the complete 3x3x3 Rubik's Cube made of 26 Cubelet objects. The
 * cubelets are now held as std::unique_ptr<Cubelet> so that each element can be
 * a CornerCubelet, EdgeCubelet or CenterCubelet and calls on them are
 * dispatched virtually. A unique_ptr cannot be copied, so the copy constructor
 * and copy assignment operator are written by hand and make a DEEP copy using
 * the virtual clone() function.
 * ============================================================================
 */
class RubiksCube {
private:
    // Composition with polymorphism: the cube owns 26 pieces through base pointers
    std::vector<std::unique_ptr<Cubelet>> m_cubelets;

    // Move history and telemetry
    std::vector<Move> m_history;
    int m_moveCount;

    void initSolvedState();

    // Coordinate locator helpers (const and non-const overloads)
    const Cubelet* findCubeletAt(int x, int y, int z) const;
    Cubelet* findCubeletAt(int x, int y, int z);

    // Rotates the 9 pieces of one face WITHOUT touching history or move count
    void turn(Face face, Direction dir);

public:
    // Default constructor: Initializes a brand new solved Rubik's Cube
    RubiksCube();

    // Rule of five: deep copy, default move, default destructor
    RubiksCube(const RubiksCube& other);
    RubiksCube& operator=(const RubiksCube& other);
    RubiksCube(RubiksCube&& other) noexcept = default;
    RubiksCube& operator=(RubiksCube&& other) noexcept = default;
    ~RubiksCube() = default;

    // Primary operations (overloaded: face + direction, or a Move object)
    void rotateFace(Face face, Direction dir);
    void rotateFace(const Move& move);

    // Reverses the most recent move. Throws EmptyHistoryException if none.
    Move undoLastMove();

    void scramble(int moves = 20);
    void reset();

    // Query methods (Const correctness)
    bool isSolved() const;
    int getMoveCount() const;
    const std::vector<Move>& getHistory() const;
    const std::vector<std::unique_ptr<Cubelet>>& getCubelets() const;

    // 2D Sticker inspection helpers (row: 0..2, col: 0..2)
    CubeColor getStickerColor(Face face, int row, int col) const;
    Grid3<CubeColor> getFaceGrid(Face face) const;

    // ---- Operator overloading ----
    bool operator==(const RubiksCube& other) const;   // same colours on all 54 stickers
    bool operator!=(const RubiksCube& other) const;
    RubiksCube& operator<<(const Move& move);          // cube << R;
    RubiksCube& operator<<(const Algorithm& algorithm);// cube << sequence;

    // ASCII 2D Unfolded Net visualizer (any output stream, console by default)
    void printNet(std::ostream& os = std::cout) const;

    // Friend: prints the net via std::cout << cube;
    friend std::ostream& operator<<(std::ostream& os, const RubiksCube& cube);
};

#endif // RUBIKSCUBE_HPP
