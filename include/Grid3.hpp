#ifndef GRID3_HPP
#define GRID3_HPP

#include <ostream>
#include <stdexcept>

/**
 * ============================================================================
 * Class Template: Grid3<T>
 * End-sem concepts: Class Templates, Member Templates, Operator Overloading.
 *
 * Description:
 * A fixed 3x3 grid of values of any type T. RubiksCube::getFaceGrid() returns
 * a Grid3<CubeColor> for one face. Overloaded operators:
 *   grid(r, c)   function-call operator for element access (range checked)
 *   ==, !=       compare two grids cell by cell
 *   <<           print the grid (non-member function template)
 * ============================================================================
 */
template <typename T>
class Grid3 {
private:
    T m_cells[3][3];

    static void checkIndex(int row, int col) {
        if (row < 0 || row > 2 || col < 0 || col > 2) {
            throw std::out_of_range("Grid3 index must be between 0 and 2");
        }
    }

public:
    Grid3() : m_cells{} {}

    explicit Grid3(const T& fill) {
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                m_cells[r][c] = fill;
    }

    T& operator()(int row, int col) {
        checkIndex(row, col);
        return m_cells[row][col];
    }

    const T& operator()(int row, int col) const {
        checkIndex(row, col);
        return m_cells[row][col];
    }

    bool operator==(const Grid3& other) const {
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                if (!(m_cells[r][c] == other.m_cells[r][c])) return false;
        return true;
    }

    bool operator!=(const Grid3& other) const {
        return !(*this == other);
    }

    // Member template: count cells that satisfy any predicate (function, lambda...)
    template <typename Predicate>
    int countIf(Predicate pred) const {
        int count = 0;
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                if (pred(m_cells[r][c])) ++count;
        return count;
    }

    bool allEqualTo(const T& value) const {
        return countIf([&value](const T& cell) { return cell == value; }) == 9;
    }
};

// Function template for stream output, e.g. std::cout << grid;
template <typename T>
std::ostream& operator<<(std::ostream& os, const Grid3<T>& grid) {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            os << grid(r, c) << (c < 2 ? " " : "");
        }
        if (r < 2) os << "\n";
    }
    return os;
}

#endif // GRID3_HPP
