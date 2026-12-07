# 🧊 CubeForge 3D – Rubik's Cube Simulator

A 3D interactive Rubik's Cube simulator developed using **C++14 and Raylib**, demonstrating Object-Oriented Programming concepts, operator overloading, inheritance, polymorphism, templates, and exception handling.

The project provides both a graphical 3D interface and a command-line interface (CLI) to interact with and manipulate a virtual Rubik's Cube.

## 🚀 Features

### 🎮 3D Interactive Simulation
- Interactive 3D Rubik's Cube visualization using Raylib.
- Rotate individual cube faces.
- Scramble the cube with random moves.
- Reset the cube to its solved state.
- Automatic 360° rotation and one-click spin.
- Undo and Redo functionality.
- Keyboard shortcuts and on-screen controls.

### 💻 Console Mode
- Perform Rubik's Cube moves through terminal commands.
- Execute multiple moves in a single sequence.
- Scramble and reset the cube.
- View move history.
- Check whether the cube is solved.
- Undo and redo previous operations.
- Repeat algorithms and calculate inverse algorithms.

### 🧪 Testing
- Includes 63 self-checking tests.
- Tests core cube operations and implementation.
- Covers algorithms, commands, templates, and exception handling.

## 🛠️ Technologies Used

- **Programming Language:** C++14
- **Graphics Library:** Raylib
- **Compiler:** GCC / MinGW
- **IDE:** Visual Studio Code
- **Build System:** Batch scripts and Makefile

## 📂 Project Structure

```text
CubeForge3D/
│
├── src/
│   ├── main.cpp
│   ├── Cubelet.cpp
│   ├── RubiksCube.cpp
│   ├── CubeRenderer.cpp
│   ├── SimulatorApp.cpp
│   ├── ConsoleApp.cpp
│   ├── MoveParser.cpp
│   ├── Algorithm.cpp
│   └── Command.cpp
│
├── include/
│   ├── Cubelet.hpp
│   ├── RubiksCube.hpp
│   ├── CubeRenderer.hpp
│   ├── SimulatorApp.hpp
│   ├── ConsoleApp.hpp
│   ├── MoveParser.hpp
│   ├── Algorithm.hpp
│   ├── Command.hpp
│   ├── Stack.hpp
│   ├── Grid3.hpp
│   ├── Types.hpp
│   ├── Exceptions.hpp
│   └── Utils.hpp
│
├── tests/
│   └── test_endsem.cpp
│
├── lib/
│   └── Raylib libraries
│
├── .vscode/
├── Makefile
├── build.bat
├── build_and_run.bat
├── ENDSEM_CHANGES.md
└── OOP_THEORY_AND_VIVA_GUIDE.md
```

## 🧠 OOP Concepts Implemented

This project demonstrates several important C++ Object-Oriented Programming concepts.

| Concept | Implementation |
|---|---|
| Encapsulation | Classes such as `RubiksCube` and `Cubelet` |
| Inheritance | `Cubelet` → `CornerCubelet`, `EdgeCubelet`, `CenterCubelet` |
| Polymorphism | Virtual functions and runtime polymorphism |
| Abstraction | Abstract base classes and pure virtual functions |
| Operator Overloading | Custom operators for `Move`, `Algorithm`, `RubiksCube`, etc. |
| Templates | `Stack<T>`, `Grid3<T>` |
| Exception Handling | Custom exception hierarchy and try-catch blocks |
| Composition | Cube and command management |
| STL | Vectors, arrays, smart pointers and other containers |

### Design Patterns
- **Command Pattern:** Used to execute, undo, and redo cube operations.
- **MVC-style separation:** Separates cube logic, rendering, and application control.

## ⚙️ Installation and Setup

### Prerequisites

Make sure you have:

1. Windows operating system.
2. GCC / MinGW C++ compiler.
3. C++14 support.
4. Raylib library.

The project includes Raylib headers and libraries in the `include/` and `lib/` directories.

### Step 1: Clone the Repository

```bash
git clone https://github.com/saisandeep-28/rubixcube-simulator.git
```

### Step 2: Navigate to the Project

```bash
cd rubixcube-simulator
```

### Step 3: Build and Run

Run the provided batch script:

```bash
build_and_run.bat
```

The script builds the application and provides a menu to choose between:

1. Run 3D application.
2. Run console mode.
3. Run self-test program.
4. Exit.

Alternatively, compile using:

```bash
build.bat
```

**Note:** Make sure the Raylib runtime DLL is available to the executable when running the application.

## 🎯 Console Commands

Launch the console version:

```bash
build/rubiks_cube.exe --cli
```

| Command | Description |
|---|---|
| `R` | Rotate right face clockwise |
| `U` | Rotate upper face clockwise |
| `F` | Rotate front face clockwise |
| `R'` | Rotate right face anticlockwise |
| `R2` | Rotate right face twice |
| `R U R' U'` | Execute a sequence of moves |
| `scramble` | Scramble the cube |
| `reset` | Reset the cube |
| `check` | Check solved state |
| `history` | Display move history |
| `undo` | Undo the previous command |
| `redo` | Redo the previous command |
| `repeat 6 R U R' U'` | Repeat an algorithm six times |
| `inverse R U' F2` | Display inverse algorithm |
| `pieces` | Demonstrate runtime polymorphism |
| `demo` | Demonstrate operators, templates and exceptions |
| `theory` | Display implemented OOP concepts |
| `help` | Display available commands |
| `exit` | Exit the application |

## ⌨️ Keyboard Controls

| Key | Action |
|---|---|
| `S` / `SPACE` | Scramble cube |
| `ENTER` / `BACKSPACE` | Reset cube |
| `Z` | Undo |
| `X` | Redo |
| `T` | One-click 360° spin |
| `A` | Automatic 360° rotation |
| `ESC` | Exit application |

Individual face rotations are also supported through keyboard controls and on-screen buttons.

## 🧪 Running Tests

The project includes a self-testing program containing 63 checks.

Run the test option from:

```bash
build_and_run.bat
```

Select option `3` to compile and execute the tests.

## 📚 Documentation

Additional documentation is available in the repository:

- `OOP_THEORY_AND_VIVA_GUIDE.md` – Explanation of OOP concepts used in the project.
- `ENDSEM_CHANGES.md` – Details of the end-semester extensions and implementation.

## 👨‍💻 Author

**Sai Sandeep Sarepaka**

GitHub: [@saisandeep-28](https://github.com/saisandeep-28)

## ⭐ Support

If you find this project interesting, consider giving the repository a star!

---

**Built with C++ and Raylib.*