# Geometry — 3D Chess with Hyperbolic Visualization

A C project combining a 3D-rendered chess game with hyperbolic geometry visualization, built with OpenGL/GLUT. Renders chess pieces as tessellated 3D meshes on an 8x8 board and displays inverted cubic lattices to explore spherical inversion (hyperbolic space).

---

## Dependencies

- **OpenGL** (`libGL`)
- **GLUT** (`libGLU`, `libglut`)
- **C math library** (`libm`)
- **GCC** (or any C compiler)

On Debian/Ubuntu:
```
sudo apt install freeglut3-dev libglu1-mesa-dev
```

---

## Compilation

```
gcc Main.c list.c Matrix.c Vector3D.c Peon.c Tablero.c Pieza.c geometry.c -lm -lGL -lGLU -lglut
```

> **Note:** There is no Makefile. The command above must be run manually from the project root.

---

## Controls

| Key | Action |
|-----|--------|
| `w` / `a` / `s` / `d` | Move cursor (also `i`/`j`/`k`/`l` as alternates) |
| `p` | Select / place a piece at cursor position |
| `o` | Toggle between chess board view and hyperbolic lattice view |
| `r` | Rotate board clockwise |
| `R` | Rotate board counter-clockwise |

After execution you start in the **hyperbolic lattice view**. Press `o` to switch to the chess board.

---

## Architecture

### Dependency Graph

```
Vector3D.h/c ──→ Matrix.h/c ──→ list.h/c
     │                │              │
     └────────┬───────┘              │
              ↓                      │
         geometry.h/c ←── Peon.h/c ──┘
              │              │
              ├── Pieza.h/c ──┤
              │              │
              └── Tablero.h/c ┘
                      │
                      ↓
                   Main.c
              testingGeometry.c  (standalone earlier test version)
```

### Layered Design

| Layer | Files | Responsibility |
|-------|-------|----------------|
| **Math** | `Vector3D`, `Matrix`, `list` | 3D vector algebra, matrix ops, linked list, Dijkstra, rotation matrices |
| **Geometry** | `geometry` | Simplices (triangular facets), cube meshes, cubic lattices, spherical inversion |
| **Pieces** | `Peon`, `Pieza` | 3D mesh generation for chess pieces; piece identity, color, and board position |
| **Board** | `Tablero` | Board state (8x8 matrix), piece placement, movement validation for all 6 piece types |
| **App** | `Main` | OpenGL init, render loop, keyboard input, animation timer |

---

## File-by-File Explanation

### `Vector3D.h` / `Vector3D.c`
Core 3D vector math library. Provides:
- **Creation:** `initVector3D(x,y,z)`, `startVector3D(x,y,z)`
- **Mutation:** `updateVector3D()`, `updateVector3D1()`
- **Arithmetic:** `add()`, `sub()`, `scale()`, `updateAdd()`, `updateSub()`
- **Products:** `dot()` (scalar product), `cruz()` (cross product)
- **Utilities:** `norma()` (magnitude), `unit()` (normalization), `distance()`, `equalVector()`, `vencidad()` (neighborhood check)
- **Spherical inversion:** `inversion3D(p, r, gamma)` — maps point `p` through a sphere of radius `r` centered at `gamma`. The inversion formula is `p' = gamma + (r²/d) * unit(p - gamma)`. This is the mathematical core of the hyperbolic lattice visualization.

### `Matrix.h` / `Matrix.c`
Matrix operations and 3D rotation system:
- **MATRIZ:** 2D dynamic array of `double` with dimensions `m x n`
- **MatrixV:** 2D dynamic array of `Vector3D`
- **`rotationMats`:** A struct bundling a Z-axis rotation matrix (`rotZ`), its column vectors (`aX`, `aY`, `aZ`), an auxiliary vector (`aux`), and the angle `theta`. Used throughout the rendering pipeline to rotate every vertex and normal.
- **`initRotation(theta)`:** Creates a 3x3 Z-rotation matrix for angle `theta`
- **`updateRotation(U, theta)`:** Updates the rotation matrix and its column vectors
- **`matMult3D()`:** Multiplies a 3x3 matrix by a Vector3D
- **`rot3D(U, v)`:** Applies the rotation in `U` to vector `v`, storing the result in `U->aux`. Both vertices and normals pass through this before OpenGL rendering.
- **`dijkstraW()`:** Dijkstra's shortest-path algorithm on weighted adjacency matrices (appears unused in the chess/graphics paths, likely experimental)
- **`vecindadR()`:** Finds neighboring vertices from an adjacency matrix

### `list.h` / `list.c`
Singly-linked list of integers (`struct lista { int a; struct lista *sig; }`). Provides:
- **CRUD:** `creaEL()` (create node), `push()`, `getLista()`, `replaceIntoLista()`, `removeSub()`
- **Sorting:** `insertionSort()`, `heapSort()` (with `heapify()`), `mergeSort()` (with `merge()` and `cut()`)
- **Search:** `binarySearch()`
- **Utilities:** `flipLista()`, `swap()`, `lengthLista()`, `firstLista()`, `lastLista()`, `getSmallLista()` (non-double-pointer variant)

Used primarily by `dijkstraW()` in Matrix.c and its helper `vecindadR()`.

### `geometry.h` / `geometry.c`
The central geometry engine (789 lines). Defines and operates on:

- **`Simplex`:** A triangular facet — 3 vertices plus a precomputed normal vector. Created via `facet(a,b,c)` which computes the normal as `unit(cross(b-a, c-a))`.
- **`MatrixMesh`:** A 2D grid of `Simplex` pointers (`Simplex**`). Each chess piece stores its surface as a MatrixMesh where each row is a "ring" of facets around the piece's vertical axis.
- **`Cube3D`:** A unit cube defined by 8 vertices and 12 triangular facets (6 faces × 2 triangles each). Built by `initCube3D()`.
- **`MatrixCube` / `MatrixCube3`:** 2D and 3D arrays of `Cube3D` structs.
- **`CubicLattice3D`:** A 2D grid of cubes forming a flat lattice. `initCubicLattice3D()` spaces cubes at `2*r` intervals.
- **`CubicLattice3D3`:** A full 3D grid of cubes used for the "discrete sphere" visualization.
- **`SelectorPiece`:** A flat rectangular box rendered under the cursor to indicate the selected board cell.
- **`initInversive3D()`:** Creates a cube and applies spherical inversion to all its vertices — this is how the hyperbolic lattice is built. Each cube in the inverted lattice has its 8 vertices pushed through `inversion3D()`.
- **Rendering:** `renderFacet()` is the core OpenGL draw call — it applies rotation via `rot3D()`, sets a color by modulo class, and emits a `GL_TRIANGLES` with normals. `renderCube3D()` draws all 12 facets of a cube. `renderLattice()` draws the checkerboard lattice. `renderInvLattice()` draws the hyperbolic inverted lattice with position animation.

### `Peon.h` / `Peon.c`
Generates and renders the 3D meshes for all chess pieces. Despite the name "Peon" (pawn), this file contains **all six piece types**. Each piece is constructed as a **surface of revolution** — concentric rings of points at different heights and radii, connected by triangular facets:

| Function | Piece | Layers | Facet rows | Notes |
|----------|-------|--------|------------|-------|
| `initPeon()` | Pawn | 6 rings | 10 | Simple stacked cylinders |
| `initTorre()` | Rook | 6 rings | 10 | Wider middle section |
| `initArfil()` | Bishop | 6 rings | 10 | Tapered profile, offset at layer 2 |
| `initReina()` | Queen | 12 rings | 18 | Data-driven via `sculpture` matrix; layers 6-7 oscillate with `sin(var)` |
| `initRey()` | King | 18 rings | 24 | Tallest piece; layers 13-17 oscillate with `cos(var)`; top cross |
| `initCaballero()` | Knight | 10 rings | 16 | Asymmetric shape with side lobes (layers 4-6 are the horse head, layers 7-9 the main body) |

The Queen, King, and Knight use a **data-driven approach**: a `sculpture` matrix stores `(radius, height)` pairs for each layer, making them more flexible than the hardcoded Pawn/Rook/Bishop.

Each piece has a corresponding `update*()` function that recomputes all vertex positions relative to a new board position, and a `render*()` function that redraws all facets. Color is determined by the `white` bool (white pieces get `mod=0` = gray; black pieces get `mod=1` = red).

### `Pieza.h` / `Pieza.c`
Chess piece **identity and logic** layer. Defines:
- **`struct Pieza`:** Every possible piece identity as boolean flags (`Pawn_01`, `Tower_00`, `King_37`, etc.), plus position (`posX`, `posY`), color (`blanco`), alive status (`muerto`), a numeric `code` (1101-1800 range), and selection state. Note: a single `Pieza` struct can represent any piece — the flags act as a union/discriminator. The `code` field is the effective unique identifier.
- **`struct Selector`:** Cursor state — current position, whether a piece is selected, the selected cell coordinates.
- **32 initializer functions:** `initPawn_0()` through `initCaballero_1()`. Each takes a `bool white` and returns a `Pieza` with the appropriate position, code, and flag set. White/black variants of the same piece type are handled by the same function via the boolean parameter.
- **Code ranges:** Pawns 1101-1200, Towers (Rooks) 1200-1300, Arfiles (Bishops) 1300-1400, Queens 1500-1600, Kings 1600-1700, Knights 1700-1800.

