// ============================================================================
// Self-checking test program for the end-sem version (no raylib needed).
// Build and run from the project folder:
//   g++ -std=c++14 -Iinclude tests/test_endsem.cpp src/Cubelet.cpp src/RubiksCube.cpp ^
//       src/Algorithm.cpp src/Command.cpp src/MoveParser.cpp -o test_endsem.exe
//   test_endsem.exe
// ============================================================================
#include "../include/Algorithm.hpp"
#include "../include/Command.hpp"
#include "../include/Cubelet.hpp"
#include "../include/Exceptions.hpp"
#include "../include/Grid3.hpp"
#include "../include/MoveParser.hpp"
#include "../include/RubiksCube.hpp"
#include "../include/Stack.hpp"
#include "../include/Utils.hpp"
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

static int g_passed = 0;
static int g_failed = 0;

static void check(bool condition, const std::string& name) {
    if (condition) {
        ++g_passed;
        std::cout << "[PASS] " << name << "\n";
    } else {
        ++g_failed;
        std::cout << "[FAIL] " << name << "\n";
    }
}

template <typename ExceptionType, typename Function>
static bool throwsType(Function f) {
    try { f(); } catch (const ExceptionType&) { return true; } catch (...) { return false; }
    return false;
}

static void testRotations() {
    const char faces[] = { 'U', 'D', 'L', 'R', 'F', 'B' };
    bool allInverse = true;
    for (char f : faces) {
        RubiksCube cube;
        std::string text = std::string(1, f) + " " + f + "'";
        cube << Algorithm(text);
        if (!cube.isSolved()) allInverse = false;
    }
    check(allInverse, "Every face followed by its inverse returns to solved");

    RubiksCube c;
    c << Algorithm("R U R' U'") * 6;
    check(c.isSolved(), "(R U R' U') x 6 is solved (operator<< and operator*)");

    RubiksCube r;
    r << Move(Face::RIGHT, Direction::CLOCKWISE);
    check(r.getStickerColor(Face::UP, 0, 2) == CubeColor::Green &&
          r.getStickerColor(Face::UP, 1, 2) == CubeColor::Green &&
          r.getStickerColor(Face::UP, 2, 2) == CubeColor::Green,
          "After R the right column of UP is green");

    RubiksCube rp;
    rp << Move(Face::RIGHT, Direction::COUNTER_CLOCKWISE);
    check(rp.getStickerColor(Face::FRONT, 0, 2) == CubeColor::White,
          "After R' the right column of FRONT is white");

    RubiksCube scr;
    scr.scramble(30);
    Algorithm history(std::vector<Move>(scr.getHistory()));
    scr << !history;
    check(scr.isSolved(), "Scramble followed by the inverse of its history is solved");
}

static void testPolymorphism() {
    RubiksCube cube;
    int corners = 0, edges = 0, centers = 0, castCorners = 0, castEdges = 0, castCenters = 0;
    for (const auto& p : cube.getCubelets()) {
        corners += p->isCorner();
        edges += p->isEdge();
        centers += p->isCenter();
        castCorners += dynamic_cast<const CornerCubelet*>(p.get()) != nullptr;
        castEdges += dynamic_cast<const EdgeCubelet*>(p.get()) != nullptr;
        castCenters += dynamic_cast<const CenterCubelet*>(p.get()) != nullptr;
    }
    check(corners == 8 && edges == 12 && centers == 6, "Virtual isCorner/isEdge/isCenter give 8 / 12 / 6");
    check(castCorners == 8 && castEdges == 12 && castCenters == 6, "dynamic_cast finds 8 / 12 / 6 derived objects");

    int stickerTotal = 0;
    for (const auto& p : cube.getCubelets()) stickerTotal += p->getStickerCount();
    check(stickerTotal == 54, "Virtual getStickerCount adds up to 54 stickers");

    check(cube.getCubelets().size() == 26, "26 cubelets are stored");

    std::array<CubeColor, 6> none;
    none.fill(CubeColor::None);
    check(throwsType<InvalidStateException>([&] { Cubelet::create(Vector3Int(0, 0, 0), none); }),
          "Factory rejects the hidden core position with InvalidStateException");

    std::unique_ptr<Cubelet> a = Cubelet::create(Vector3Int(1, 1, 1), none);
    std::unique_ptr<Cubelet> b = a->clone();
    check(b->getTypeName() == "Corner" && *a == *b && a.get() != b.get(),
          "clone() keeps the derived type and gives an equal but separate object");
}

