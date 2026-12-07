#include "../include/ConsoleApp.hpp"
#include "../include/Algorithm.hpp"
#include "../include/Exceptions.hpp"
#include "../include/Grid3.hpp"
#include "../include/MoveParser.hpp"
#include "../include/Stack.hpp"
#include "../include/Utils.hpp"
#include <cctype>
#include <memory>
#include <sstream>
#include <stdexcept>

ConsoleApp::ConsoleApp(std::istream& in, std::ostream& out)
    : m_manager(m_cube), m_in(in), m_out(out) {
}

void ConsoleApp::printBanner() const {
    m_out << "\033[96m";
    m_out << "===================================================================\n";
    m_out << "   CUBEFORGE 3D - RUBIK'S CUBE SIMULATOR (END-SEM VERSION)         \n";
    m_out << "   Adds: Operator Overloading, Inheritance, Polymorphism,          \n";
    m_out << "         Templates and Exception Handling                          \n";
    m_out << "===================================================================\n";
    m_out << "\033[0m";
}

void ConsoleApp::printHelp() const {
    m_out << "\n\033[93m[COMMANDS REFERENCE]\033[0m\n";
    m_out << "  Single Moves:  U, D, L, R, F, B    (Clockwise 90-degree turn)\n";
    m_out << "  Inverse Moves: U', D', L', R', F', B' (also Ri, R-, Rdash, R prime)\n";
    m_out << "  Half turns:    U2, R2 ...\n";
    m_out << "  Sequences:     You can enter combined moves (e.g.  R U R' U')\n";
    m_out << "  scramble       Scramble the cube with 20 random valid face turns\n";
    m_out << "  reset          Reset the cube to the solved state\n";
    m_out << "  check          Check if the cube is solved\n";
    m_out << "  history        Show all moves executed in this session\n";
    m_out << "  undo / redo    Undo or redo the last command (Command pattern)\n";
    m_out << "  repeat N <m>   Repeat a sequence N times, e.g.  repeat 6 R U R' U'\n";
    m_out << "  inverse <m>    Show the inverse of a sequence (uses operator!)\n";
    m_out << "  pieces         Show the Cubelet class hierarchy at work (polymorphism)\n";
    m_out << "  demo           Operator overloading, templates and exceptions demo\n";
    m_out << "  theory         Display the OOP concepts used\n";
    m_out << "  help           Show this instructions guide\n";
    m_out << "  exit / quit    Terminate the program\n\n";
}

void ConsoleApp::printTheory() const {
    m_out << "\n\033[92m===================================================================\n";
    m_out << "                OOP CONCEPTS USED IN THIS PROJECT                  \n";
    m_out << "===================================================================\033[0m\n";
    m_out << "MID-SEM: classes, encapsulation, composition, constructors, const\n";
    m_out << "         correctness, enums, STL containers, MVC separation.\n\n";
    m_out << "END-SEM:\n";
    m_out << "1. OPERATOR OVERLOADING  Vector3Int (+ - unary- +=), Move (== !), Algorithm\n";
    m_out << "   (+ += * ! [] ==), RubiksCube (== << friend <<), Grid3 (() ==), << for output.\n";
    m_out << "2. INHERITANCE           Cubelet -> CornerCubelet / EdgeCubelet / CenterCubelet\n";
    m_out << "                         Command -> FaceTurnCommand / AlgorithmCommand / ScrambleCommand\n";
    m_out << "3. POLYMORPHISM          Virtual functions called through base pointers\n";
    m_out << "   (vtable / vptr), pure virtual functions, abstract classes, virtual destructor,\n";
    m_out << "   virtual clone() for deep copy, override and final.\n";
    m_out << "4. TEMPLATES             Stack<T>, Grid3<T> (class templates), joinToString (function\n";
    m_out << "   template), Grid3::countIf (member template).\n";
    m_out << "5. EXCEPTIONS            CubeException hierarchy, throw / try / catch, exception\n";
    m_out << "   translation, std::out_of_range and std::underflow_error from templates.\n";
    m_out << "\033[92m===================================================================\033[0m\n\n";
}

void ConsoleApp::showHistory() const {
    const auto& history = m_cube.getHistory();
    m_out << "\nMove History (" << history.size() << " moves):\n  ";
    if (history.empty()) {
        m_out << "(No moves recorded yet)";
    } else {
        for (size_t i = 0; i < history.size(); ++i) {
            m_out << history[i] << " ";          // overloaded operator<< for Move
            if ((i + 1) % 20 == 0) m_out << "\n  ";
        }
    }
    m_out << "\n\n";
}

