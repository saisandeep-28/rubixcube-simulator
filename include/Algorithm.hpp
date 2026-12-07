#ifndef ALGORITHM_HPP
#define ALGORITHM_HPP

#include "Types.hpp"
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <string>
#include <vector>

/**
 * ============================================================================
 * Class: Algorithm (a sequence of moves such as "R U R' U'")
 * End-sem concept: Operator Overloading (binary, unary, subscript, stream,
 *                  compound assignment, non-member and friend-style operators),
 *                  Exceptions, initializer_list constructor, iterators.
 *
 * Overloaded operators:
 *   a + b     concatenation              a += b    append
 *   a * n     repeat n times             n * a     repeat (non-member)
 *   !a        inverse algorithm (reverse the order and invert every move)
 *   a[i]      element access (throws std::out_of_range)
 *   a == b    equality                   os << a   print
 * ============================================================================
 */
class Algorithm {
private:
    std::vector<Move> m_moves;

public:
    Algorithm() = default;
    explicit Algorithm(const std::string& text);        // parses text, may throw InvalidMoveException
    explicit Algorithm(std::vector<Move> moves);
    Algorithm(std::initializer_list<Move> moves);

    std::size_t size() const { return m_moves.size(); }
    bool empty() const { return m_moves.empty(); }

    const Move& operator[](std::size_t index) const;

    Algorithm operator+(const Algorithm& other) const;
    Algorithm& operator+=(const Algorithm& other);
    Algorithm operator*(int times) const;
    Algorithm operator!() const;

    bool operator==(const Algorithm& other) const;
    bool operator!=(const Algorithm& other) const;

    // Iterator support so a range-based for loop works: for (const Move& m : algorithm)
    std::vector<Move>::const_iterator begin() const { return m_moves.begin(); }
    std::vector<Move>::const_iterator end() const { return m_moves.end(); }

    std::string toString() const;
};

// Non-member operators
Algorithm operator*(int times, const Algorithm& algorithm);
std::ostream& operator<<(std::ostream& os, const Algorithm& algorithm);

#endif // ALGORITHM_HPP
