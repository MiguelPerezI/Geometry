/**
 * @file Pieza.c
 * @brief Implementation of chess piece identity creation and cursor initialization.
 *
 * Provides 16 initializer functions (each handling both white and black variants)
 * that create struct Pieza instances for all 32 chess pieces, plus the
 * cursor/selector initialization.
 *
 * Each initializer sets the piece's board position, boolean flag, and numeric code.
 * The code follows the CCPP encoding: CC=piece type, P=column, P=row.
 * Example: 1540 = Queen at (4,0), 1176 = Pawn at (7,6).
 *
 * @see README.md § "File-by-File Explanation" → "Pieza.h / Pieza.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "Pieza.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Piece Code Ranges"
 */

#include <stdio.h>
#include <math.h>
#include <GL/glut.h>
#include <stdbool.h>
#include <stdarg.h>
#include "Vector3D.h"
#include "Matrix.h"
#include "geometry.h"
#include "Pieza.h"

/**
 * @brief Create an empty selector Pieza at (4,4).
 * @note Dead code — inittSelector() (which returns Selector) is used instead.
 * @see Pieza.h
 * @see README.md § "Call Graph & Dead Code"
 */
struct Pieza initSelector() {
	struct Pieza dude = {
							posX : 4,
							posY : 4
						};
}

/**
 * @brief Initialize the selector cursor at board center (4,4).
 *
 * Called once per cycle at startup. The cursor starts unselected
 * with selectedX/Y set to -1 (no piece grabbed).
 *
 * @see Pieza.h
 * @see Main.c :: display() (called once at cycle==0)
 */
struct Selector inittSelector() {
	struct Selector ring = 	{
								posX : 4,
								posY : 4,
								select : false,
								selectedX : -1,
								selectedY : -1
							};
	return ring;
}

/**
 * @brief Initialize pawn at column 0.
 *
 * White: (0,1) code 1101. Black: (7,6) code 1176.
 *
 * @see Pieza.h
 */