// Polymorphism: every call below goes through a Cubelet pointer, yet each piece
// answers with the behaviour of its own derived class.
void ConsoleApp::showPieces() const {
    int corners = 0, edges = 0, centers = 0, viaCast = 0;
    const Cubelet* sampleCorner = nullptr;
    const Cubelet* sampleEdge = nullptr;
    const Cubelet* sampleCenter = nullptr;

    for (const auto& piece : m_cube.getCubelets()) {          // piece is unique_ptr<Cubelet>
        if (piece->isCorner()) { ++corners; if (!sampleCorner) sampleCorner = piece.get(); }
        if (piece->isEdge())   { ++edges;   if (!sampleEdge)   sampleEdge   = piece.get(); }
        if (piece->isCenter()) { ++centers; if (!sampleCenter) sampleCenter = piece.get(); }
        if (dynamic_cast<const CornerCubelet*>(piece.get()) != nullptr) ++viaCast;   // RTTI
    }

    m_out << "\n--- Cubelet hierarchy (runtime polymorphism) ---\n";
    m_out << "Pieces stored as Cubelet pointers : " << m_cube.getCubelets().size() << "\n";
    m_out << "Corners (virtual isCorner)        : " << corners << "\n";
    m_out << "Edges   (virtual isEdge)          : " << edges << "\n";
    m_out << "Centers (virtual isCenter)        : " << centers << "\n";
    m_out << "Corners found with dynamic_cast   : " << viaCast << "\n\n";
    if (sampleCorner) m_out << "describe() on a Cubelet*: " << *sampleCorner << "\n";
    if (sampleEdge)   m_out << "describe() on a Cubelet*: " << *sampleEdge << "\n";
    if (sampleCenter) m_out << "describe() on a Cubelet*: " << *sampleCenter << "\n";

    const std::size_t memberBytes = sizeof(Vector3Int) + sizeof(std::array<CubeColor, 6>);
    m_out << "\nObject layout: the data members need " << memberBytes << " bytes, but sizeof(CornerCubelet) = "
          << sizeof(CornerCubelet) << " bytes.\n"
          << "The extra bytes hold the hidden vptr that points to the class's vtable.\n\n";
}

void ConsoleApp::runDemo() const {
    m_out << "\n=== 1. OPERATOR OVERLOADING ===\n";
    Vector3Int a(1, 0, 0), b(0, 1, 1);
    m_out << "a = " << a << ", b = " << b << "\n";
    m_out << "a + b = " << (a + b) << ",  a - b = " << (a - b) << ",  -a = " << (-a) << "\n";

    Algorithm trigger("R U R' U'");
    m_out << "trigger            = " << trigger << "\n";
    m_out << "!trigger (inverse) = " << !trigger << "\n";
    m_out << "trigger * 3        = " << trigger * 3 << "\n";
    m_out << "trigger + F        = " << (trigger + Algorithm("F")) << "\n";
    m_out << "trigger[1]         = " << trigger[1] << "\n";

    RubiksCube test;
    test << trigger * 6;                                   // operator<< on the cube
    m_out << "After (trigger * 6) the cube equals a fresh cube? "
          << (test == RubiksCube() ? "yes" : "no") << "\n";
    test << trigger << Move(Face::FRONT, Direction::CLOCKWISE);
    m_out << "After one more trigger and an F turn, does it equal a fresh cube? "
          << (test == RubiksCube() ? "yes" : "no") << "\n";

    m_out << "\n=== 2. TEMPLATES ===\n";
    Stack<int> numbers;
    numbers.push(10); numbers.push(20); numbers.push(30);
    m_out << "Stack<int>: pushed 10 20 30, pop() gives " << numbers.pop() << ", size is " << numbers.size() << "\n";
    Stack<std::string> words;
    words.push("cube"); words.push("forge");
    m_out << "Stack<std::string>: top is \"" << words.peek() << "\"\n";
    Grid3<int> grid(0);
    grid(1, 1) = 5;
    m_out << "Grid3<int> with centre set to 5:\n" << grid << "\n";
    m_out << "Cells equal to 0 (member template countIf): " << grid.countIf([](int v) { return v == 0; }) << "\n";
    std::vector<int> values = { 3, 1, 4 };
    m_out << "joinToString on ints : " << joinToString(values.begin(), values.end(), ", ") << "\n";
    m_out << "joinToString on moves: " << joinToString(trigger.begin(), trigger.end()) << "\n";

    m_out << "\n=== 3. EXCEPTION HANDLING ===\n";
    try {
        Algorithm bad("R X U");
        m_out << "(not reached) " << bad << "\n";
    } catch (const InvalidMoveException& e) {
        m_out << "Caught InvalidMoveException: " << e.what() << "\n";
    }
    try {
        Stack<int> empty;
        empty.pop();
    } catch (const std::underflow_error& e) {
        m_out << "Caught std::underflow_error: " << e.what() << "\n";
    }
    try {
        Grid3<int> g;
        g(3, 3) = 1;
    } catch (const std::out_of_range& e) {
        m_out << "Caught std::out_of_range:    " << e.what() << "\n";
    }
    try {
        RubiksCube fresh;
        fresh.undoLastMove();
    } catch (const CubeException& e) {   // base-class handler catches the derived exception
        m_out << "Caught CubeException (EmptyHistoryException): " << e.what() << "\n";
    }
    m_out << "\n";
}

