# CubeForge 3D: End-Sem Version (extension of the mid-sem project)

The mid-sem classes (`Cubelet`, `RubiksCube`, `CubeRenderer`, `SimulatorApp`, `Types.hpp`)
are all still here and still do the same job. The end-sem version extends them with the topics
taught after mid-sem: operator overloading, inheritance, polymorphism internals, templates and
exception handling.

## Concept mapping

| Topic (slides 06 to 10) | Where it is used |
|---|---|
| Operator overloading | `Vector3Int` (`+ - unary- +=`), `Move` (`== != !`), `Algorithm` (`+ += * ! [] == !=` and non-member `n * algorithm`), `RubiksCube` (`== != << Move`, `<< Algorithm`, friend `<<`), `Grid3` (`()`, `== !=`), `Cubelet` (`== !=`), stream `<<` for `Vector3Int`, `Move`, `Face`, `CubeColor`, `Direction`, `Cubelet`, `Algorithm`, `Grid3` |
| Inheritance | `Cubelet` is the base of `CornerCubelet`, `EdgeCubelet`, `CenterCubelet`. `Command` is the base of `FaceTurnCommand`, `AlgorithmCommand`, `ScrambleCommand`. `CubeException` is the base of `InvalidMoveException`, `EmptyHistoryException`, `InvalidStateException`. |
| Polymorphism and its internals | Virtual functions called through `Cubelet*` and `Command*`; pure virtual functions (`clone`, `getTypeName`, `getStickerCount`, `execute`, `undo`, `describe`); abstract classes; virtual destructors; `override` and `final`; virtual `clone()` (virtual copy constructor); `dynamic_cast`; the `pieces` command prints `sizeof` to show the hidden vptr |
| Templates | Class templates `Stack<T>` and `Grid3<T>`; function template `joinToString`; member template `Grid3::countIf`; `Stack<std::unique_ptr<Command>>` (template with a move-only type) |
| Exception handling | `Exceptions.hpp` hierarchy; `throw` in `MoveParser`, `Algorithm`, `RubiksCube::undoLastMove`, `Cubelet::create`, `Stack`, `Grid3`; `try / catch` with several handlers in `ConsoleApp::run`; exception translation in `CommandManager::undo/redo`; catch-all in `main` |

## What changed, file by file

| File | Change |
|---|---|
| `Types.hpp` | Added operators to `Vector3Int` and `Move`; stream `<<` for the enums |
| `Cubelet.hpp/.cpp` | Now an abstract base class with three derived classes and a factory method `create()` |
| `RubiksCube.hpp/.cpp` | Holds `unique_ptr<Cubelet>`; deep copy; `undoLastMove`; `getFaceGrid`; operators; `printNet(ostream&)`; `isSolved` uses `Grid3`; the scramble no longer avoids U on its first move |
| `Exceptions.hpp` (new) | Exception hierarchy |
| `Stack.hpp`, `Grid3.hpp`, `Utils.hpp` (new) | Templates |
| `MoveParser.hpp/.cpp` (new) | Move parsing moved out of `main.cpp`, now throws exceptions |
| `Algorithm.hpp/.cpp` (new) | A sequence of moves with overloaded operators |
| `Command.hpp/.cpp` (new) | Command hierarchy and `CommandManager` (undo and redo) |
| `ConsoleApp.hpp/.cpp` (new) | The console mode, moved from `main.cpp` into a class; new commands `undo redo repeat inverse pieces demo` |
| `SimulatorApp`, `CubeRenderer` | All moves go through `CommandManager`; Undo and Redo buttons and keys Z and X; renderer reads the new pointer storage |
| `main.cpp` | Only picks a mode, with top-level exception handlers |
| `tests/test_endsem.cpp` (new) | 63 self-checking tests (replaces the old `test_rotation.cpp`) |

## New things to try

Console mode (`rubiks_cube.exe --cli`): `R`, `R'`, `undo`, `redo`, `repeat 6 R U R' U'`,
`inverse R U' F2`, `pieces`, `demo`, `R banana` (shows exception handling).

3D window: Undo and Redo buttons under the move panel, or keys Z and X.

## Build and test

`build_and_run.bat` builds the program. Menu option 3 builds and runs the self-test program.
No executable is part of the submission.
