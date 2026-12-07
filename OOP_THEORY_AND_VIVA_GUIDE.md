# Design and Implementation of a Rubik's Cube Simulator Using Object-Oriented Programming in C++

---

## 1. Project Abstract
The objective of this project is to design, model, and implement an interactive **3D Rubik's Cube Simulator** in C++ by strictly adhering to foundational **Object-Oriented Programming (OOP)** paradigms and the **Model-View-Controller (MVC)** architectural pattern. 

Rather than treating the 3x3x3 Rubik's puzzle as a flat array of 54 arbitrary numbers or colors, the software models the real-world physical mechanical assembly: an aggregate of 26 autonomous **Cubelets** (corner, edge, and center blocks) coordinated by a central **RubiksCube** composite entity. The presentation layer uses **Raylib** to render an interactive 3D scene featuring an orbit camera, colored sticker geometry, and a 2D telemetry HUD. 

The simulator supports face rotations (`U`, `D`, `L`, `R`, `F`, `B` and counter-clockwise inverses), random scrambling, state resets, move history telemetry, and an automated monochromatic solved-state verification algorithm.

---

## 2. System Architecture & Class Diagram

The application implements a strict **Model-View-Controller (MVC)** separation:
* **Model (`RubiksCube`, `Cubelet`, `Types`)**: Pure domain logic and mathematical 3D cube state. Completely independent of graphics.
* **View (`CubeRenderer`)**: Handles Raylib 3D rendering (orbit camera, sticker quads, 2D HUD telemetry).
* **Controller (`SimulatorApp`)**: Coordinates the application loop, reads user input, and updates the model and view.

```mermaid
classDiagram
    direction TB
    class CubeColor {
        <<enumeration>>
        White, Yellow, Green, Blue, Red, Orange, None
    }

    class Face {
        <<enumeration>>
        UP, DOWN, LEFT, RIGHT, FRONT, BACK
    }

    class Direction {
        <<enumeration>>
        CLOCKWISE, COUNTER_CLOCKWISE
    }

    class Vector3Int {
        +int x
        +int y
        +int z
        +operator==(other) bool
    }

    class Move {
        +Face face
        +Direction direction
        +toNotation() string
    }

    class Cubelet {
        -Vector3Int m_position
        -array~CubeColor, 6~ m_faces
        +Cubelet(Vector3Int pos, array faces)
        +getPosition() Vector3Int
        +getFaceColor(Face face) CubeColor
        +hasFace(Face face) bool
        +isCorner() bool
        +isEdge() bool
        +isCenter() bool
        +rotateX(Direction dir) void
        +rotateY(Direction dir) void
        +rotateZ(Direction dir) void
    }

    class RubiksCube {
        -vector~Cubelet~ m_cubelets
        -vector~Move~ m_history
        -int m_moveCount
        -initSolvedState() void
        -findCubeletAt(int x, int y, int z) Cubelet*
        +RubiksCube()
        +rotateFace(Face face, Direction dir) void
        +scramble(int moves) void
        +reset() void
        +isSolved() bool
        +getMoveCount() int
        +getHistory() vector~Move~
        +getStickerColor(Face face, int r, int c) CubeColor
        +printNet() void
    }

    class CubeRenderer {
        -Camera3D m_camera
        -float m_cameraAngleH
        -float m_cameraAngleV
        -float m_cameraDistance
        +updateCamera() void
        +render(RubiksCube cube) void
    }

    class SimulatorApp {
        -RubiksCube m_cube
        -CubeRenderer m_renderer
        -handleInput() void
        +run() void
    }

    RubiksCube *-- Cubelet : Composes 26 Cubelets
    RubiksCube o-- Move : Records history
    Cubelet *-- Vector3Int : Spatial position
    Cubelet ..> CubeColor : Holds 6 face colors
    SimulatorApp *-- RubiksCube : Coordinates Model
    SimulatorApp *-- CubeRenderer : Coordinates View
    CubeRenderer ..> RubiksCube : Reads state to render
```

---

## 3. Core OOP Concepts Demonstrated

