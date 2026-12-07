#ifndef CONSOLEAPP_HPP
#define CONSOLEAPP_HPP

#include "Command.hpp"
#include "RubiksCube.hpp"
#include <iostream>
#include <string>

/**
 * ============================================================================
 * Class: ConsoleApp
 * Description:
 * Text-mode controller. In the mid-sem version this was a set of free functions
 * in main.cpp; it is now a class with its own RubiksCube and CommandManager.
 * Everything that can go wrong is reported with exceptions that are caught in
 * one place (run), so a bad command never crashes the program.
 *
 * It takes std::istream / std::ostream references, so it can be driven from a
 * file or a test as easily as from the keyboard.
 * ============================================================================
 */
class ConsoleApp {
private:
    RubiksCube m_cube;
    CommandManager m_manager;   // declared after m_cube: it holds a reference to it
    std::istream& m_in;
    std::ostream& m_out;

    void printBanner() const;
    void printHelp() const;
    void printTheory() const;
    void showHistory() const;
    void showPieces() const;     // runtime polymorphism demonstration
    void runDemo() const;        // operators, templates and exceptions demonstration
    void handleLine(const std::string& line);

public:
    explicit ConsoleApp(std::istream& in = std::cin, std::ostream& out = std::cout);

    ConsoleApp(const ConsoleApp&) = delete;
    ConsoleApp& operator=(const ConsoleApp&) = delete;

    int run();
};

#endif // CONSOLEAPP_HPP
