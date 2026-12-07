#ifndef MOVEPARSER_HPP
#define MOVEPARSER_HPP

#include "Types.hpp"
#include <string>
#include <vector>

/**
 * ============================================================================
 * Class: MoveParser (utility class with static members)
 * End-sem concept: Exception Handling (throws InvalidMoveException),
 *                  static member functions, deleted constructor.
 *
 * Description:
 * Converts text such as  "R U R' U2"  into Move objects. Move parsing used to be
 * a free function in main.cpp; it now lives in its own class so the console, the
 * Algorithm class and the demo code all share it.
 * ============================================================================
 */
class MoveParser {
private:
    MoveParser() = delete;   // purely static class: no objects

    static void replaceAll(std::string& text, const std::string& from, const std::string& to);

public:
    // Rewrites every anticlockwise spelling (R', R-, Rdash, R prime, Ri...) into R'
    static std::string normalize(std::string line);

    // Parses one token. isDouble is set for half turns such as R2.
    // Throws InvalidMoveException if the token is not a valid move.
    static Move parseToken(const std::string& token, bool& isDouble);

    // Parses a whole line. A half turn becomes two identical moves.
    // All-or-nothing: if any token is invalid an exception is thrown and no
    // partial result is returned.
    static std::vector<Move> parseMoves(const std::string& text);
};

#endif // MOVEPARSER_HPP