static void testCopyAndEquality() {
    RubiksCube original;
    RubiksCube copy(original);
    check(copy == original, "Copy constructor makes an equal cube");
    copy << Move(Face::UP, Direction::CLOCKWISE);
    check(copy != original && original.isSolved(), "Changing the copy does not change the original (deep copy)");

    RubiksCube assigned;
    assigned = copy;
    check(assigned == copy && assigned.getMoveCount() == 1, "Copy assignment copies state and move count");
    check(assigned.getCubelets()[0]->getTypeName() == copy.getCubelets()[0]->getTypeName(),
          "Copied pieces keep their derived types");
}

static void testCommands() {
    RubiksCube cube;
    CommandManager manager(cube);

    manager.execute(std::make_unique<AlgorithmCommand>(Algorithm("R U R' U'")));
    check(!cube.isSolved() && manager.canUndo() && !manager.canRedo(), "execute applies moves and enables undo");
    manager.undo();
    check(cube.isSolved() && cube.getMoveCount() == 0, "undo restores the solved cube and the move count");
    check(manager.canRedo(), "after undo, redo is available");
    manager.redo();
    check(!cube.isSolved() && cube.getMoveCount() == 4, "redo re-applies the algorithm");

    manager.execute(std::make_unique<FaceTurnCommand>(Move(Face::FRONT, Direction::CLOCKWISE)));
    check(!manager.canRedo(), "a new command clears the redo stack");

    manager.undo();
    manager.undo();
    check(cube.isSolved(), "two undos return to the solved cube");

    manager.execute(std::make_unique<ScrambleCommand>(25));
    check(cube.getMoveCount() == 25, "ScrambleCommand makes 25 moves");
    manager.undo();
    check(cube.isSolved() && cube.getMoveCount() == 0, "undo of a scramble returns to solved");

    check(throwsType<EmptyHistoryException>([&] { manager.undo(); }), "undo on empty history throws EmptyHistoryException");
    manager.execute(std::make_unique<FaceTurnCommand>(Move(Face::LEFT, Direction::CLOCKWISE)));
    manager.reset();
    check(cube.isSolved() && !manager.canUndo() && !manager.canRedo(), "reset clears the cube and both stacks");
    check(throwsType<EmptyHistoryException>([&] { manager.redo(); }), "redo with nothing to redo throws");

    bool polymorphicDescribe = true;
    std::unique_ptr<Command> c1 = std::make_unique<FaceTurnCommand>(Move(Face::RIGHT, Direction::COUNTER_CLOCKWISE));
    std::unique_ptr<Command> c2 = std::make_unique<ScrambleCommand>(5);
    if (c1->describe() != "Turn R'") polymorphicDescribe = false;
    if (c2->describe() != "Scramble (5 moves)") polymorphicDescribe = false;
    check(polymorphicDescribe, "describe() runs the derived version through Command pointers");
}

static void testParser() {
    auto firstOf = [](const std::string& text) { return MoveParser::parseMoves(text); };
    check(firstOf("R'").size() == 1 && firstOf("R'")[0] == Move(Face::RIGHT, Direction::COUNTER_CLOCKWISE), "R' parses");
    check(firstOf("Ri")[0] == Move(Face::RIGHT, Direction::COUNTER_CLOCKWISE), "Ri parses");
    check(firstOf("R-")[0] == Move(Face::RIGHT, Direction::COUNTER_CLOCKWISE), "R- parses");
    check(firstOf("Rdash")[0] == Move(Face::RIGHT, Direction::COUNTER_CLOCKWISE), "Rdash parses");
    check(firstOf("R prime")[0] == Move(Face::RIGHT, Direction::COUNTER_CLOCKWISE), "R prime parses");
    check(firstOf("R '")[0] == Move(Face::RIGHT, Direction::COUNTER_CLOCKWISE), "R ' (with space) parses");
    check(firstOf("R\xE2\x80\x99")[0] == Move(Face::RIGHT, Direction::COUNTER_CLOCKWISE), "R with curly apostrophe parses");
    check(firstOf("R2").size() == 2, "R2 gives two moves");
    check(firstOf("R2'").size() == 2 && firstOf("R'2").size() == 2, "R2' and R'2 give two moves");
    check(firstOf("front Up' d").size() == 3, "Full face names parse");
    check(MoveParser::parseMoves("   ").empty(), "Blank text gives no moves");
    check(throwsType<InvalidMoveException>([] { MoveParser::parseMoves("R X U"); }), "Unknown token throws InvalidMoveException");
    check(throwsType<InvalidMoveException>([] { MoveParser::parseMoves("2"); }), "A lone digit is rejected");

    bool messageOk = false;
    try { MoveParser::parseMoves("R banana"); } catch (const InvalidMoveException& e) {
        messageOk = e.token() == "banana" && std::string(e.what()).find("banana") != std::string::npos;
    }
    check(messageOk, "InvalidMoveException reports the bad token");

    RubiksCube cube;
    try { cube << Algorithm("R U Q"); } catch (const CubeException&) {}
    check(cube.getMoveCount() == 0, "A bad sequence applies nothing (all-or-nothing)");
}