### `Tablero.h` / `Tablero.c`
Board state and **movement validation**. This is the most complex file (983 lines).

- **`struct Tablero`:** Contains:
  - `codigoActualPieza` — 8x8 matrix of piece codes (0 = empty, 1100+ = occupied)
  - `boolVar` — 8x8 matrix of faction: `1.0` = white, `2.0` = black, `0.0` = empty
  - `posVec` — 8x8 matrix of Vector3D positions (unused)
  - Board position, radius, and rotation state
  
- **`initTablero(testdrive, R, p, U)`:** Sets up the starting chess position by populating the 8x8 matrices. Uses an infamous **25+ levels of nested if-else** — one branch per board cell — assigning the correct piece code and faction.

- **`drawPieza()`:** For each piece, scans the 8x8 board matrix to find the cell matching the piece's code, computes the world-space position, and dispatches to the correct render function based on the code range.

- **`activateSelection()`:** The movement engine. When a piece is selected and a target cell is chosen, this function validates the move according to chess rules:
  - **Pawn:** Moves forward 1 (or 2 from starting rank). Captures diagonally. Edge-column handling differs for column 0 vs column 7.
  - **Knight:** L-shaped moves (2+1 in any direction).
  - **King:** One square in any direction (8-neighborhood).
  - **Arfil (Bishop):** Any number of squares diagonally (but collision detection is **not implemented** — the function accepts any diagonal distance without checking intermediate squares).
  - **Torre (Rook):** Any number of squares horizontally or vertically (same missing collision detection).
  - **Queen:** Union of Bishop + Rook movement (same missing collision detection).
  
  Movement validation checks: the target cell must be empty (`0.0`) or occupied by an opponent (`2.0` for white, `1.0` for black). The code is heavily duplicated — the white and black branches for each piece type are copy-pasted with the faction check inverted.

- **`drawSelector()`:** Renders the selector cursor box at the current cursor position on the board.

### `Main.c`
Application entry point and OpenGL orchestration (485 lines):
- **Global state:** ~40 global variables including all piece structs, lattice structs, rotation matrices, cursor position, and animation counters. All piece initialization happens once when `cycle == 0`.
- **`display()`:** The render callback. Two modes: chess board view (`showBoard` odd) shows the board lattice + all 32 pieces + cursor; hyperbolic view (`showBoard` even) shows 7 inverted lattice planes at different Z-depths (`latticeInv_3` through `latticeInv3`) creating a layered hyperbolic space effect.
- **`init()`:** OpenGL setup — lighting, depth testing, perspective projection (40° FOV), camera at (5, 0, 6) looking at origin.
- **`TimerFunction()`:** Called every 20ms. Increments animation variables (`theta` for rotation, `var`/`var1` for piece oscillation, `gamma1` for hyperbolic lattice animation). The board's Z position oscillates: `0.06 * cos(var) + 0.6`.
- **`keyboard()`:** WASD/arrow-key-like cursor movement, piece selection (`p`), view toggle (`o`), rotation (`r`/`R`).
- **`ProcessMenu()`:** Antialiasing toggle (smoothing on/off).

### `testingGeometry.c`
An earlier, simpler test version (217 lines). Key differences from Main.c:
- Does **not** render 3D piece meshes — draws only the board and selector
- No hyperbolic lattice visualization
- Different camera position (5, 0, 4 vs 5, 0, 6)
- Simpler keyboard handler (no rotation, no view toggle)
- **Includes `chessMeshes.h` which does not exist** in the repository — this file cannot compile as-is
- Uses a different `initTablero()` signature (1 argument instead of 4)
- Serves as a historical snapshot of early development

---

## How It All Fits Together

### Initialization Flow
```
main()
  ├─ glutInit()            — OpenGL window setup
  ├─ ProcessMenu(1)         — enable antialiasing
  ├─ init(theta)            — lighting, camera, projection
  │    └─ gluLookAt(5,0,6 → 0,0,0)
  ├─ glutDisplayFunc(display)
  ├─ glutKeyboardFunc(keyboard)
  └─ glutTimerFunc(20ms → TimerFunction)

display() [first frame, cycle==0]:
  ├─ inittSelector()        — cursor at (4,4)
  ├─ initSelectorPiece()    — cursor highlight box
  ├─ initTablero()          — populate 8x8 board with starting position
  ├─ initRotation(theta)    — Z-axis rotation matrix
  ├─ initCubicLattice3D()   — chess board checkerboard lattice
  ├─ initInvLattice3D() ×7  — 7 hyperbolic planes at z = -3, -2, -1, 0, 1, 2, 3
  ├─ initCubicLattice3D3()  — 25×25×25 discrete sphere
  └─ For each of 32 pieces:
       ├─ initPawn_0/.../initCaballero_1() → Pieza struct (identity + position)
       └─ initPeon/Torre/Arfil/Reina/Rey/Caballero() → Peon struct (3D mesh)
```

### Render Loop (every 20ms)
```
TimerFunction()
  ├─ Increment theta, var, var1, gamma1
  └─ glutPostRedisplay() → display()

display():
  ├─ Update rotation matrices (U, V, W)
  ├─ If chess view (showBoard%2 == 1):
  │    ├─ renderLattice(lattice, U)          — checkerboard
  │    ├─ For each of 32 pieces:
  │    │    drawPieza(tablaa, pieza, peon, U, var)
  │    │      ├─ Find piece code in 8x8 matrix
  │    │      ├─ Compute world position from board cell
  │    │      └─ Dispatch to renderPawn/Torre/Arfil/Reina/Rey/Caballero()
  │    │           └─ update*()  → recompute all vertices
  │    │           └─ For each facet ring: renderFacet()
  │    │                └─ rot3D() → apply rotation
  │    │                └─ glBegin(GL_TRIANGLES) → emit vertices
  │    ├─ moverSelector() + drawSelector()
  │    └─ activateSelection() → handle piece moves on 'p' press
  └─ If hyperbolic view:
       └─ renderInvLattice() ×7  — animated inverted cube lattices
```

### Piece Movement Flow
```
Keyboard 'p' → selection = true
  ↓
activateSelection(tablaa, &selector, selection)
  ├─ First press: records selected cell (selectedX, selectedY)
  ├─ Second press:
  │    ├─ Reads piece code and faction from board matrix
  │    ├─ Validates move based on piece type (pawn/knight/king/bishop/rook/queen)
  │    │    └─ Checks: is target empty or enemy? is move legal for piece type?
  │    ├─ If valid: updates board matrix (moves code to new cell, clears old)
  │    └─ If invalid: restores piece to original cell
  └─ Returns false (resets selection flag)
```

---

## Bad Practices & Issues

### Bugs

1. **`updateSub` actually adds** — `Vector3D.c:72-74`:
   ```c
   void updateSub(Vector3D * a, Vector3D b) {
       a->x = a->x + b.x;  // Should be a->x - b.x
       a->y = a->y + b.y;  // Should be a->y - b.y
       a->z = a->z + b.z;  // Should be a->z - b.z
   }
   ```
   This function is used in `updateInversion3D()`, meaning the spherical inversion produces incorrect results when updating in-place.

2. **`intervalo()` missing return on false path** — `Tablero.c:167-170`:
   ```c
   bool intervalo(double a, double b, double x) {
       if (a < x && x < b) return true;
       else false;  // Missing 'return' — undefined behavior
   }
   ```

3. **`testingGeometry.c:9` includes `"chessMeshes.h"`** which does not exist in the repository. This file cannot be compiled.

4. **`printMatrixMesh()` infinite loop risk** — `geometry.c:300`: the outer loop condition uses `j` instead of `i` (`for (i = 0; j < mesh.m; i++)`). Since `j` is uninitialized at that point, this is undefined behavior.

### Design Issues

5. **No Makefile.** The compile command only exists as text in this README.

6. **Massive code duplication in `Peon.c`.** `initPeon()`, `initTorre()`, and `initArfil()` are ~90% identical — only the hardcoded radii and heights per layer differ. The same duplication exists in their corresponding `update*()` and `render*()` functions. The Queen/King/Knight later evolved a data-driven approach (the `sculpture` matrix) that the simpler pieces should be refactored to use.

7. **25+ levels of nested if-else in `initTablero()`** — `Tablero.c:20-121`. Each of the 32 board cells has its own hardcoded branch. Should be replaced with a lookup table or initialization array.