void ConsoleApp::handleLine(const std::string& line) {
    // Split into a command word and the rest of the line
    std::istringstream words(line);
    std::string command;
    words >> command;
    std::string rest;
    std::getline(words, rest);

    std::string lowerCommand = command;
    for (char& c : lowerCommand) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

    if (lowerCommand == "help") {
        printHelp();
    } else if (lowerCommand == "theory" || lowerCommand == "oop") {
        printTheory();
    } else if (lowerCommand == "reset") {
        m_manager.reset();
        m_out << "\033[92mCube reset to solved state.\033[0m\n";
    } else if (lowerCommand == "scramble") {
        m_manager.execute(std::make_unique<ScrambleCommand>(20));
        m_out << "\033[93mCube scrambled with 20 random face moves.\033[0m\n";
    } else if (lowerCommand == "check") {
        if (m_cube.isSolved()) {
            m_out << "\033[92mThe Rubik's Cube is completely SOLVED!\033[0m\n";
        } else {
            m_out << "\033[91mThe Rubik's Cube is currently UNSOLVED.\033[0m\n";
        }
    } else if (lowerCommand == "history") {
        showHistory();
    } else if (lowerCommand == "undo") {
        std::string what = m_manager.undo();            // may throw EmptyHistoryException
        m_out << "\033[93mUndone: " << what << "\033[0m\n";
    } else if (lowerCommand == "redo") {
        std::string what = m_manager.redo();
        m_out << "\033[93mRedone: " << what << "\033[0m\n";
    } else if (lowerCommand == "pieces") {
        showPieces();
    } else if (lowerCommand == "demo") {
        runDemo();
    } else if (lowerCommand == "inverse") {
        Algorithm algorithm(rest);                       // may throw InvalidMoveException
        if (algorithm.empty()) throw CubeException("Usage: inverse <moves>   e.g.  inverse R U R' U'");
        m_out << "Sequence: " << algorithm << "\nInverse : " << !algorithm << "\n";
    } else if (lowerCommand == "repeat") {
        std::istringstream args(rest);
        int times = 0;
        if (!(args >> times) || times < 1 || times > 100) {
            throw CubeException("Usage: repeat <1-100> <moves>   e.g.  repeat 6 R U R' U'");
        }
        std::string sequenceText;
        std::getline(args, sequenceText);
        Algorithm algorithm(sequenceText);
        if (algorithm.empty()) throw CubeException("Usage: repeat <1-100> <moves>");
        Algorithm repeated = algorithm * times;          // operator*
        m_manager.execute(std::make_unique<AlgorithmCommand>(repeated));
        m_out << "\033[92mApplied " << repeated.size() << " move(s).\033[0m\n";
    } else {
        // Anything else must be a move sequence. Parsing is all-or-nothing.
        Algorithm algorithm(line);
        if (!algorithm.empty()) {
            m_manager.execute(std::make_unique<AlgorithmCommand>(algorithm));
            m_out << "\033[92mApplied " << algorithm.size() << " move(s). (undo reverses them)\033[0m\n";
        }
    }
}

int ConsoleApp::run() {
    printBanner();
    m_out << "Console Simulator initialized to solved state.\n";
    printHelp();

    std::string line;
    while (true) {
        m_cube.printNet(m_out);

        m_out << "Status: ";
        if (m_cube.isSolved()) {
            m_out << "\033[92m[SOLVED]\033[0m";
        } else {
            m_out << "\033[91m[UNSOLVED]\033[0m";
        }
        m_out << " | Total Moves: " << m_cube.getMoveCount()
              << " | Undo steps: " << m_manager.undoDepth() << "\n";

        m_out << "\nEnter command or move sequence > ";
        if (!std::getline(m_in, line)) break;

        size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) continue;
        size_t last = line.find_last_not_of(" \t\r\n");
        std::string cmd = line.substr(first, last - first + 1);

        std::string lowerCmd = cmd;
        for (char& c : lowerCmd) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (lowerCmd == "exit" || lowerCmd == "quit") {
            m_out << "Exiting Rubik's Cube Simulator. Goodbye!\n";
            break;
        }

        // One try block guards every command; each exception type gets its own handler.
        try {
            handleLine(cmd);
        } catch (const InvalidMoveException& e) {
            m_out << "\033[91m" << e.what() << " (nothing was applied)\033[0m\n";
        } catch (const EmptyHistoryException& e) {
            m_out << "\033[93m" << e.what() << "\033[0m\n";
        } catch (const CubeException& e) {
            m_out << "\033[91m" << e.what() << "\033[0m\n";
        } catch (const std::exception& e) {
            m_out << "\033[91mUnexpected error: " << e.what() << "\033[0m\n";
        }
    }
    return 0;
}
