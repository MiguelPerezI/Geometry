/**
 * @file Tablero.h
 * @brief Board state management, piece placement, and movement validation.
 *
 * Defines struct Tablero — the central board state — and functions for
 * initializing the starting chess position, drawing pieces on the board,
 * handling piece selection and movement with chess-rule validation.
 *
 * This is the most complex module in the project (983 lines in Tablero.c).
 * The activateSelection() function is the movement engine, handling all
 * six piece types with white/black color checking.
 *
 * @see README.md § "File-by-File Explanation" → "Tablero.h / Tablero.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "Tablero.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Tablero"
 * @see README.md § "Architecture" → "Piece Movement Flow"
 * @see README.md § "Bad Practices & Issues" (25-level nested if-else, missing collision detection)
 */

#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <stdarg.h>
#include "Vector3D.h"
#include "Matrix.h"
#include "Pieza.h"
#include "Peon.h"
#include "geometry.h"

#ifndef _TABLERO_
#define _TABLERO_

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Central board state — 8×8 matrices for piece codes and factions.
 *
 * Contains:
 * - codigoActualPieza: 8×8 matrix of piece codes.
 *   1100 = empty cell, 1101-1800 = occupied.
 * - boolVar: 8×8 matrix of faction:
 *   0.0 = empty, 1.0 = white, 2.0 = black.
 *   These two matrices MUST stay synchronized — a cell with code > 1100
 *   must have a corresponding faction of 1.0 or 2.0.
 * - posVec: 8×8 MatrixV — ALLOCATED BUT NEVER USED (waste).
 * - prestado: SCRATCH variable — drawPieza() stores computed world
 *   position here before dispatching to the render function.
 * - RadioTabla: Cell half-size (0.2).
 * - position: Board center in world space (animated).
 * - U: Board rotation state.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Tablero"
 * @see README.md § "Developer Gotchas" (Gotcha #6 — matrices must stay synchronized)
 * @see README.md § "Developer Quick-Reference Dictionary" → "Board Faction Values"
 */
	struct Tablero{
		MATRIZ codigoActualPieza;  /**< 8×8 piece code matrix (1100=empty) */
		MatrixV posVec;            /**< 8×8 Vector3D matrix — ALLOCATED, NEVER USED */
		MATRIZ boolVar;            /**< 8×8 faction matrix (0.0=empty, 1.0=white, 2.0=black) */
		Vector3D prestado;         /**< SCRATCH — drawPieza() stores computed position here */
		double RadioTabla;         /**< Cell half-size (0.2) */
		Vector3D position;         /**< Board center in world space */
		struct rotationMats U;     /**< Board rotation state */
	};

/**
 * @brief Initialize the chess board with the standard starting position.
 *
 * If testdrive == 1: allocates the 8×8 matrices and populates them with
 * the 32 pieces in their starting positions using a 25-level nested if-else.
 *
 * If testdrive != 1: returns an uninitialized Tablero (dangerous).
 *
 * @param testdrive Must be 1 for proper initialization
 * @param R Cell radius (0.2)
 * @param p Board position
 * @param U Rotation state
 * @return Initialized board
 * @warning 25+ levels of nested if-else — any board layout change requires
 *          navigating extremely deep indentation.
 * @see README.md § "Bad Practices & Issues" → Issue #7
 */
	struct Tablero initTablero(int testdrive, double R, Vector3D p, struct rotationMats U);

/**
 * @brief Find and render a piece on the board.
 *
 * For the given Pieza (which has a code), scans the entire 8×8
 * codigoActualPieza matrix to find the matching cell, computes the
 * world-space position, and dispatches to the appropriate render function
 * based on the code range:
 *   1100-1200 → renderPawn()
 *   1200-1300 → renderTorre()
 *   1300-1400 → renderArfil()
 *   1500-1600 → renderReina()
 *   1600-1700 → renderRey()
 *   1700-1800 → renderCaballero()
 *
 * @param tabla Board state
 * @param dude Piece identity (used for its code)
 * @param peon Piece 3D mesh (used for its i,j scratch fields and rendering)
 * @param U Rotation state
 * @param var Animation variable (passed to oscillating pieces)
 * @note O(n²) lookup — scans 64 cells per piece, 32 pieces = 2048 iterations/frame.
 * @see README.md § "Bad Practices & Issues" → Issue #15 (inefficient lookup)
 */
	void drawPieza(struct Tablero * tabla, struct Pieza dude, struct Peon peon, struct rotationMats U, double var);

/**
 * @brief Move a piece on the board.
 * @note Dead code — hardcodes code 1101 regardless of actual piece type.
 *       activateSelection() handles all movement instead.
 * @see README.md § "Call Graph & Dead Code"
 */
	void moverPieza(struct Tablero * tabla, struct Pieza * dude, int i, int j);

/**
 * @brief Move a piece (alternate signature).
 * @note Declared but NEVER DEFINED in any .c file.
 * @see README.md § "Call Graph & Dead Code"
 */
	void moverPiezaAlpha(struct Tablero * tabla, struct Selector * ring, struct Pieza * dude, int i, int j);

	void moverSelector(struct Selector * dude, int i, int j);

/**
 * @brief The movement engine — validates and executes piece moves with chess rules.
 *
 * Two-press state machine:
 * 1. First press (select==true, select==false): records the cell under cursor
 *    as the selected piece (if occupied).
 * 2. Second press (select==true, select==true): validates the destination
 *    cell against movement rules for the selected piece type, and if valid,
 *    moves the piece code+faction to the new cell.
 *
 * Movement rules implemented (see README for full details):
 * - Pawn: forward 1 (or 2 from start), diagonal capture. Edge-column special cases.
 * - Knight: L-shape (2+1). No path blocking (knights jump).
 * - King: 8-neighborhood (1 square any direction).
 * - Bishop: Any diagonal distance (NO collision detection — jumps through pieces).
 * - Rook: Any orthogonal distance (NO collision detection).
 * - Queen: Any diagonal or orthogonal distance (NO collision detection).
 *
 * Faction check: target must be empty (0.0) or enemy.
 * Uses `sqrt((x)²)` for floating-point comparisons — should be `fabs(x)`.
 *
 * @param tabla Board state (read/write)
 * @param dude Selector cursor state (read/write)
 * @param active Selection trigger (true on keypress)
 * @return Always returns false (resets the selection flag).
 * @warning Massive code duplication — white and black branches are copy-pasted
 *          with the faction check inverted.
 * @see README.md § "Bad Practices & Issues" (sqrt abuse, missing collision, duplication)
 * @see README.md § "Architecture" → "Piece Movement Flow"
 */
	bool activateSelection(struct Tablero * tabla, struct Selector * dude, bool active);

/**
 * @brief Render the cursor highlight box at the selector's current position.
 *
 * Converts cursor coordinates (-4..3) to world space:
 *   x = 2 * r * i + sqrt(0.2² + 0.2²)
 *   y = 2 * r * j + sqrt(0.2² + 0.2²)
 *   z = 1.1 (hovering above the board)
 *
 * @param dude Selector state (posX, posY, zentrum)
 * @param selectionAux The cursor highlight box mesh
 * @param U Rotation state
 * @see README.md § "Developer Gotchas" (Gotcha #10 — cursor vs board coordinates)
 */
	void drawSelector(struct Selector * dude, struct SelectorPiece selectionAux, struct rotationMats U);

	bool intervalo(double a, double b, double x);
#ifdef __cplusplus
}
#endif

#endif