8. **Memory leaks everywhere.** `malloc()` is called extensively throughout (`creaEspacioMatriz`, `creaMatrixMesh`, `creaMatrixCube`, `creaMatrix3Cube`, `creaEL`, `startVectorSpace`) but `free()` is never called. The program relies on the OS to reclaim memory on exit.

9. **Dozens of global variables in `Main.c`** — ~40 globals including all 32 piece structs, all lattice structs, animation counters, and cursor state. No encapsulation.

10. **Struct members abused as loop counters.** `CubicLattice3D`, `CubicLattice3D3`, and `Peon` all have `i1`, `j1`, `k1` (and `i`, `j`) fields that serve no purpose in the struct — they're used as scratch variables in `for` loops within render/update functions to avoid declaring local loop variables. This makes the structs larger, breaks `const` correctness, and prevents thread-safety.

11. **`sqrt((x)*(x))` used instead of `fabs(x)`** throughout the codebase. For example, `sqrt((auxColor - 1)*(auxColor - 1)) < 0.001` in `Tablero.c` to check if a value equals 1.0. A simple `fabs(auxColor - 1.0) < 0.001` would be clearer and faster.

12. **Piece movement validation has no collision detection for sliding pieces.** Bishops, Rooks, and Queens can jump through other pieces — the validation only checks the destination cell, not the path.

13. **Mixed Spanish/English naming.** `Tablero` (Board), `Peon` (Pawn/Piece mesh), `Pieza` (Piece), `Arfil` (Bishop), `Reina` (Queen), `Rey` (King), `Caballero` (Knight), `Torre` (Rook), `blanco` (white), `muerto` (dead), `prestado` (borrowed) mixed with English names like `Matrix`, `Cube`, `Lattice`, `Selector`. Makes the codebase harder to navigate for non-Spanish speakers.

14. **Hardcoded magic numbers.** Piece codes (1100-1800), faction values (1.0/2.0/0.0), board size (8×8), facet rows (10, 18, 24, 16), lattice dimensions (15×15, 25×25×25), and tessellation partitions (25) are all hardcoded. No named constants or enums.

15. **Inefficient board lookup.** `drawPieza()` scans the entire 8×8 matrix to find each piece's position every frame (32 pieces × 64 cells = 2048 iterations per frame). Should use direct position storage or a piece-to-cell map.

16. **The same `struct Peon` is used for all piece types** despite having fields (`layers`, `sculpture`, `ocilation`) that only apply to Queen/King/Knight. Simpler pieces carry dead weight.

17. **`testingGeometry.c` is dead code** — an earlier prototype that can't even compile due to the missing `chessMeshes.h` include. It should either be removed or properly maintained as a test.

18. **No test suite.** There are no unit tests, integration tests, or CI configuration.

19. **OpenGL immediate mode (glBegin/glEnd).** This is deprecated since OpenGL 3.0 (2008). Modern OpenGL uses vertex buffer objects (VBOs) and shaders, which would dramatically improve performance, especially for the cubic lattice rendering.

---

## Recommendations

1. **Add a Makefile** with proper targets (`all`, `clean`, `run`).
2. **Refactor piece mesh generation** to use the data-driven `sculpture` matrix approach for all piece types, eliminating the Pawn/Rook/Bishop duplication.
3. **Replace the 25-level nested if-else** in `initTablero()` with a static lookup table.
4. **Fix the bugs:** `updateSub`, `intervalo` return, `printMatrixMesh` loop condition.
5. **Add memory cleanup** — implement and call `free*()` functions, or refactor to use stack allocation where possible.
6. **Consolidate globals** into a `GameState` struct passed by pointer.
7. **Remove `i1`, `j1`, `k1`, `i`, `j` from structs** and use local loop variables.
8. **Replace `sqrt((x)*(x)) < eps` with `fabs(x) < eps`** everywhere.
9. **Implement path collision detection** for Bishops, Rooks, and Queens.
10. **Standardize naming** — pick Spanish or English consistently.
11. **Replace magic numbers with `#define` constants or enums.**
12. **Implement direct piece-to-position lookup** to avoid the O(n²) board scan in `drawPieza()`.
13. **Remove or fix `testingGeometry.c`.**
14. **Add a `.gitignore`** for object files and binaries.
15. **Consider porting to modern OpenGL** (VBOs + shaders) for better performance and compatibility.

---

## Developer Quick-Reference Dictionary

### Piece Code Ranges

The `code` field in `struct Pieza` identifies which piece is which. These ranges drive rendering dispatch in `drawPieza()` (`Tablero.c:145-150`).

| Code Range | Piece Type | Spanish Name | 3D Mesh Init | Pieza Init Functions | White Codes | Black Codes |
|------------|-----------|-------------|--------------|---------------------|-------------|-------------|
| 1100 | Empty cell | — | — | — | — | — |
| 1101–1200 | Pawn | Peón | `initPeon()` | `initPawn_0()` … `initPawn_7()` | 1101,1111,1121,1131,1141,1151,1161,1171 | 1106,1116,1126,1136,1146,1156,1166,1176 |
| 1200–1300 | Rook | Torre | `initTorre()` | `initTower_0()`, `initTower_1()` | 1200, 1270 | 1277, 1207 |
| 1300–1400 | Bishop | Arfil | `initArfil()` | `initArfil_0()`, `initArfil_1()` | 1320, 1350 | 1357, 1327 |
| 1500–1600 | Queen | Reina | `initReina()` | `initReina_0()` | 1540 | 1547 |
| 1600–1700 | King | Rey | `initRey()` | `initRey_0()` | 1630 | 1637 |
| 1700–1800 | Knight | Caballero | `initCaballero()` | `initCaballero_0()`, `initCaballero_1()` | 1710, 1760 | 1767, 1717 |

**Code encoding pattern:** `C C P P` = Century + Piece-type + column + row. Example: `1540` = Queen (15xx) at column 4, row 0. Example: `1176` = Pawn (11xx) at column 7, row 6.

### Board Faction Values

Used in `tablaa.boolVar` (the 8×8 faction matrix) and checked throughout `activateSelection()` (`Tablero.c:172+`).

| Value | Meaning |
|-------|---------|
| `0.0` | Empty cell |
| `1.0` | White piece |
| `2.0` | Black piece |

### Complete Function Index

Every non-trivial function, where it lives, and its role.

#### Vector3D.c — 3D Vector Math

| Function | Line | Signature | Purpose |
|----------|------|-----------|---------|
| `initVector3D` | 7 | `Vector3D initVector3D(double x, double y, double z)` | Create vector, return by value |
| `startVector3D` | 18 | `const Vector3D startVector3D(const double x, const double y, const double z)` | Create const vector |
| `updateVector3D` | 29 | `void updateVector3D(Vector3D *v, Vector3D w)` | Copy w into v |
| `updateVector3D1` | 35 | `void updateVector3D1(Vector3D *v, double, double, double)` | Set v from 3 doubles |
| `writeVector3D` | 41 | `void writeVector3D(Vector3D v)` | Print vector to stdout |
| `norma` | 45 | `double norma(Vector3D v)` | Magnitude |
| `add` | 49 | `Vector3D add(Vector3D a, Vector3D b)` | Vector addition (return new) |
| `updateAdd` | 57 | `void updateAdd(Vector3D *a, Vector3D b)` | a += b (in-place) |
| `sub` | 63 | `Vector3D sub(Vector3D a, Vector3D b)` | Vector subtraction (return new) |
| `updateSub` | 71 | `void updateSub(Vector3D *a, Vector3D b)` | **BUG: actually adds** — a = a + b |
| `scale` | 77 | `Vector3D scale(double a, Vector3D v)` | Scalar multiply (return new) |
| `updateScale` | 85 | `void updateScale(double a, Vector3D *v)` | v *= a (in-place) |
| `cruz` | 99 | `Vector3D cruz(Vector3D a, Vector3D b)` | Cross product |
| `dot` | 105 | `double dot(Vector3D a, Vector3D b)` | Dot product |
| `distance` | 109 | `double distance(Vector3D a, Vector3D b)` | Euclidean distance |
| `equalVector` | 114 | `bool equalVector(Vector3D a, Vector3D b)` | Approximate equality (ε=1e-11) |
| `unit` | 130 | `Vector3D unit(Vector3D a)` | Normalize (return new) |
| `updateUnit` | 136 | `void updateUnit(Vector3D *a)` | Normalize in-place |
| `vencidad` | 140 | `bool vencidad(Vector3D x, Vector3D centro, double epsilon)` | Is x within epsilon of centro? |
| `inversion3D` | 147 | `Vector3D inversion3D(Vector3D p, double r, Vector3D gamma)` | Spherical inversion (return new) |
| `updateInversion3D` | 161 | `void updateInversion3D(Vector3D *p, double r, Vector3D gamma)` | Spherical inversion in-place (uses buggy `updateSub`) |

