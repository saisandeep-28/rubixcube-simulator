#ifndef UTILS_HPP
#define UTILS_HPP

#include <sstream>
#include <string>

/**
 * ============================================================================
 * File: Utils.hpp
 * End-sem concept: Function Templates.
 *
 * joinToString works for any pair of iterators over any element type that
 * has an operator<< (Move, int, CubeColor...). The compiler generates a
 * separate version for each type it is used with.
 * ============================================================================
 */
template <typename Iterator>
std::string joinToString(Iterator first, Iterator last, const std::string& separator = " ") {
    std::ostringstream out;
    bool isFirst = true;
    for (; first != last; ++first) {
        if (!isFirst) out << separator;
        out << *first;
        isFirst = false;
    }
    return out.str();
}

#endif // UTILS_HPP