static void testTemplates() {
    Stack<int> s;
    s.push(1); s.push(2);
    check(s.peek() == 2 && s.size() == 2 && s.pop() == 2 && s.pop() == 1 && s.empty(), "Stack<int> is last in, first out");
    check(throwsType<std::underflow_error>([] { Stack<int> e; e.pop(); }), "Stack::pop on empty throws std::underflow_error");

    Stack<std::unique_ptr<int>> moveOnly;
    moveOnly.push(std::make_unique<int>(42));
    check(*moveOnly.pop() == 42, "Stack works with a move-only type");

    Grid3<int> g(7);
    g(0, 2) = 1;
    check(g(0, 2) == 1 && g.countIf([](int v) { return v == 7; }) == 8, "Grid3 element access and countIf");
    check(!g.allEqualTo(7) && Grid3<int>(7).allEqualTo(7), "Grid3::allEqualTo");
    check(throwsType<std::out_of_range>([&] { g(3, 0); }) && throwsType<std::out_of_range>([&] { g(0, -1); }),
          "Grid3 rejects out-of-range indexes");
    check(Grid3<int>(1) == Grid3<int>(1) && Grid3<int>(1) != Grid3<int>(2), "Grid3 == and !=");

    std::vector<int> v = { 3, 1, 4 };
    check(joinToString(v.begin(), v.end(), "-") == "3-1-4", "joinToString works for ints");
    Algorithm a("R U");
    check(joinToString(a.begin(), a.end()) == "R U", "joinToString works for Moves");
}

static void testOperators() {
    Vector3Int p(1, 2, 3), q(4, 5, 6);
    check((p + q) == Vector3Int(5, 7, 9) && (q - p) == Vector3Int(3, 3, 3) && -p == Vector3Int(-1, -2, -3),
          "Vector3Int + - and unary -");
    Vector3Int r = p; r += q;
    check(r == Vector3Int(5, 7, 9), "Vector3Int +=");

    Move m(Face::UP, Direction::CLOCKWISE);
    Move inverseOfM = !m;
    check(inverseOfM == Move(Face::UP, Direction::COUNTER_CLOCKWISE) && (!inverseOfM) == m && m != inverseOfM,
          "Move operator! gives the inverse");

    Algorithm a("R U"), b("F");
    check((a + b).toString() == "R U F", "Algorithm operator+");
    Algorithm c = a; c += b;
    check(c == a + b, "Algorithm operator+= and ==");
    check((a * 2).toString() == "R U R U" && (2 * a) == (a * 2) && (a * 0).empty(), "Algorithm operator* (both orders)");
    check((!Algorithm("R U' F2")).toString() == "F' F' U R'", "Algorithm operator! reverses and inverts");
    check(a[1] == Move(Face::UP, Direction::CLOCKWISE), "Algorithm operator[]");
    check(throwsType<std::out_of_range>([&] { a[5]; }), "Algorithm operator[] range check");
    check(throwsType<std::invalid_argument>([&] { a * -1; }), "Algorithm operator* rejects negative counts");

    std::ostringstream out;
    out << Vector3Int(1, 0, -1) << " " << Move(Face::BACK, Direction::COUNTER_CLOCKWISE) << " " << Algorithm("U D");
    check(out.str() == "(1, 0, -1) B' U D", "operator<< for Vector3Int, Move and Algorithm");

    std::ostringstream net;
    net << RubiksCube();
    check(net.str().find("2D Net") != std::string::npos, "friend operator<< prints the cube net");
}

int main() {
    std::cout << "=== Rotation tests ===\n";            testRotations();
    std::cout << "=== Polymorphism tests ===\n";         testPolymorphism();
    std::cout << "=== Copy and equality tests ===\n";    testCopyAndEquality();
    std::cout << "=== Command / undo tests ===\n";       testCommands();
    std::cout << "=== Parser and exception tests ===\n"; testParser();
    std::cout << "=== Template tests ===\n";             testTemplates();
    std::cout << "=== Operator tests ===\n";             testOperators();

    std::cout << "\nPassed: " << g_passed << "   Failed: " << g_failed << "\n";
    return g_failed == 0 ? 0 : 1;
}