#### Matrix.c — Linear Algebra & Rotation

| Function | Line | Signature | Purpose |
|----------|------|-----------|---------|
| `digitCounter` | 9 | `int digitCounter(int n)` | Count digits in integer |
| `space` | 20 | `void space(int n)` | Print n spaces |
| `Index` | 26 | `int Index(struct lista *pl, int vertex)` | Find index of value in linked list |
| `creaEspacioMatriz` | 37 | `MATRIZ creaEspacioMatriz(int m, int n)` | Allocate m×n double matrix |
| `creaEspacioMatrixV` | 59 | `MatrixV creaEspacioMatrixV(int m, int n)` | Allocate m×n Vector3D matrix |
| `leeMatriz` | 83 | `int leeMatriz(MATRIZ *mat)` | Read matrix from stdin |
| `escMatriz` | 103 | `int escMatriz(MATRIZ mat)` | Print matrix to stdout (transposed) |
| `liberaEspacioMatriz` | 119 | `int liberaEspacioMatriz(MATRIZ *mat)` | Free matrix memory (exists but **never called**) |
| `tableZeroReal` | 134 | `MATRIZ tableZeroReal(MATRIZ Table1, int n)` | Allocate n×n zero matrix |
| `initRotation` | 145 | `struct rotationMats initRotation(double theta)` | Create Z-rotation struct for angle theta |
| `updateRotation` | 166 | `void updateRotation(struct rotationMats *U, double theta)` | Update rotation to new angle |
| `matMult3D` | 178 | `Vector3D matMult3D(MATRIZ mat, Vector3D v)` | 3×3 matrix × vector |
| `rot3D` | 192 | `void rot3D(struct rotationMats *U, Vector3D v)` | Apply rotation U to v, store in U->aux |
| `AdjMatrixWeights` | 200 | `MATRIZ AdjMatrixWeights(int n)` | Allocate n×n zero matrix (wrapper) |
| `addEdgeWW` | 206 | `void addEdgeWW(MATRIZ mat, int m, int n, double weight)` | Add weighted edge to adjacency matrix |
| `vecindadR` | 216 | `struct lista* vecindadR(MATRIZ mat, struct lista *pl, int s)` | Find neighbors of vertex s |
| `dijkstraW` | 234 | `void dijkstraW(MATRIZ mat, int s, int f)` | Dijkstra shortest path from s to f |

#### list.c — Linked List Utility

| Function | Line | Signature | Purpose |
|----------|------|-----------|---------|
| `impLista` | 5 | `void impLista(struct lista *pl)` | Print list |
| `getSmallLista` | 16 | `int getSmallLista(struct lista *pl, int i)` | Get element at index i (single-pointer variant) |
| `lengthSub` | 35 | `int lengthSub(struct lista *pl)` | Count elements (single-pointer variant) |
| `removeSub` | 49 | `struct lista* removeSub(struct lista *pl, int x)` | Return new list without first occurrence of x |
| `replaceIntoSmallLista` | 101 | `int replaceIntoSmallLista(struct lista *pl, int i, int x)` | Set element i to x (single-pointer variant) |
| `creaEL` | 143 | `struct lista* creaEL(int x)` | malloc a new list node |
| `push` | 154 | `int push(struct lista **pl, int x)` | Push x onto front of list |
| `replaceIntoLista` | 177 | `int replaceIntoLista(struct lista **pl, int i, int x)` | Set element i to x |
| `flipLista` | 228 | `int flipLista(struct lista **pl)` | Reverse list in place |
| `swap` | 244 | `int swap(struct lista **pl, int x)` | Swap elements x and x+1 |
| `lengthLista` | 324 | `int lengthLista(struct lista **pl)` | Count elements |
| `binarySearch` | 338 | `int binarySearch(struct lista **pl, int clave)` | Binary search (assumes sorted) |
| `lastLista` | 363 | `int lastLista(struct lista **pl)` | Get last element value |
| `firstLista` | 378 | `int firstLista(struct lista **pl)` | Get first element value |
| `getLista` | 387 | `int getLista(struct lista **pl, int i)` | Get element at index i |
| `insertionSort` | 405 | `void insertionSort(struct lista **pl)` | Insertion sort |
| `heapify` | 422 | `void heapify(struct lista **pl, int n, int i)` | Heapify subtree |
| `heapSort` | 442 | `void heapSort(struct lista **pl)` | Heapsort |
| `cut` | 455 | `struct lista* cut(struct lista **pl, int low, int high)` | Extract sublist [low, high] |
| `merge` | 488 | `int merge(struct lista **pl, int l, int m, int r)` | Merge step for merge sort |
| `mergeSort` | 526 | `void mergeSort(struct lista **pl, int l, int r)` | Merge sort |

#### geometry.c — Core Geometry Engine

| Function | Line | Signature | Purpose |
|----------|------|-----------|---------|
| `startVectorSpace` | 10 | `struct Vector3DList startVectorSpace(int n)` | Allocate vector list of n elements |
| `VectorSpace` | 17 | `struct Vector3DList VectorSpace(int count, ...)` | Create vector list from variadic args |
| `printVectorList` | 33 | `void printVectorList(struct Vector3DList lista)` | Print vector list |
| `startSimplex` | 53 | `struct Simplex startSimplex(int dim, struct Vector3DList lista)` | Create simplex from vertex list |
| `SimplexND` | 62 | `struct Simplex SimplexND(int dim_plus_one, ...)` | Create simplex from variadic vertices |
| `facet` | 78 | `struct Simplex facet(Vector3D a, Vector3D b, Vector3D c)` | Create triangular facet with computed normal |
| `updateFacet` | 93 | `void updateFacet(struct Simplex *Facet, Vector3D new_a, Vector3D new_b, Vector3D new_c)` | Move facet vertices + recalculate normal |
| `printSimplexInfo` | 102 | `void printSimplexInfo(struct Simplex sim)` | Print simplex details |
| `render_2_Simplex` | 111 | `void render_2_Simplex(struct Simplex sim, double theta, int ternario)` | Render simplex with X+Z rotation (deprecated path) |
| `renderFacet` | 144 | `void renderFacet(struct Simplex sim, struct rotationMats U, int mod)` | **Core draw call** — render facet with rotation + color |
| `Cube` | 164 | `void Cube(double r, Vector3D center, double theta)` | Draw cube (deprecated immediate path) |
| `invertedCube` | 194 | `void invertedCube(double r, Vector3D center, Vector3D after, double theta)` | Draw inverted cube (deprecated path) |
| `auxSelectPiece` | 225 | `void auxSelectPiece(double r, Vector3D center, double theta)` | Draw selection box (deprecated path) |
| `invertedPlane` | 246 | `void invertedPlane(double rad, Vector3D center, double theta, int ternario)` | Draw plane of inverted cubes at 4 orientations |
| `creaMatrixMesh` | 273 | `MatrixMesh creaMatrixMesh(int m, int n)` | Allocate m×n Simplex matrix |
| `printMatrixMesh` | 297 | `void printMatrixMesh(MatrixMesh mesh)` | **BUG: outer loop uses j not i** |
| `initCube3D` | 317 | `struct Cube3D initCube3D(double r, Vector3D position)` | Create cube (8 vertices + 12 facets) |
| `initInversive3D` | 359 | `struct Cube3D initInversive3D(double r, Vector3D position, double invRad, Vector3D gamma)` | Create cube and apply spherical inversion to vertices |
| `updateInvCube3D` | 408 | `void updateInvCube3D(struct Cube3D *invCube, Vector3D newPosition, Vector3D pos)` | Update inverted cube position + reapply inversion |
| `printCube3D` | 439 | `void printCube3D(struct Cube3D cube)` | Print cube vertices |
| `renderCube3D` | 450 | `void renderCube3D(struct Cube3D cube, struct rotationMats U)` | Draw all 12 facets of a cube |
| `initSelectorPiece` | 479 | `struct SelectorPiece initSelectorPiece(double r, Vector3D position)` | Create flat cursor-highlight box |
| `updateSelectorPiece` | 523 | `void updateSelectorPiece(struct SelectorPiece *selectorAux, Vector3D newPosition)` | Move cursor box + recalculate facets |
| `renderSelectorPiece` | 574 | `void renderSelectorPiece(struct SelectorPiece cube, Vector3D newPosition, struct rotationMats U)` | Draw cursor box (4 side faces only, blue) |
| `creaMatrixCube` | 598 | `MatrixCube creaMatrixCube(int m, int n)` | Allocate m×n Cube3D matrix |
| `creaMatrix3Cube` | 622 | `MatrixCube3 creaMatrix3Cube(int m, int n, int k)` | Allocate m×n×k Cube3D 3D array |
| `initCubicLattice3D` | 657 | `struct CubicLattice3D initCubicLattice3D(double r, int mod, int color, Vector3D position, int m, int n)` | Create checkerboard lattice (2m × 2n cubes) |
| `initCubicLattice3D3` | 687 | `struct CubicLattice3D3 initCubicLattice3D3(double r, int mod, int color, Vector3D position, int m, int n, int k)` | Create 3D lattice (2m × 2n × 2k cubes), used for discrete sphere |
| `initInvLattice3D` | 722 | `struct CubicLattice3D initInvLattice3D(double r, int mod, int color, Vector3D position, int m, int n, double invRad, Vector3D gamma)` | Create lattice of inverted cubes |
| `renderLattice` | 752 | `void renderLattice(struct CubicLattice3D lattice, struct rotationMats U)` | Draw checkerboard (skips every other cell) |
| `renderLattice3` | 763 | `void renderLattice3(struct CubicLattice3D3 lattice, struct rotationMats U, int mod, double bound)` | Draw 3D lattice filtered by spherical shell |
| `renderInvLattice` | 778 | `void renderInvLattice(struct CubicLattice3D lattice, struct rotationMats U, Vector3D position)` | Draw inverted lattice with animated position offset |