### A. Encapsulation & Data Hiding
* **Definition**: Bundling data with the functions that operate on it and restricting direct access to internal representations.
* **Implementation**:
  * In `Cubelet`, the position coordinate `m_position` and sticker colors `m_faces` are strictly `private`. External modules cannot arbitrarily corrupt a cubelet's coordinate or repaint a sticker without applying a physically valid rotation.
  * In `RubiksCube`, the 26 `Cubelet` objects are stored in a `private std::vector`. Clients cannot reach in and tamper with an individual cubelet directly.
* **Benefit**: Ensures the invariant that total colors (9 White, 9 Yellow, 9 Red, 9 Orange, 9 Green, 9 Blue) remain conserved at all times.

### B. Composition ("Has-A" Relationship)
* **Definition**: A design technique where complex types are assembled from other objects rather than relying on deep inheritance.
* **Implementation**:
  * `RubiksCube` **has-a** collection of 26 `Cubelet` objects (`RubiksCube *-- Cubelet`).
  * `SimulatorApp` **has-a** `RubiksCube` and **has-a** `CubeRenderer`.
* **Why Composition is Superior to Inheritance Here**:
  * A Rubik's cube is **not** a "kind of" Cubelet (Inheritance / "Is-A" would be fundamentally flawed). It is a physical aggregate.
  * Composition matches real-world mechanical decomposition.

### C. Abstraction & MVC Decoupling
* **Definition**: Exposing only essential interface details to the user while concealing underlying algorithmic and mathematical complexity.
* **Implementation**:
  * Client code simply calls:
    ```cpp
    cube.rotateFace(Face::FRONT, Direction::CLOCKWISE);
    if (cube.isSolved()) { /* ... */ }
    ```
  * The Model (`RubiksCube`) knows nothing about Raylib, OpenGL, or shaders. It only knows cube mathematics.
  * The View (`CubeRenderer`) inspects the model through public read-only getters.
  * This allows the exact same model to be rendered in **both** full 3D with Raylib and 2D ASCII in the terminal.

### D. Strong Typing & Scoped Enums (`enum class`)
* **Definition**: Using scoped, strongly typed enumerations instead of primitive integer constants or strings.
* **Implementation**:
  * `CubeColor::White`, `CubeColor::Green`, etc. (PascalCase avoids macro collisions with external graphics headers).
  * `Face::UP`, `Face::DOWN`, `Face::LEFT`, etc.
  * `Direction::CLOCKWISE`, `Direction::COUNTER_CLOCKWISE`.
* **Benefit**: Eliminates "magic numbers" and guarantees strict compile-time type safety.

### E. Constructors & Member Initializer Lists
* **Definition**: Initializing members before the constructor body executes.
* **Implementation**:
  ```cpp
  Cubelet::Cubelet(Vector3Int pos, const std::array<CubeColor, 6>& faces)
      : m_position(pos), m_faces(faces) {
  }
  ```
* **Benefit**: Eliminates redundant default construction followed by assignment; guarantees instances are born in a valid state.

### F. Const-Correctness
* **Definition**: Enforcing immutability on member functions that do not alter the object's observable state.
* **Implementation**:
  * `bool isSolved() const;`
  * `Vector3Int getPosition() const;`
  * `CubeColor getFaceColor(Face face) const;`
  * `void render(const RubiksCube& cube) const;`
* **Benefit**: Guarantees that inspection methods cannot inadvertently introduce side-effects or mutate puzzle state.

---

## 4. Mathematical Model & Rotation Mechanics

### A. Coordinate System
The Rubik's cube is centered at $(0,0,0)$ in a 3D Cartesian grid where $x, y, z \in \{-1, 0, 1\}$:
* **$+X$**: Right face (Red)
* **$-X$**: Left face (Orange)
* **$+Y$**: Up face (White)
* **$-Y$**: Down face (Yellow)
* **$+Z$**: Front face (Green)
* **$-Z$**: Back face (Blue)

There are $3 \times 3 \times 3 = 27$ positions. The central core $(0,0,0)$ has no visible stickers and is omitted, leaving exactly **26 cubelets**:
* **8 Corners**: $|x| + |y| + |z| = 3$ (3 visible stickers)
* **12 Edges**: $|x| + |y| + |z| = 2$ (2 visible stickers)
* **6 Centers**: $|x| + |y| + |z| = 1$ (1 visible sticker)

