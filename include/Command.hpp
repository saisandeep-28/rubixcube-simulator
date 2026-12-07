#ifndef COMMAND_HPP
#define COMMAND_HPP

#include "Algorithm.hpp"
#include "RubiksCube.hpp"
#include "Stack.hpp"
#include "Types.hpp"
#include <memory>
#include <string>

/**
 * ============================================================================
 * Command hierarchy and CommandManager
 * End-sem concepts: Abstract class / interface, Inheritance, Pure virtual
 *                   functions, Runtime polymorphism, Virtual destructor,
 *                   Class template instantiation (Stack<std::unique_ptr<Command>>),
 *                   Exception translation, Aggregation (reference member).
 *
 * Description:
 * Every user action is wrapped in a Command object that knows how to do the
 * action and how to reverse it. CommandManager keeps two stacks of base-class
 * pointers, so the same undo()/redo() code works for every kind of command:
 *
 *            Command  (abstract interface)
 *           /       |            \
 *  FaceTurnCommand  AlgorithmCommand  ScrambleCommand
 * ============================================================================
 */
class Command {
public:
    virtual ~Command() = default;

    virtual void execute(RubiksCube& cube) = 0;
    virtual void undo(RubiksCube& cube) = 0;
    virtual std::string describe() const = 0;
};

// One face turn, e.g. R or U'
class FaceTurnCommand final : public Command {
private:
    Move m_move;

public:
    explicit FaceTurnCommand(const Move& move) : m_move(move) {}

    void execute(RubiksCube& cube) override;
    void undo(RubiksCube& cube) override;
    std::string describe() const override;
};

// A whole sequence of moves as ONE undoable step
class AlgorithmCommand final : public Command {
private:
    Algorithm m_algorithm;

public:
    explicit AlgorithmCommand(const Algorithm& algorithm) : m_algorithm(algorithm) {}

    void execute(RubiksCube& cube) override;
    void undo(RubiksCube& cube) override;
    std::string describe() const override;
};

// Random scramble of a given length
class ScrambleCommand final : public Command {
private:
    int m_count;

public:
    explicit ScrambleCommand(int count = 20) : m_count(count) {}

    void execute(RubiksCube& cube) override;
    void undo(RubiksCube& cube) override;
    std::string describe() const override;
};

// Executes commands and keeps the undo and redo stacks
class CommandManager {
private:
    RubiksCube& m_cube;   // reference member: the manager works on a cube it does not own
    Stack<std::unique_ptr<Command>> m_undoStack;
    Stack<std::unique_ptr<Command>> m_redoStack;

public:
    explicit CommandManager(RubiksCube& cube) : m_cube(cube) {}

    // Not copyable: it holds a reference and uniquely-owned commands
    CommandManager(const CommandManager&) = delete;
    CommandManager& operator=(const CommandManager&) = delete;

    void execute(std::unique_ptr<Command> command);

    // Both return the description of the command affected.
    // They throw EmptyHistoryException when there is nothing to undo / redo.
    std::string undo();
    std::string redo();

    // Resets the cube AND forgets all undo/redo information
    void reset();

    bool canUndo() const { return !m_undoStack.empty(); }
    bool canRedo() const { return !m_redoStack.empty(); }
    std::size_t undoDepth() const { return m_undoStack.size(); }
    std::size_t redoDepth() const { return m_redoStack.size(); }
};

#endif // COMMAND_HPP