#### Peon.c — 3D Chess Piece Meshes

| Function | Line | Signature | Purpose |
|----------|------|-----------|---------|
| `initPeon` | 16 | `struct Peon initPeon(int n, Vector3D c, double r, bool w)` | Create pawn mesh (6 rings, 10 facet rows) |
| `updatePawn` | 55 | `void updatePawn(struct Peon *peon, Vector3D newPosition)` | Move pawn + recompute all vertices |
| `renderPawn` | 99 | `void renderPawn(struct Peon peon, Vector3D position, struct rotationMats U)` | Draw pawn (white=gray, black=red) |
| `initTorre` | 136 | `struct Peon initTorre(int n, Vector3D c, double r, bool w)` | Create rook mesh (6 rings, 10 facet rows) |
| `updateTorre` | 175 | `void updateTorre(struct Peon *torre, Vector3D newPosition)` | Move rook + recompute |
| `renderTorre` | 219 | `void renderTorre(struct Peon torre, Vector3D position, struct rotationMats U)` | Draw rook |
| `initArfil` | 255 | `struct Peon initArfil(int n, Vector3D c, double r, bool w)` | Create bishop mesh (6 rings, 10 facet rows) |
| `updateArfil` | 294 | `void updateArfil(struct Peon *torre, Vector3D newPosition)` | Move bishop + recompute |
| `renderArfil` | 338 | `void renderArfil(struct Peon torre, Vector3D position, struct rotationMats U)` | Draw bishop |
| `initReina` | 374 | `struct Peon initReina(int n, Vector3D c, double r, bool w)` | Create queen mesh (12 rings, 18 facet rows, data-driven) |
| `auxUpdatePleaseReina` | 418 | `void auxUpdatePleaseReina(int i, struct Peon *dude, double radio, double altura, Vector3D newPosition, double var)` | Queen vertex helper — oscillates layers 6,7,10,11 |
| `updateReina` | 438 | `void updateReina(struct Peon *Reina, Vector3D newPosition, double var)` | Move queen + recompute |
| `renderReina` | 473 | `void renderReina(struct Peon Reina, Vector3D position, struct rotationMats U, double var)` | Draw queen |
| `initRey` | 493 | `struct Peon initRey(int n, Vector3D c, double r, bool w)` | Create king mesh (18 rings, 24 facet rows, data-driven) |
| `auxUpdatePleaseRey` | 543 | `void auxUpdatePleaseRey(int i, struct Peon *dude, double radio, double altura, Vector3D newPosition, double var)` | King vertex helper — oscillates layer 4 and layers 13-17 |
| `updateRey` | 562 | `void updateRey(struct Peon *Rey, Vector3D newPosition, double var)` | Move king + recompute |
| `renderRey` | 606 | `void renderRey(struct Peon Rey, Vector3D position, struct rotationMats U, double var)` | Draw king |
| `initCaballero` | 626 | `struct Peon initCaballero(int n, Vector3D c, double r, bool w)` | Create knight mesh (10 rings, 16 facet rows, data-driven) |
| `auxUpdatePleaseCaballero` | 671 | `void auxUpdatePleaseCaballero(int i, struct Peon *dude, double radio, double altura, Vector3D newPosition, double var)` | Knight vertex helper — all layers oscillate with wobble |
| `updateCaballero` | 678 | `void updateCaballero(struct Peon *Caballero, Vector3D newPosition, double var)` | Move knight + recompute |
| `renderCaballero` | 708 | `void renderCaballero(struct Peon Caballero, Vector3D position, struct rotationMats U, double var)` | Draw knight |

#### Pieza.c — Piece Identity & Selector

| Function | Line | Signature | Purpose |
|----------|------|-----------|---------|
| `initSelector` | 11 | `struct Pieza initSelector()` | Create empty selector Pieza at (4,4) — **likely dead code** |
| `inittSelector` | 18 | `struct Selector inittSelector()` | Create selector cursor at (4,4) |
| `initPawn_0` | 29 | `struct Pieza initPawn_0(bool white)` | Pawn at col 0: white→(0,1) code 1101, black→(7,6) code 1176 |
| `initPawn_1` | 57 | `struct Pieza initPawn_1(bool white)` | Pawn at col 1: white→(1,1) code 1111, black→(6,6) code 1166 |
| `initPawn_2` | 85 | `struct Pieza initPawn_2(bool white)` | Pawn at col 2: white→(2,1) code 1121, black→(5,6) code 1156 |
| `initPawn_3` | 113 | `struct Pieza initPawn_3(bool white)` | Pawn at col 3: white→(3,1) code 1131, black→(4,6) code 1146 |
| `initPawn_4` | 141 | `struct Pieza initPawn_4(bool white)` | Pawn at col 4: white→(4,1) code 1141, black→(3,6) code 1136 |
| `initPawn_5` | 169 | `struct Pieza initPawn_5(bool white)` | Pawn at col 5: white→(5,1) code 1151, black→(2,6) code 1126 |
| `initPawn_6` | 197 | `struct Pieza initPawn_6(bool white)` | Pawn at col 6: white→(6,1) code 1161, black→(1,6) code 1116 |
| `initPawn_7` | 225 | `struct Pieza initPawn_7(bool white)` | Pawn at col 7: white→(7,1) code 1171, black→(0,6) code 1106 |
| `initTower_0` | 253 | `struct Pieza initTower_0(bool white)` | Rook: white→(0,0) code 1200, black→(7,7) code 1277 |
| `initTower_1` | 281 | `struct Pieza initTower_1(bool white)` | Rook: white→(7,0) code 1270, black→(0,7) code 1207 |
| `initArfil_0` | 309 | `struct Pieza initArfil_0(bool white)` | Bishop: white→(2,0) code 1320, black→(5,7) code 1357 |
| `initArfil_1` | 337 | `struct Pieza initArfil_1(bool white)` | Bishop: white→(5,0) code 1350, black→(2,7) code 1327 |
| `initReina_0` | 365 | `struct Pieza initReina_0(bool white)` | Queen: white→(4,0) code 1540, black→(4,7) code 1547 |
| `initRey_0` | 393 | `struct Pieza initRey_0(bool white)` | King: white→(3,0) code 1630, black→(3,7) code 1637 |
| `initCaballero_0` | 421 | `struct Pieza initCaballero_0(bool white)` | Knight: white→(1,0) code 1710, black→(6,7) code 1767 |
| `initCaballero_1` | 449 | `struct Pieza initCaballero_1(bool white)` | Knight: white→(6,0) code 1760, black→(1,7) code 1717 |
| `printPieza` | 477 | `void printPieza(struct Pieza dude)` | Print piece info (only handles codes 1101, 1176) |

#### Tablero.c — Board State & Movement Rules

| Function | Line | Signature | Purpose |
|----------|------|-----------|---------|
| `initTablero` | 11 | `struct Tablero initTablero(int testdrive, double R, Vector3D p, struct rotationMats U)` | Initialize board with starting position (25-level nested if-else) |
| `drawPieza` | 137 | `void drawPieza(struct Tablero *tabla, struct Pieza dude, struct Peon peon, struct rotationMats U, double var)` | Find piece on board + dispatch to correct render function |
| `moverPieza` | 155 | `void moverPieza(struct Tablero *tabla, struct Pieza *dude, int i, int j)` | Move piece — **simplified, hardcodes code 1101** |
| `moverSelector` | 162 | `void moverSelector(struct Selector *dude, int i, int j)` | Update cursor board position |
| `intervalo` | 167 | `bool intervalo(double a, double b, double x)` | **BUG: missing return on false** — open interval check |
| `activateSelection` | 172 | `bool activateSelection(struct Tablero *tabla, struct Selector *dude, bool active)` | Full movement engine: select + validate + move for all piece types |
| `drawSelector` | 969 | `void drawSelector(struct Selector *dude, struct SelectorPiece selectionAux, struct rotationMats U)` | Render cursor highlight at cursor position |