### B. 90-Degree Rotation Transformations
When a face is rotated clockwise 90 degrees around an axis, two things change simultaneously for all 9 cubelets on that plane:
1. **Spatial Coordinates $(x, y, z)$ Permute**:
   * Around $+Z$ (Front Face): $(x', y') = (y, -x)$, $z' = z$
   * Around $+Y$ (Up Face): $(x', z') = (-z, x)$, $y' = y$
   * Around $+X$ (Right Face): $(y', z') = (z, -y)$, $x' = x$
2. **Sticker Orientations Permute**:
   * For $+Z$ rotation:
     $$\text{UP} \to \text{RIGHT} \to \text{DOWN} \to \text{LEFT} \to \text{UP}$$
   * For $+Y$ rotation:
     $$\text{BACK} \to \text{RIGHT} \to \text{FRONT} \to \text{LEFT} \to \text{BACK}$$
   * For $+X$ rotation:
     $$\text{UP} \to \text{BACK} \to \text{DOWN} \to \text{FRONT} \to \text{UP}$$

---

## 5. Solved-State Verification Algorithm

The puzzle is defined as solved if and only if **all 6 outer faces are monochromatic**.

Rather than hard-coding fixed colors to fixed positions (which breaks if the entire cube is reoriented in space), the algorithm dynamically:
1. Locates the **center piece** for each of the 6 faces:
   * $\text{UP Center} = (0, 1, 0)$
   * $\text{DOWN Center} = (0, -1, 0)$
   * $\text{LEFT Center} = (-1, 0, 0)$
   * $\text{RIGHT Center} = (1, 0, 0)$
   * $\text{FRONT Center} = (0, 0, 1)$
   * $\text{BACK Center} = (0, 0, -1)$
2. Reads the reference color $C_f$ of that center piece.
3. Loops over all 9 cubelets $(r \in [0..2], c \in [0..2])$ belonging to that face.
4. If `getStickerColor(face, r, c) != referenceColor`, the algorithm short-circuits and immediately returns `false`.
5. If all 54 outer stickers match their respective face centers, it returns `true`.

---

## 6. How to Build & Run (Terminal & VS Code)

### Option 1: Using VS Code
1. Open **VS Code**.
2. Click **File $\rightarrow$ Open Folder...** and select `C:\Users\Sandeep\Documents\rubix cube simulator`.
3. Press `Ctrl + Shift + B` to trigger the default build task.
4. Press `F5` to run with full debugging!

### Option 2: Using the Command Prompt / Terminal
From the project folder:
```cmd
build.bat
```
Then run:
* **3D Raylib Mode**:
  ```cmd
  build\rubiks_cube.exe
  ```
* **Terminal CLI Mode**:
  ```cmd
  build\rubiks_cube.exe --cli
  ```

### 3D Mode Controls & Clean Minimalist UI:
* **Unrestricted 360° Spherical Orbit (Upside Down Support)**:
  * Click and drag the mouse or hold **Arrow Keys** (Left/Right/Up/Down) to tilt and orbit the cube full 360° horizontally and vertically—even completely upside down—without any walls or jumping flips.
  * You can make face moves from any angle!
* **Dedicated Keyboard Face Rotations**:
  * `U` = Up (White)
  * `D` = Down (Yellow)
  * `L` = Left (Orange)
  * `R` = Right (Red)
  * `F` = Front (Green)
  * `B` = Back (Blue)
  * **Counter-Clockwise (Inverse)**: Hold **`SHIFT`** while pressing any face key (e.g., `Shift + U` for `U'`).
* **Quick Actions**:
  * **Scramble**: Press **`S`**, **`SPACE`**, or click the compact `[Scramble (S)]` button.
  * **Reset to Solved**: Press **`ENTER`**, **`BACKSPACE`**, or click the compact `[Reset (Enter)]` button.
  * **One-Click 360° Spin**: Press **`T`** or click the `[360° Spin (T)]` button for a smooth 360° turn.
  * **Auto 360° Turntable**: Press **`A`** or click the `[Auto 360° (A)]` button to toggle continuous showcase rotation.
* **Exit**:
  * Click the prominent Red **`[X] EXIT`** button at the top-right corner, or press **`ESC`**.
* **Clean & Unobstructed 3D View**:
  * Bulky side panels were completely removed.
  * Minimalist toolbar floats compactly at the very bottom edge (32px high), leaving over 90% of the screen crystal-clear for the 3D cube!
