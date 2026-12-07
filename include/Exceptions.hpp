#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <stdexcept>
#include <string>

/**
 * ============================================================================
 * File: Exceptions.hpp
 * End-sem concept: Exception Handling and Exception Class Hierarchies.
 *
 * Description:
 * A small hierarchy of project-specific exceptions. Every exception derives
 * from CubeException, which itself derives from std::runtime_error, so callers
 * may catch at whichever level they need:
 *
 *   std::exception
 *     +-- std::runtime_error
 *           +-- CubeException
 *                 +-- InvalidMoveException     (bad move text)
 *                 +-- EmptyHistoryException    (nothing to undo / redo)
 *                 +-- InvalidStateException    (cube data is inconsistent)
 * ============================================================================
 */
class CubeException : public std::runtime_error {
public:
    explicit CubeException(const std::string& message)
        : std::runtime_error(message) {}
};

class InvalidMoveException : public CubeException {
private:
    std::string m_token;

public:
    explicit InvalidMoveException(const std::string& token)
        : CubeException("Unknown move or command: '" + token + "'"), m_token(token) {}

    const std::string& token() const noexcept { return m_token; }
};

class EmptyHistoryException : public CubeException {
public:
    explicit EmptyHistoryException(const std::string& message)
        : CubeException(message) {}
};

class InvalidStateException : public CubeException {
public:
    explicit InvalidStateException(const std::string& message)
        : CubeException(message) {}
};

#endif // EXCEPTIONS_HPP