### Complete Struct Reference

#### `Vector3D` (Vector3D.h:10-14)
```c
typedef struct { double x; double y; double z; } Vector3D;
```

#### `Vector3DList` (geometry.h:16-19)
```c
struct Vector3DList { int n; Vector3D *v; };
```
| Field | Type | Purpose |
|-------|------|---------|
| `n` | int | Number of vectors |
| `v` | Vector3D* | Dynamically allocated array of vectors |

#### `Simplex` (geometry.h:25-30)
```c
struct Simplex { int dim; struct Vector3DList vertexSpace; MATRIZ Adj; Vector3D normal; };
```
| Field | Type | Purpose |
|-------|------|---------|
| `dim` | int | Simplex dimension (always 3 for triangles) |
| `vertexSpace` | Vector3DList | 3 vertices |
| `Adj` | MATRIZ | Adjacency matrix (allocated but **never populated**) |
| `normal` | Vector3D | Precomputed unit normal for lighting |

#### `MatrixMesh` (geometry.h:44-47)
```c
typedef struct { int m, n; struct Simplex **A; } MatrixMesh;
```
2D grid of Simplex pointers. For chess pieces: `m` = number of facet rows (10–24), `n` = tessellation partitions (25).

#### `Cube3D` (geometry.h:52-59)
```c
struct Cube3D { double r; Vector3D position; struct Vector3DList vertices; MatrixMesh mesh; double invRad; Vector3D gamma; int counter; };
```
| Field | Type | Purpose |
|-------|------|---------|
| `r` | double | Half-side length |
| `position` | Vector3D | Center position |
| `vertices` | Vector3DList | 8 corner vertices |
| `mesh` | MatrixMesh | 6×2 facet grid (6 faces × 2 triangles) |
| `invRad` | double | Inversion sphere radius (only used in inverted cubes) |
| `gamma` | Vector3D | Inversion sphere center (only used in inverted cubes) |
| `counter` | int | Scratch loop variable for `updateInvCube3D()` — **abused field** |

#### `CubicLattice3D` (geometry.h:83-95)
```c
struct CubicLattice3D { MatrixCube cubicSpace; double r; Vector3D position; int mod; int color; int sizeX; int sizeY; int sizeZ; int i1; int j1; int k1; };
```
| Field | Type | Purpose |
|-------|------|---------|
| `cubicSpace` | MatrixCube | 2D grid of Cube3D |
| `r` | double | Cube half-size |
| `position` | Vector3D | Lattice origin |
| `mod` | int | Unused in rendering |
| `color` | int | Unused in rendering |
| `sizeX`, `sizeY`, `sizeZ` | int | Grid dimensions |
| `i1`, `j1`, `k1` | int | **Scratch loop variables** — abused as iteration counters in `renderLattice()` / `renderInvLattice()` |

#### `CubicLattice3D3` (geometry.h:104-116)
```c
struct CubicLattice3D3 { MatrixCube3 cubicSpace; double r; Vector3D position; int mod; int color; int sizeX; int sizeY; int sizeZ; int i1; int j1; int k1; };
```
Same as `CubicLattice3D` but with a 3D array (`MatrixCube3`) of cubes. Used for the 25×25×25 discrete sphere.

#### `SelectorPiece` (geometry.h:135-140)
```c
struct SelectorPiece { double r; Vector3D position; struct Vector3DList vertices; MatrixMesh mesh; };
```
A flat box (thin Z) rendered in blue to highlight the cursor position.

#### `rotationMats` (Matrix.h:38-45)
```c
struct rotationMats { double theta; MATRIZ rotZ; Vector3D aX; Vector3D aY; Vector3D aZ; Vector3D aux; };
```
| Field | Type | Purpose |
|-------|------|---------|
| `theta` | double | Current rotation angle (radians) |
| `rotZ` | MATRIZ | 3×3 Z-axis rotation matrix |
| `aX` | Vector3D | First column of rotZ |
| `aY` | Vector3D | Second column of rotZ |
| `aZ` | Vector3D | Third column of rotZ |
| `aux` | Vector3D | **Scratch variable** — `rot3D()` stores result here, then caller reads `U.aux` |

#### `MATRIZ` (Matrix.h:11-14)
```c
typedef struct { int m, n; double **A; } MATRIZ;
```

#### `MatrixV` (Matrix.h:31-34)
```c
typedef struct { int m, n; Vector3D **A; } MatrixV;
```
Used as `Peon.points` — each row is a ring of vertices around the piece's vertical axis.

#### `MatrixCube` (geometry.h:69-72)
```c
typedef struct { int m, n; struct Cube3D **A; } MatrixCube;
```

#### `MatrixCube3` (geometry.h:76-80)
```c
typedef struct { int m, n, k; struct Cube3D ***A; } MatrixCube3;
```

#### `Peon` (Peon.h:22-34)
```c
struct Peon { Vector3D position; MatrixV points; double radius; int numPartition; bool white; MatrixMesh mesh; int i; int j; double ocilation; int layers; MATRIZ sculpture; };
```
| Field | Type | Purpose |
|-------|------|---------|
| `position` | Vector3D | Piece center position |
| `points` | MatrixV | Vertex rings (each row = one height layer) |
| `radius` | double | Base radius |
| `numPartition` | int | Tessellation segments (25) |
| `white` | bool | Color selector (true=gray, false=red) |
| `mesh` | MatrixMesh | Facet grid for rendering |
| `i` | int | **Scratch loop variable** — used in render/update loops |
| `j` | int | **Scratch loop variable** — used in render/update loops |
| `ocilation` | double | Unused in most piece types |
| `layers` | int | Number of vertex rings (only meaningful for Queen/King/Knight) |
| `sculpture` | MATRIZ | (radius, height) pairs per layer — data-driven shape (only Queen/King/Knight) |

#### `Pieza` (Pieza.h:15-64)
```c
struct Pieza { bool muerto; bool blanco; int posX; int posY; /* 32 bool flags, one per piece identity */ double code; bool selected; };
```
| Field | Type | Purpose |
|-------|------|---------|
| `muerto` | bool | Is piece captured? |
| `blanco` | bool | Is piece white? |
| `posX`, `posY` | int | Board position (0-7) |
| `Pawn_01` … `Knight_67` | bool × 32 | Identity flags — only one is true |
| `code` | double | Numeric identifier (1101–1800) |
| `selected` | bool | Is this piece currently selected? |

#### `Selector` (Pieza.h:91-100)
```c
struct Selector { int posX; int posY; bool select; int selectedX; int selectedY; int newSelectedX; int newSelectedY; Vector3D zentrum; };
```
| Field | Type | Purpose |
|-------|------|---------|
| `posX`, `posY` | int | Current cursor position (-4 to 3 in cursor space) |
| `select` | bool | Is a piece currently grabbed? |
| `selectedX`, `selectedY` | int | Board coordinates (0-7) of selected piece |
| `newSelectedX`, `newSelectedY` | int | Unused |
| `zentrum` | Vector3D | World-space position for cursor box rendering |

#### `Tablero` (Tablero.h:18-27)
```c
struct Tablero { MATRIZ codigoActualPieza; MatrixV posVec; MATRIZ boolVar; Vector3D prestado; double RadioTabla; Vector3D position; struct rotationMats U; };
```
| Field | Type | Purpose |
|-------|------|---------|
| `codigoActualPieza` | MATRIZ (8×8) | Piece code at each board cell (1100 = empty) |
| `posVec` | MatrixV (8×8) | **Unused** — allocated but never read |
| `boolVar` | MATRIZ (8×8) | Faction at each cell (0.0=empty, 1.0=white, 2.0=black) |
| `prestado` | Vector3D | **Scratch variable** — `drawPieza()` stores computed world position here |
| `RadioTabla` | double | Cell half-size (0.2) |
| `position` | Vector3D | Board center in world space |
| `U` | rotationMats | Board rotation state |

#### `lista` (list.h:8-11)
```c
struct lista { int a; struct lista *sig; };
```
Singly-linked list node. `a` = payload integer, `sig` = next pointer.

---

## Spanish → English Translation Table

