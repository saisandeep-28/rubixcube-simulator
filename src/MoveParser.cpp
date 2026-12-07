#include "../include/MoveParser.hpp"
#include "../include/Exceptions.hpp"
#include <cctype>
#include <sstream>

void MoveParser::replaceAll(std::string& text, const std::string& from, const std::string& to) {
    size_t pos = 0;
    while ((pos = text.find(from, pos)) != std::string::npos) {
        text.replace(pos, from.length(), to);
        pos += to.length();
    }
}

// Normalises every anticlockwise spelling to a plain ASCII apostrophe
std::string MoveParser::normalize(std::string line) {
    replaceAll(line, "\xE2\x80\x99", "'");   // curly apostrophe
    replaceAll(line, "\xE2\x80\x98", "'");   // left single quote
    replaceAll(line, "\xE2\x80\xB2", "'");   // prime sign
    replaceAll(line, "\xCA\xB9", "'");       // modifier letter prime
    replaceAll(line, "\xC2\xB4", "'");       // acute accent
    for (char& c : line) {
        if (c == '`' || c == '"' || c == '-' || c == '_') c = '\'';
    }

    // Word forms (case-insensitive)
    std::string low = line;
    for (char& c : low) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    const char* words[] = { " dash", "dash", " prime", "prime", " inverse", "inverse", " inv", "inv",
                            " ccw", "ccw", " anticlockwise", "anticlockwise",
                            " counterclockwise", "counterclockwise" };
    for (const char* w : words) {
        size_t pos;
        while ((pos = low.find(w)) != std::string::npos) {
            line.replace(pos, std::string(w).length(), "'");
            low.replace(pos, std::string(w).length(), "'");
        }
    }

    // Glue a lone apostrophe back onto the previous move: "R '" -> "R'"
    std::string out;
    for (size_t i = 0; i < line.size(); ++i) {
        if (line[i] == '\'') {
            while (!out.empty() && (out.back() == ' ' || out.back() == '\t')) out.pop_back();
        }
        out += line[i];
    }
    return out;
}

Move MoveParser::parseToken(const std::string& rawToken, bool& isDouble) {
    if (rawToken.empty()) throw InvalidMoveException(rawToken);

    std::string token;
    for (char c : rawToken) token += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

    Direction dir = Direction::CLOCKWISE;
    isDouble = false;

    // Accept both orders: R'2 and R2'
    if (token.size() > 1 && token.back() == '\'' && token[token.size() - 2] == '2') {
        token.pop_back();                    // R2' -> R2
    }
    if (token.size() > 1 && token.back() == '2') {
        token.pop_back();
        isDouble = true;                     // half turn: caller applies it twice
        if (!token.empty() && token.back() == '\'') {
            dir = Direction::COUNTER_CLOCKWISE;
            token.pop_back();
        }
    } else if (!token.empty() && token.back() == '\'') {
        dir = Direction::COUNTER_CLOCKWISE;
        token.pop_back();
    } else if (token.size() > 1 && token.back() == 'i') {
        dir = Direction::COUNTER_CLOCKWISE;  // "Ri" style
        token.pop_back();
    }

    Face face;
    if (token == "f" || token == "front" || token == "g" || token == "green") {
        face = Face::FRONT;
    } else if (token == "b" || token == "back" || token == "blue") {
        face = Face::BACK;
    } else if (token == "l" || token == "left" || token == "o" || token == "orange") {
        face = Face::LEFT;
    } else if (token == "r" || token == "right" || token == "red") {
        face = Face::RIGHT;
    } else if (token == "u" || token == "up" || token == "w" || token == "white") {
        face = Face::UP;
    } else if (token == "d" || token == "down" || token == "y" || token == "yellow") {
        face = Face::DOWN;
    } else {
        throw InvalidMoveException(rawToken);
    }

    return Move(face, dir);
}

std::vector<Move> MoveParser::parseMoves(const std::string& text) {
    std::vector<Move> moves;
    std::stringstream ss(normalize(text));
    std::string token;
    while (ss >> token) {
        bool isDouble = false;
        Move m = parseToken(token, isDouble);   // may throw: nothing is returned then
        moves.push_back(m);
        if (isDouble) moves.push_back(m);
    }
    return moves;
}
