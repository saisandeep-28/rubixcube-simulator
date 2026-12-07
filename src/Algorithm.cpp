#include "../include/Algorithm.hpp"
#include "../include/MoveParser.hpp"
#include "../include/Utils.hpp"
#include <stdexcept>
#include <utility>

Algorithm::Algorithm(const std::string& text)
    : m_moves(MoveParser::parseMoves(text)) {
}

Algorithm::Algorithm(std::vector<Move> moves)
    : m_moves(std::move(moves)) {
}

Algorithm::Algorithm(std::initializer_list<Move> moves)
    : m_moves(moves) {
}

const Move& Algorithm::operator[](std::size_t index) const {
    if (index >= m_moves.size()) {
        throw std::out_of_range("Algorithm index out of range");
    }
    return m_moves[index];
}

Algorithm Algorithm::operator+(const Algorithm& other) const {
    Algorithm result(*this);
    result += other;
    return result;
}

Algorithm& Algorithm::operator+=(const Algorithm& other) {
    m_moves.insert(m_moves.end(), other.m_moves.begin(), other.m_moves.end());
    return *this;
}

Algorithm Algorithm::operator*(int times) const {
    if (times < 0) {
        throw std::invalid_argument("Cannot repeat an algorithm a negative number of times");
    }
    Algorithm result;
    for (int i = 0; i < times; ++i) {
        result += *this;
    }
    return result;
}

// Inverse: undo the last move first, so reverse the order and invert each move
Algorithm Algorithm::operator!() const {
    Algorithm inverse;
    for (auto it = m_moves.rbegin(); it != m_moves.rend(); ++it) {
        inverse.m_moves.push_back(!(*it));
    }
    return inverse;
}

bool Algorithm::operator==(const Algorithm& other) const {
    return m_moves == other.m_moves;   // uses Move::operator==
}

bool Algorithm::operator!=(const Algorithm& other) const {
    return !(*this == other);
}

std::string Algorithm::toString() const {
    return joinToString(m_moves.begin(), m_moves.end());   // function template
}

Algorithm operator*(int times, const Algorithm& algorithm) {
    return algorithm * times;
}

std::ostream& operator<<(std::ostream& os, const Algorithm& algorithm) {
    return os << algorithm.toString();
}