| Spanish Term | English | Where Used | Context |
|-------------|---------|------------|---------|
| `Peon` | Pawn / Piece Mesh | `Peon.h/c`, `Main.c` | Struct for 3D piece mesh (despite name, holds all 6 piece types) |
| `Pieza` | Piece | `Pieza.h/c`, `Main.c`, `Tablero.c` | Struct for piece identity/logic |
| `Tablero` | Board | `Tablero.h/c`, `Main.c` | Struct for board state |
| `Torre` | Rook / Tower | `Peon.c`, `Peon.h`, `Main.c` | Rook piece mesh |
| `Arfil` | Bishop | `Peon.c`, `Peon.h`, `Main.c`, `Pieza.c` | Bishop (chess) |
| `Reina` | Queen | `Peon.c`, `Peon.h`, `Main.c`, `Pieza.c` | Queen piece |
| `Rey` | King | `Peon.c`, `Peon.h`, `Main.c`, `Pieza.c` | King piece |
| `Caballero` | Knight | `Peon.c`, `Peon.h`, `Main.c`, `Pieza.c` | Knight piece |
| `blanco` | White | `Pieza.h`, `Pieza.c`, `Peon.c` | Color flag (bool) |
| `muerto` | Dead | `Pieza.h`, `Pieza.c` | Captured flag |
| `prestado` | Borrowed / Scratch | `Tablero.h`, `Tablero.c` | Temporary variable in Tablero struct |
| `codigoActualPieza` | Current Piece Code | `Tablero.h`, `Tablero.c` | 8×8 matrix of piece codes |
| `boolVar` | Boolean Variable / Faction | `Tablero.h`, `Tablero.c` | 8×8 matrix of faction (0/1/2) |
| `RadioTabla` | Board Radius | `Tablero.h`, `Main.c` | Cell half-size |
| `tablaa` | theBoard | `Main.c` | Main board instance |
| `zentrum` | Center | `Pieza.h`, `Main.c` | Center point (German, used as variable name) |
| `vecindad` | Neighborhood | `Vector3D.h/c` | Proximity check function |
| `cruz` | Cross | `Vector3D.h/c` | Cross product |
| `norma` | Norm / Magnitude | `Vector3D.h/c` | Vector magnitude |
| `creaEL` | Create List Element | `list.h/c` | malloc a list node |
| `creaEspacioMatriz` | Create Matrix Space | `Matrix.h/c` | malloc a matrix |
| `leeMatriz` | Read Matrix | `Matrix.h/c` | Read matrix from stdin |
| `escMatriz` | Write/Print Matrix | `Matrix.h/c` | Print matrix |
| `liberaEspacioMatriz` | Free Matrix Space | `Matrix.h/c` | Free matrix (exists but never called) |
| `impLista` | Print List | `list.h/c` | Display list contents |
| `moverPieza` | Move Piece | `Tablero.h/c` | Update piece position on board |
| `dijkstraW` | Dijkstra (Weighted) | `Matrix.h/c` | Shortest path algorithm |
| `vencidad` | Vicinity | `Vector3D.h/c` | Distance check |

---

## Call Graph & Dead Code

### Dependency Tree (who calls whom)

```
Main.c:
  display()
    ├─ inittSelector()                          [Pieza.c:18]
    ├─ initSelectorPiece()                       [geometry.c:479]
    ├─ initTablero()                             [Tablero.c:11]
    │    ├─ tableZeroReal()                       [Matrix.c:134]
    │    │    └─ creaEspacioMatriz()               [Matrix.c:37]
    │    └─ initVector3D()                        [Vector3D.c:7]
    ├─ initRotation()                            [Matrix.c:145]
    │    ├─ tableZeroReal()
    │    └─ initVector3D()
    ├─ initCubicLattice3D()                      [geometry.c:657]
    │    ├─ creaMatrixCube()                      [geometry.c:598]
    │    ├─ initVector3D()
    │    ├─ add()
    │    └─ initCube3D()                          [geometry.c:317]
    │         ├─ VectorSpace()                     [geometry.c:17]
    │         │    └─ startVectorSpace()            [geometry.c:10]
    │         ├─ creaMatrixMesh()                   [geometry.c:273]
    │         └─ facet()                            [geometry.c:78]
    │              └─ startSimplex()                 [geometry.c:53]
    │                   └─ tableZeroReal()
    ├─ initInvLattice3D()                        [geometry.c:722]
    │    └─ initInversive3D()                     [geometry.c:359]
    │         └─ inversion3D()                     [Vector3D.c:147]
    ├─ initPeon / initTorre / initArfil /
    │   initReina / initRey / initCaballero()    [Peon.c]
    │    ├─ creaEspacioMatrixV()                  [Matrix.c:59]
    │    ├─ creaMatrixMesh()
    │    ├─ creaEspacioMatriz()                   (Queen/King/Knight only)
    │    ├─ initVector3D()
    │    └─ facet()
    ├─ renderLattice()                           [geometry.c:752]
    │    └─ renderCube3D()                        [geometry.c:450]
    │         └─ renderFacet()                     [geometry.c:144]
    │              └─ rot3D()                       [Matrix.c:192]
    ├─ drawPieza()                               [Tablero.c:137]
    │    └─ renderPawn / renderTorre / renderArfil /
    │       renderReina / renderRey / renderCaballero()  [Peon.c]
    │         ├─ updatePawn / updateTorre / etc.   [Peon.c]
    │         │    ├─ updateFacet()                 [geometry.c:93]
    │         │    └─ auxUpdatePlease*()            [Peon.c] (Queen/King/Knight)
    │         └─ renderFacet()                      [geometry.c:144]
    ├─ drawSelector()                            [Tablero.c:969]
    │    └─ renderSelectorPiece()                 [geometry.c:574]
    │         ├─ updateSelectorPiece()             [geometry.c:523]
    │         │    └─ updateFacet()
    │         └─ renderFacet()
    ├─ renderInvLattice()                        [geometry.c:778]
    │    ├─ updateInvCube3D()                     [geometry.c:408]
    │    │    ├─ updateInversion3D()               [Vector3D.c:161]
    │    │    │    └─ updateSub() [BUGGY]           [Vector3D.c:71]
    │    │    └─ updateFacet()
    │    └─ renderCube3D()
    └─ activateSelection()                       [Tablero.c:172]
         ├─ intervalo() [BUGGY]                   [Tablero.c:167]
         └─ escMatriz()                           [Matrix.c:103]

  TimerFunction()
    ├─ updateRotation()                          [Matrix.c:166]
    ├─ updateRotation() (for V)
    └─ updateRotation() (for W)
```

### Dead Code / Uncalled Functions

These functions exist in the codebase but are **never called** from any execution path:

| Function | File:Line | Notes |
|----------|-----------|-------|
| `liberaEspacioMatriz()` | Matrix.c:119 | Free function exists but nothing calls it — explains all memory leaks |
| `initSelector()` | Pieza.c:11 | Returns Pieza — `inittSelector()` (which returns Selector) is used instead |
| `moverPieza()` | Tablero.c:155 | Simplistic move function; `activateSelection()` does all movement instead |
| `moverPiezaAlpha()` | Tablero.h:31 | Declared in header, **not even defined** in any .c file |
| `printPieza()` | Pieza.c:477 | Debug printer, only handles codes 1101 and 1176 |
| `dijkstraW()` | Matrix.c:234 | Dijkstra's algorithm — likely experimental, no caller in graphics/chess paths |
| `vecindadR()` | Matrix.c:216 | Only called by `dijkstraW()` |
| `addEdgeWW()` | Matrix.c:206 | Adjacency matrix builder, no caller |
| `AdjMatrixWeights()` | Matrix.c:200 | Wrapper, no caller |
| `insertionSort()` | list.c:405 | No caller in main paths |
| `heapSort()` | list.c:442 | No caller |
| `heapify()` | list.c:422 | Only called by `heapSort()` |
| `mergeSort()` | list.c:526 | No caller |
| `merge()` | list.c:488 | Only called by `mergeSort()` |
| `binarySearch()` | list.c:338 | No caller |
| `flipLista()` | list.c:228 | No caller |
| `cut()` | list.c:455 | Only called by `merge()` |
| `Cube()` | geometry.c:164 | Deprecated direct-draw path, replaced by `Cube3D` + `renderCube3D()` |
| `invertedCube()` | geometry.c:194 | Deprecated, replaced by `initInversive3D()` |
| `auxSelectPiece()` | geometry.c:225 | Deprecated selection box path |
| `render_2_Simplex()` | geometry.c:111 | Old render path using X+Z rotation instead of rotationMats |
| `printSimplexInfo()` | geometry.c:102 | Debug printer, never called |
| `printVectorList()` | geometry.c:33 | Debug printer |
| `printCube3D()` | geometry.c:439 | Debug printer |
| `printMatrixMesh()` | geometry.c:297 | Debug printer (also buggy) |
| `leeMatriz()` | Matrix.c:83 | Interactive stdin reader, never called |
| `digitCounter()` | Matrix.c:9 | Utility, never called |
| `space()` | Matrix.c:20 | Utility, never called |
| `Index()` | Matrix.c:26 | Linked list index lookup, never called |
| `startVector3D()` | Vector3D.c:18 | Const variant of `initVector3D`, never used |
| `moverSelector()` | Tablero.c:162 | Selector moved directly in Main.c instead |
| `renderLattice3()` | geometry.c:763 | 3D lattice renderer — unused despite `initCubicLattice3D3()` being called in Main.c |

**Dead code estimate:** ~35% of all functions are never executed.

---

## Memory Allocation Map