struct Pieza initPawn_0(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 0,
								posY : 1,
								Pawn_01 : true,
								code : 1101,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 7,
								posY : 6,
								Pawn_76 : true,
								code : 1176,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize pawn at column 1.
 *
 * White: (1,1) code 1111. Black: (6,6) code 1166.
 *
 * @see Pieza.h
 */
struct Pieza initPawn_1(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 1,
								posY : 1,
								Pawn_11 : true,
								code : 1111,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 6,
								posY : 6,
								Pawn_66 : true,
								code : 1166,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize pawn at column 2.
 *
 * White: (2,1) code 1121. Black: (5,6) code 1156.
 *
 * @see Pieza.h
 */
struct Pieza initPawn_2(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 2,
								posY : 1,
								Pawn_21 : true,
								code : 1121,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 5,
								posY : 6,
								Pawn_56 : true,
								code : 1156,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize pawn at column 3.
 *
 * White: (3,1) code 1131. Black: (4,6) code 1146.
 *
 * @see Pieza.h
 */
struct Pieza initPawn_3(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 3,
								posY : 1,
								Pawn_31 : true,
								code : 1131,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 4,
								posY : 6,
								Pawn_46 : true,
								code : 1146,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize pawn at column 4.
 *
 * White: (4,1) code 1141. Black: (3,6) code 1136.
 *
 * @see Pieza.h
 */
struct Pieza initPawn_4(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 4,
								posY : 1,
								Pawn_41 : true,
								code : 1141,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 3,
								posY : 6,
								Pawn_36 : true,
								code : 1136,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize pawn at column 5.
 *
 * White: (5,1) code 1151. Black: (2,6) code 1126.
 *
 * @see Pieza.h
 */
struct Pieza initPawn_5(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 5,
								posY : 1,
								Pawn_51 : true,
								code : 1151,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 2,
								posY : 6,
								Pawn_26 : true,
								code : 1126,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize pawn at column 6.
 *
 * White: (6,1) code 1161. Black: (1,6) code 1116.
 *
 * @see Pieza.h
 */
struct Pieza initPawn_6(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 6,
								posY : 1,
								Pawn_61 : true,
								code : 1161,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 1,
								posY : 6,
								Pawn_16 : true,
								code : 1116,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize pawn at column 7.
 *
 * White: (7,1) code 1171. Black: (0,6) code 1106.
 *
 * @see Pieza.h
 */
struct Pieza initPawn_7(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 7,
								posY : 1,
								Pawn_71 : true,
								code : 1171,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 0,
								posY : 6,
								Pawn_06 : true,
								code : 1106,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize rook #0.
 *
 * White: (0,0) code 1200. Black: (7,7) code 1277.
 *
 * @see Pieza.h
 */
struct Pieza initTower_0(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 0,
								posY : 0,
								Tower_00 : true,
								code : 1200,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 7,
								posY : 7,
								Tower_77 : true,
								code : 1277,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize rook #1.
 *
 * White: (7,0) code 1270. Black: (0,7) code 1207.
 *
 * @see Pieza.h
 */
struct Pieza initTower_1(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 7,
								posY : 0,
								Tower_07 : true,
								code : 1270,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 0,
								posY : 7,
								Tower_70 : true,
								code : 1207,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize bishop #0.
 *
 * White: (2,0) code 1320. Black: (5,7) code 1357.
 *
 * @see Pieza.h
 */
struct Pieza initArfil_0(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 2,
								posY : 0,
								Arfil_20 : true,
								code : 1320,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 5,
								posY : 7,
								Arfil_57 : true,
								code : 1357,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize bishop #1.
 *
 * White: (5,0) code 1350. Black: (2,7) code 1327.
 *
 * @see Pieza.h
 */
struct Pieza initArfil_1(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 5,
								posY : 0,
								Arfil_50 : true,
								code : 1350,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 2,
								posY : 7,
								Arfil_27 : true,
								code : 1327,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize queen.
 *
 * White: (4,0) code 1540. Black: (4,7) code 1547.
 *
 * @see Pieza.h
 */
struct Pieza initReina_0(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 4,
								posY : 0,
								Queen_40 : true,
								code : 1540,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 4,
								posY : 7,
								Queen_47 : true,
								code : 1547,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize king.
 *
 * White: (3,0) code 1630. Black: (3,7) code 1637.
 *
 * @see Pieza.h
 */
struct Pieza initRey_0(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 3,
								posY : 0,
								King_30 : true,
								code : 1630,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 3,
								posY : 7,
								King_37 : true,
								code : 1637,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize knight #0.
 *
 * White: (1,0) code 1710. Black: (6,7) code 1767.
 *
 * @see Pieza.h
 */
struct Pieza initCaballero_0(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 1,
								posY : 0,
								Knight_10 : true,
								code : 1710,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 6,
								posY : 7,
								Knight_67 : true,
								code : 1767,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Initialize knight #1.
 *
 * White: (6,0) code 1760. Black: (1,7) code 1717.
 *
 * @see Pieza.h
 */
struct Pieza initCaballero_1(bool white) {

	if (white == true) {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 6,
								posY : 0,
								Knight_60 : true,
								code : 1760,
								selected : false
							};
		return dude;
	}
	else {
		struct Pieza dude = {
								muerto : false,
								blanco : white,
								posX : 1,
								posY : 7,
								Knight_17 : true,
								code : 1717,
								selected : false
							};
		return dude;
	}
}

/**
 * @brief Print piece attributes to stdout.
 *
 * Displays whether the piece is alive/dead, white/black, its position,
 * and basic type info for the two specific codes it checks (1101, 1176).
 * @note Dead code — never called in active execution paths.
 * @see Pieza.h
 */
void printPieza(struct Pieza dude) {

	printf("Atributos:\n");

	if (dude.muerto == true) printf("¿Vivo o muerto? --- Pieza Muerta\n");
	else printf("¿Vivo o muerto? --- Pieza Viva\n");

	if (dude.blanco == true) printf("¿Blanco o negro? --- Color Blanco\n");
	else printf("¿Blanco o negro? --- Color Negro\n");

	printf("Posicion --- (%d, %d)\n", dude.posX, dude.posY);

	if (dude.code == 1101) printf("Pieza --- Peon Blanco codigo 01 \n");
	if (dude.code == 1176) printf("Pieza --- Peon Blanco codigo 76 \n");
}