/**
 * @file Pieza.h
 * @brief Chess piece identity, board position, and cursor/selector state.
 *
 * Defines:
 * - struct Pieza: Represents a chess piece's identity using BOTH boolean flags
 *   (32 of them, one per possible piece) AND a numeric code (1101-1800).
 *   In practice, only the `code` field is used for dispatch — the flags are
 *   redundant. A single Pieza struct can represent any piece type (the flags
 *   act as a union/discriminator).
 * - struct Selector: Cursor state — current position, selection grab state,
 *   and the board coordinates of the selected piece.
 * - Initializer functions: 16 functions (each handling both white and black
 *   variants via a bool parameter) covering all 32 pieces.
 *
 * Code ranges: Pawns 1101-1200, Rooks 1200-1300, Bishops 1300-1400,
 * Queens 1500-1600, Kings 1600-1700, Knights 1700-1800.
 * Code encoding: CCPP where CC=piece type, P=column, P=row.
 * Example: 1540 = Queen at (4,0), 1176 = Pawn at (7,6).
 *
 * @see README.md § "File-by-File Explanation" → "Pieza.h / Pieza.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Piece Code Ranges"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "Pieza.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Pieza"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Selector"
 */

#include <stdio.h>
#include <math.h>
#include <GL/glut.h>
#include <stdbool.h>
#include "Vector3D.h"
#include "Matrix.h"

#ifndef _PIEZA_
#define _PIEZA_

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Represents a chess piece — its identity, position, color, and status.
 *
 * Identity is stored redundantly:
 * - 32 boolean flags (Pawn_01 through Knight_67), only one is true
 * - A numeric `code` field (1101-1800) encoding piece type + column + row
 *
 * In the active code paths, ONLY the `code` field is used for dispatch
 * (drawPieza() checks code ranges to select the render function).
 * The bool flags are set but never read by any logic.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Pieza"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Piece Code Ranges"
 * @see README.md § "Developer Gotchas" (Gotcha #7 — bool flags are redundant)
 */
	struct Pieza {
		bool muerto;      /**< Is this piece captured? */
		bool blanco;      /**< Is this piece white? (false = black) */
		int posX;         /**< Board column (0-7) */
		int posY;         /**< Board row (0-7) */

		// 32 identity flags — one per possible piece on the board.
		// White pawns (row 1):                Black pawns (row 6):
		bool Pawn_01;     /**< White pawn at (0,1) */
		bool Pawn_11;     /**< White pawn at (1,1) */
		bool Pawn_21;     /**< White pawn at (2,1) */
		bool Pawn_31;     /**< White pawn at (3,1) */
		bool Pawn_41;     /**< White pawn at (4,1) */
		bool Pawn_51;     /**< White pawn at (5,1) */
		bool Pawn_61;     /**< White pawn at (6,1) */
		bool Pawn_71;     /**< White pawn at (7,1) */

		bool Pawn_06;     /**< Black pawn at (0,6) */
		bool Pawn_16;     /**< Black pawn at (1,6) */
		bool Pawn_26;     /**< Black pawn at (2,6) */
		bool Pawn_36;     /**< Black pawn at (3,6) */
		bool Pawn_46;     /**< Black pawn at (4,6) */
		bool Pawn_56;     /**< Black pawn at (5,6) */
		bool Pawn_66;     /**< Black pawn at (6,6) */
		bool Pawn_76;     /**< Black pawn at (7,6) */

		// Rooks (Torre):
		bool Tower_00;    /**< White rook at (0,0) */
		bool Tower_77;    /**< Black rook at (7,7) */
		bool Tower_07;    /**< White rook at (7,0) */
		bool Tower_70;    /**< Black rook at (0,7) */

		// Bishops (Arfil):
		bool Arfil_20;    /**< White bishop at (2,0) */
		bool Arfil_57;    /**< Black bishop at (5,7) */
		bool Arfil_50;    /**< White bishop at (5,0) */
		bool Arfil_27;    /**< Black bishop at (2,7) */

		// Queens (Reina):
		bool Queen_40;    /**< White queen at (4,0) */
		bool Queen_47;    /**< Black queen at (4,7) */

		// Kings (Rey):
		bool King_30;     /**< White king at (3,0) */
		bool King_37;     /**< Black king at (3,7) */

		// Knights (Caballero):
		bool Knight_10;   /**< White knight at (1,0) */
		bool Knight_17;   /**< Black knight at (1,7) */
		bool Knight_60;   /**< White knight at (6,0) */
		bool Knight_67;   /**< Black knight at (6,7) */

		double code;      /**< Numeric identifier (1101-1800) — THIS is what the code actually checks */
		bool selected;    /**< Is this piece currently selected by the cursor? */
	};

/**
 * @brief Create an empty selector Pieza at (4,4).
 * @note Dead code — inittSelector() (which returns Selector) is used instead.
 * @see README.md § "Call Graph & Dead Code"
 */
	struct Pieza initSelector();

	// Pawn initializers — one per column, each handles both white and black:
	struct Pieza initPawn_0(bool color);
	struct Pieza initPawn_1(bool color);
	struct Pieza initPawn_2(bool color);
	struct Pieza initPawn_3(bool color);
	struct Pieza initPawn_4(bool color);
	struct Pieza initPawn_5(bool color);
	struct Pieza initPawn_6(bool color);
	struct Pieza initPawn_7(bool color);

	// Rook initializers:
	struct Pieza initTower_0(bool color);
	struct Pieza initTower_1(bool color);

	// Bishop initializers:
	struct Pieza initArfil_0(bool color);
	struct Pieza initArfil_1(bool white);

	// Queen initializer:
	struct Pieza initReina_0(bool white);

	// King initializer:
	struct Pieza initRey_0(bool white);

	// Knight initializers:
	struct Pieza initCaballero_0(bool white);
	struct Pieza initCaballero_1(bool white);

	void printPieza(struct Pieza dude);

/**
 * @brief Cursor state for piece selection and movement.
 *
 * Tracks the current cursor position on the board (posX, posY in -4..3 range),
 * whether a piece is currently grabbed (select), and the board coordinates
 * (0..7) of the selected piece (selectedX, selectedY).
 *
 * The cursor coordinates use a different space than board coordinates —
 * they range from -4 to 3 and are converted to board space by adding 4.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Selector"
 * @see README.md § "Developer Gotchas" (Gotcha #10 — cursor vs board coordinate systems)
 * @see Tablero.c :: activateSelection() (primary consumer)
 * @see Tablero.c :: drawSelector() (renders the cursor)
 */
	struct Selector {
		int posX;          /**< Cursor X (-4 to 3) */
		int posY;          /**< Cursor Y (-4 to 3) */
		bool select;       /**< Is a piece currently grabbed? */
		int selectedX;     /**< Board column of selected piece (0-7) */
		int selectedY;     /**< Board row of selected piece (0-7) */
		int newSelectedX;  /**< Unused */
		int newSelectedY;  /**< Unused */
		Vector3D zentrum;  /**< World-space position for cursor box rendering */
	};

/**
 * @brief Initialize the selector cursor at (4,4).
 * @see Main.c :: display() (called once at cycle==0)
 */
	struct Selector inittSelector();

#ifdef __cplusplus
}
#endif

#endif