Every `malloc()` call site, whether the memory is ever freed, and leak severity.

| Allocator Function | File:Line | Allocates | Freed? | Called From | Leak |
|-------------------|-----------|-----------|--------|-------------|------|
| `creaEspacioMatriz()` | Matrix.c:42,45 | `double**` + `double*` rows | ✗ | `tableZeroReal()`, `initReina()`, `initRey()`, `initCaballero()` | **Yes** |
| `creaEspacioMatrixV()` | Matrix.c:66,69 | `Vector3D**` + `Vector3D*` rows | ✗ | Every `initPeon/Torre/Arfil/Reina/Rey/Caballero()` | **Yes** |
| `creaMatrixMesh()` | geometry.c:280,283 | `Simplex**` + `Simplex*` rows | ✗ | Every piece init, `initCube3D()`, `initInversive3D()`, `initSelectorPiece()` | **Yes** |
| `creaMatrixCube()` | geometry.c:605,608 | `Cube3D**` + `Cube3D*` rows | ✗ | `initCubicLattice3D()`, `initInvLattice3D()` | **Yes** |
| `creaMatrix3Cube()` | geometry.c:631,635,638 | `Cube3D***` + `Cube3D**` + `Cube3D*` | ✗ | `initCubicLattice3D3()` | **Yes** |
| `startVectorSpace()` | geometry.c:12 | `Vector3D*` (n elements) | ✗ | `VectorSpace()`, `facet()`, `startSimplex()`, `SimplexND()` | **Yes** |
| `creaEL()` | list.c:145 | `struct lista*` (1 node) | ✗ | ~30 call sites in list.c, `dijkstraW()`, `vecindadR()` | **Yes** |

**Total leak estimate per frame:** 0 (all allocation happens once at init). **Total leak at exit:** ~500+ allocations, all unfreed. The OS reclaims on exit, so this is not a runtime leak in the current single-execution model — but it would be a problem if the init code were ever called in a loop, or if the program were embedded in a larger application.

The `liberaEspacioMatriz()` function (`Matrix.c:119`) exists and correctly frees a `MATRIZ`, but nothing ever calls it. There are no corresponding free functions for `MatrixV`, `MatrixMesh`, `MatrixCube`, `MatrixCube3`, or `Vector3DList`.

---

## Developer Gotchas

Things that will confuse or bite a developer new to this codebase:

1. **`updateSub()` adds, not subtracts.** (`Vector3D.c:72-74`) The function body is `a->x = a->x + b.x` (addition), despite the name meaning "subtract." This is called by `updateInversion3D()`, which means in-place spherical inversion yields a wrong result. The by-value `sub()` function works correctly. **If you're debugging inversion math, use `sub()` + assignment, not `updateSub()`.**

2. **`intervalo()` does not return false.** (`Tablero.c:169`) The line `else false;` is a no-op — `false` is evaluated and discarded. The function falls off the end without a return, which is **undefined behavior** in C. The compiler may return garbage, which might accidentally be truthy, causing incorrect piece movement validation.

3. **Struct fields used as loop counters.** `Peon.i`, `Peon.j`, `CubicLattice3D.i1/.j1/.k1`, `Cube3D.counter` are not configuration fields — they're scratch variables abused by `for` loops in update/render functions. Don't read them expecting meaningful state. Don't assume the struct is thread-safe. Don't pass a `const` struct and expect the loop to work.

4. **`testingGeometry.c` will not compile.** It `#include`s `"chessMeshes.h"` (line 9) which doesn't exist in the repository. It also uses a different `initTablero()` signature (1 arg instead of 4). This file is a historical snapshot — treat it as read-only reference, not buildable code.

5. **`printMatrixMesh()` has a wrong loop variable.** (`geometry.c:300`) The outer `for` condition is `j < mesh.m` but `j` is uninitialized. The inner loop increments `j` correctly. This will either loop infinitely, loop zero times, or crash — depending on whatever garbage is in `j` at call time.

6. **Board uses two parallel 8×8 matrices** that must stay synchronized: `codigoActualPieza` (piece codes) and `boolVar` (faction 0/1/2). When moving a piece, both matrices must be updated at both the source and destination cells. The `activateSelection()` function handles this but the logic is fragile — a missed update causes rendering glitches or invalid moves.

7. **Piece identity uses BOTH boolean flags AND a numeric code.** The `Pieza` struct has 32 `bool` flags (one per possible piece) PLUS a `double code`. In practice, only `code` is used for dispatch (`drawPieza()` checks code ranges). The bool flags are set but never read by any logic. This is redundant — you only need the `code` field.

8. **OpenGL state is global and implicit.** The code uses deprecated immediate mode (`glBegin`/`glEnd`). There's no shader, no VBO, no VAO. Rotations are applied CPU-side via `rot3D()` then the rotated coordinates are sent to OpenGL. This means every vertex is recomputed on the CPU every frame — the GPU is essentially just a rasterizer.

9. **The hyperbolic lattice renders 7 copies of the same lattice** at different Z-depths (`latticeInv_3` through `latticeInv3` in Main.c). They all share the same `invRad=1.1` and `gamma=center`. The visual effect comes purely from the animated position offset passed to `renderInvLattice()`.

10. **Cursor coordinates vs board coordinates.** The cursor moves in a -4..3 range (`cursorX`, `cursorY`), which is converted to board coordinates (0..7) by adding 4 (`dude->posX + 4`). Don't mix them up — the `+4` offset appears throughout `activateSelection()` and `drawSelector()`.

11. **The `moverPieza()` function in Tablero.c hardcodes code `1101`** regardless of what piece is actually being moved. This function is dead code anyway — `activateSelection()` handles all movement — but if you try to use it, it will corrupt the board state.

12. **`escMatriz()` prints matrices transposed** (`Matrix.c:107-113`) — the outer loop is over columns (`j < mat.n`) and inner loop over rows (`i < mat.m`). This means debugging output from `activateSelection()` (which calls `escMatriz(tabla->boolVar)`) shows the board rotated 90°.

13. **Piece mesh `layers` field mismatch.** `initReina()` sets `layers = 12` and allocates a 12×2 `sculpture`, but the `points` matrix is also 12×(n+1). `initRey()` sets `layers = 18` with 18×2 sculpture. `initCaballero()` sets `layers = 10`. Simpler pieces (`initPeon`, `initTorre`, `initArfil`) don't set `layers` at all — it's left uninitialized — but their render paths don't use it. Don't read `layers` on Pawn/Rook/Bishop structs.

---

## Issue Severity Ratings

The 19 issues from the Bad Practices section, ranked by impact:

| # | Issue | Severity | Impact |
|---|-------|----------|--------|
| 1 | `updateSub` adds instead of subtracts | **Bug — High** | Incorrect spherical inversion math in `updateInvCube3D()` |
| 2 | `intervalo()` missing return | **Bug — High** | UB in piece movement validation; can cause wrong moves |
| 3 | `printMatrixMesh()` wrong loop var | **Bug — Medium** | UB if ever called (it isn't currently) |
| 4 | `chessMeshes.h` missing | **Bug — Medium** | `testingGeometry.c` won't compile |
| 5 | No collision detection for sliding pieces | **Bug — Medium** | Bishops/Rooks/Queens jump through pieces |
| 6 | Memory leaks everywhere | **Design — Medium** | Fine for short runs; fatal if embedded or init-in-a-loop |
| 7 | 25-level nested if-else | **Design — High** | Unmaintainable; any board change requires editing deep nesting |
| 8 | Massive code duplication in Peon.c | **Design — High** | 3 piece types duplicate ~200 lines each; 6 render/update pairs duplicated |
| 9 | ~40 global variables | **Design — Medium** | Hard to test, hard to reason about state |
| 10 | Struct members as loop counters | **Design — Medium** | Breaks const correctness, prevents threading, bloats structs |
| 11 | `sqrt((x)²)` instead of `fabs(x)` | **Performance — Low** | Slower and less clear; pervasive throughout |
| 12 | O(n²) board lookup every frame | **Performance — Medium** | 2048 iterations/frame; noticeable on slow hardware |
| 13 | Dead code (~35% of functions) | **Maintainability — Medium** | Confuses navigation; suggests abandoned features |
| 14 | Mixed Spanish/English naming | **Maintainability — Medium** | Barrier for non-Spanish-speaking developers |
| 15 | Hardcoded magic numbers | **Maintainability — Medium** | Changing board size, tessellation, or piece shapes requires finding every instance |
| 16 | `struct Peon` used for all piece types | **Maintainability — Low** | Wasted memory; misleading field names |
| 17 | `testingGeometry.c` is dead code | **Maintainability — Low** | Should be deleted or archived separately |
| 18 | No test suite | **Maintainability — Medium** | No safety net for refactoring |
| 19 | OpenGL immediate mode | **Maintainability — Low** | Works but deprecated; limits future OpenGL versions |
