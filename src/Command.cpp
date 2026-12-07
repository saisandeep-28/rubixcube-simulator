#include "../include/Command.hpp"
#include "../include/Exceptions.hpp"
#include <stdexcept>
#include <utility>

// ---------------- FaceTurnCommand ----------------
void FaceTurnCommand::execute(RubiksCube& cube) {
    cube.rotateFace(m_move);
}

void FaceTurnCommand::undo(RubiksCube& cube) {
    cube.undoLastMove();
}

std::string FaceTurnCommand::describe() const {
    return "Turn " + m_move.toNotation();
}

// ---------------- AlgorithmCommand ----------------
void AlgorithmCommand::execute(RubiksCube& cube) {
    cube << m_algorithm;    // overloaded operator<<
}

void AlgorithmCommand::undo(RubiksCube& cube) {
    for (std::size_t i = 0; i < m_algorithm.size(); ++i) {
        cube.undoLastMove();
    }
}

std::string AlgorithmCommand::describe() const {
    return "Algorithm " + m_algorithm.toString();
}

// ---------------- ScrambleCommand ----------------
void ScrambleCommand::execute(RubiksCube& cube) {
    cube.scramble(m_count);
}

void ScrambleCommand::undo(RubiksCube& cube) {
    for (int i = 0; i < m_count; ++i) {
        cube.undoLastMove();
    }
}

std::string ScrambleCommand::describe() const {
    return "Scramble (" + std::to_string(m_count) + " moves)";
}

// ---------------- CommandManager ----------------
void CommandManager::execute(std::unique_ptr<Command> command) {
    command->execute(m_cube);              // virtual call: runs the derived version
    m_undoStack.push(std::move(command));
    m_redoStack.clear();                   // a new action invalidates the redo history
}

std::string CommandManager::undo() {
    std::unique_ptr<Command> command;
    try {
        command = m_undoStack.pop();
    } catch (const std::underflow_error&) {
        // Exception translation: a generic container error becomes a domain error
        throw EmptyHistoryException("Nothing to undo");
    }
    command->undo(m_cube);
    std::string description = command->describe();
    m_redoStack.push(std::move(command));
    return description;
}

std::string CommandManager::redo() {
    std::unique_ptr<Command> command;
    try {
        command = m_redoStack.pop();
    } catch (const std::underflow_error&) {
        throw EmptyHistoryException("Nothing to redo");
    }
    command->execute(m_cube);
    std::string description = command->describe();
    m_undoStack.push(std::move(command));
    return description;
}

void CommandManager::reset() {
    m_cube.reset();
    m_undoStack.clear();
    m_redoStack.clear();
}
