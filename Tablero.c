/**
 * @file Tablero.c
 * @brief Implementation of board state management, piece placement, and movement validation.
 *
 * This is the most complex module in the project. It provides:
 * - Board initialization with the standard starting chess position
 * - Piece rendering by scanning the 8×8 code matrix
 * - The movement engine (activateSelection) handling all six piece types
 * - Cursor highlight rendering
 *
 * activateSelection() is the largest function (~800 lines) — a two-press state
 * machine with 25-level nested if-else chains for each piece type, and massive
 * code duplication between white and black branches.
 *
 * @see README.md § "File-by-File Explanation" → "Tablero.h / Tablero.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "Tablero.c"
 * @see README.md § "Bad Practices & Issues" (25-level nested if-else, missing collision detection)
 * @see README.md § "Architecture" → "Piece Movement Flow"
 */

#include <stdio.h>
#include <math.h>
#include <GL/glut.h>
#include <stdbool.h>
#include "Vector3D.h"
#include "Matrix.h"
#include "geometry.h"
#include "Pieza.h"
#include "Tablero.h"

/**
 * @brief Initialize the chess board with the standard starting position.
 *
 * If testdrive == 1: allocates two 8×8 matrices (codigoActualPieza for piece codes,
 * boolVar for factions) and populates all 32 pieces using a 25-level nested if-else.
 * Empty cells get code 1100 and faction 0.0.
 *
 * If testdrive != 1: returns an uninitialized Tablero with garbage values (dangerous).
 *
 * @param testdrive Must be 1 for proper initialization
 * @param R Cell radius (0.2)
 * @param p Board center position
 * @param U Rotation state
 * @return Initialized board
 * @warning 25+ levels of nested if-else — any board layout change requires
 *          navigating extremely deep indentation.
 * @see Tablero.h
 * @see README.md § "Bad Practices & Issues" → Issue #7
 */
struct Tablero initTablero(int testdrive, double R, Vector3D p, struct rotationMats U) {

	if (testdrive == 1) {
		struct Tablero tabla;
		tabla.codigoActualPieza = tableZeroReal(tabla.codigoActualPieza, 8);
		tabla.boolVar = tableZeroReal(tabla.boolVar, 8);
		int i;
		int j;
		double r = 0.2;
		for (i = 0; i < 8; i++)
			for (int j = 0; j < 8; ++j) {
				if (i == 0 && j == 1) {tabla.codigoActualPieza.A[i][j] = 1101; tabla.boolVar.A[i][j] = 1.0;}
				else {
					if (i == 7 && j == 6) {tabla.codigoActualPieza.A[i][j] = 1176;  tabla.boolVar.A[i][j] = 2.0;}
					else {
						if (i == 1 && j == 1) {tabla.codigoActualPieza.A[i][j] = 1111;  tabla.boolVar.A[i][j] = 1.0;}
						else {
							if (i == 6 && j == 6) {tabla.codigoActualPieza.A[i][j] = 1166;  tabla.boolVar.A[i][j] = 2.0;}
							else{
								if (i == 2 && j == 1) {tabla.codigoActualPieza.A[i][j] = 1121;  tabla.boolVar.A[i][j] = 1.0;}
								else {
									if (i == 5 && j == 6) {tabla.codigoActualPieza.A[i][j] = 1156;  tabla.boolVar.A[i][j] = 2.0;}
									else {
										if (i == 3 && j == 1) {tabla.codigoActualPieza.A[i][j] = 1131;  tabla.boolVar.A[i][j] = 1.0;}
										else {
											if (i == 4 && j == 6) {tabla.codigoActualPieza.A[i][j] = 1146; tabla.boolVar.A[i][j] = 2.0;}
											else {
												if (i == 4 && j == 1) {tabla.codigoActualPieza.A[i][j] = 1141; tabla.boolVar.A[i][j] = 1.0;}
												else {
													if (i == 3 && j == 6) {tabla.codigoActualPieza.A[i][j] = 1136; tabla.boolVar.A[i][j] = 2.0;}
													else {
														if (i == 5 && j == 1) {tabla.codigoActualPieza.A[i][j] = 1151; tabla.boolVar.A[i][j] = 1.0;}
														else {
															if (i == 2 && j == 6) {tabla.codigoActualPieza.A[i][j] = 1126; tabla.boolVar.A[i][j] = 2.0;}
															else {
																if (i == 6 && j == 1) {tabla.codigoActualPieza.A[i][j] = 1161; tabla.boolVar.A[i][j] = 1.0;}
																else {
																	if (i == 1 && j == 6) {tabla.codigoActualPieza.A[i][j] = 1116; tabla.boolVar.A[i][j] = 2.0;}
																	else {
																		if (i == 7 && j == 1) {tabla.codigoActualPieza.A[i][j] = 1171; tabla.boolVar.A[i][j] = 1.0;}
																		else{
																			if (i == 0 && j == 6) {tabla.codigoActualPieza.A[i][j] = 1106; tabla.boolVar.A[i][j] = 2.0;}
																			else {
																				if (i == 0 && j == 0) {tabla.codigoActualPieza.A[i][j] = 1200; tabla.boolVar.A[i][j] = 1.0;}
																				else {
																					if (i == 7 && j == 7) {tabla.codigoActualPieza.A[i][j] = 1277; tabla.boolVar.A[i][j] = 2.0;}
																					else {
																						if (i == 0 && j == 7) {tabla.codigoActualPieza.A[i][j] = 1207; tabla.boolVar.A[i][j] = 2.0;}
																						else {
																							if (i == 7 && j == 0) {tabla.codigoActualPieza.A[i][j] = 1270; tabla.boolVar.A[i][j] = 1.0;}
																							else {
																								if (i == 2 && j == 0) {tabla.codigoActualPieza.A[i][j] = 1320; tabla.boolVar.A[i][j] = 1.0;}
																								else{
																									if (i == 5 && j == 7) {tabla.codigoActualPieza.A[i][j] = 1357; tabla.boolVar.A[i][j] = 2.0;}
																									else {
																										if (i == 5 && j == 0) {tabla.codigoActualPieza.A[i][j] = 1350; tabla.boolVar.A[i][j] = 1.0;}
																										else {
																											if (i == 2 && j == 7) {tabla.codigoActualPieza.A[i][j] = 1327; tabla.boolVar.A[i][j] = 2.0;}
																											else {
																												if (i == 4 && j == 0) {tabla.codigoActualPieza.A[i][j] = 1540; tabla.boolVar.A[i][j] = 1.0;}
																												else {
																													if (i == 4 && j == 7) {tabla.codigoActualPieza.A[i][j] = 1547; tabla.boolVar.A[i][j] = 2.0;}
																													else {
																														if (i == 3 && j == 0) {tabla.codigoActualPieza.A[i][j] = 1630; tabla.boolVar.A[i][j] = 1.0;}
																														else {
																															if (i == 3 && j == 7) {tabla.codigoActualPieza.A[i][j] = 1637; tabla.boolVar.A[i][j] = 2.0;}
																															else {
																																if (i == 1 && j == 0) {tabla.codigoActualPieza.A[i][j] = 1710; tabla.boolVar.A[i][j] = 1.0;}
																																else {
																																	if (i == 6 && j == 7) {tabla.codigoActualPieza.A[i][j] = 1767; tabla.boolVar.A[i][j] = 2.0;}
																																	else {
																																		if (i == 6 && j == 0) {tabla.codigoActualPieza.A[i][j] = 1760; tabla.boolVar.A[i][j] = 1.0;}
																																		else {
																																			if (i == 1 && j == 7) {tabla.codigoActualPieza.A[i][j] = 1717; tabla.boolVar.A[i][j] = 2.0;}
																																			else {
																																				tabla.codigoActualPieza.A[i][j] = 1100;
																																				tabla.boolVar.A[i][j] = 0.0;
																																			}
																																		}
																																	}
																																}
																															}
																														}
																													}
																												}
																											}
																										}
																									}
																								}
																							}
																						}
																					}
																				}
																			}
																		}
																	}
																}
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				} //1st if

			}//end for
		tabla.prestado = initVector3D(0, 0, 0);
		tabla.RadioTabla = R;
		tabla.position = p;
		tabla.U = U;
		return tabla;
	} else {
		struct Tablero tabla;
		return tabla;
	}



}

/**
 * @brief Find and render a piece on the board by scanning the code matrix.
 *
 * For the given Pieza (which has a code), scans all 64 cells to find the
 * matching code, computes the world-space position in tabla->prestado, and
 * dispatches to the appropriate render function based on code range:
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
 * @see Tablero.h
 * @see README.md § "Bad Practices & Issues" → Issue #15 (inefficient lookup)
 */
void drawPieza(struct Tablero * tabla, struct Pieza dude, struct Peon peon, struct rotationMats U, double var) {

	for (peon.i = 0; peon.i < 8; peon.i++)
		for (peon.j = 0; peon.j < 8; peon.j++) {
			if (dude.code == tabla->codigoActualPieza.A[peon.i][peon.j]) {
				tabla->prestado.x = 2 * tabla->RadioTabla * (peon.i-4) + tabla->position.x;
				tabla->prestado.y = 2 * tabla->RadioTabla * (peon.j-4) + tabla->position.y;
				tabla->prestado.z = 0.25 + tabla->position.z;
				if (1100 < dude.code && dude.code < 1200) renderPawn(peon, tabla->prestado, tabla->U);
				if (1199 < dude.code && dude.code < 1300) renderTorre(peon, tabla->prestado, tabla->U);
				if (1299 < dude.code && dude.code < 1400) renderArfil(peon, tabla->prestado, tabla->U);
				if (1499 < dude.code && dude.code < 1600) renderReina(peon, tabla->prestado, tabla->U, var);
				if (1599 < dude.code && dude.code < 1700) renderRey(peon, tabla->prestado, tabla->U, var);
				if (1699 < dude.code && dude.code < 1800) renderCaballero(peon, tabla->prestado, tabla->U, var);
			}
		}
}

/**
 * @brief Move a piece on the board.
 * @note Dead code — hardcodes code 1101 regardless of actual piece type.
 *       activateSelection() handles all movement instead.
 * @see Tablero.h
 * @see README.md § "Call Graph & Dead Code"
 */
void moverPieza(struct Tablero * tabla, struct Pieza * dude, int i, int j) {
	tabla->codigoActualPieza.A[dude->posX][dude->posY] = 1100;
	dude->posX = i;
	dude->posY = j;
	tabla->codigoActualPieza.A[i][j] = 1101;
}

/**
 * @brief Update the cursor position.
 * @see Tablero.h
 */
void moverSelector(struct Selector * dude, int i, int j) {
	dude->posX = i;
	dude->posY = j;
}

/**
 * @brief Check if x is strictly between a and b.
 *
 * @param a Lower bound
 * @param b Upper bound
 * @param x Value to test
 * @return true if a < x < b
 *
 * @warning **BUG** — the false branch is `else false;` which is a statement
 *          with no effect, not `else return false;`. Missing `return`.
 *          This function returns garbage when the condition is false.
 *
 * @see Tablero.h
 * @see README.md § "Bad Practices & Issues" → Bug #2
 */
bool intervalo(double a, double b, double x) {
	if (a < x && x < b) return true;
	else false;
}

/**
 * @brief The movement engine — validates and executes piece moves with chess rules.
 *
 * Two-press state machine:
 * 1. First press (select==false): records the cell under cursor as the selected piece
 * 2. Second press (select==true): validates the destination against movement rules
 *    for the selected piece type, and if valid, moves the piece code+faction.
 *
 * Movement rules implemented:
 * - **Pawn**: forward 1 (or 2 from start), diagonal capture. Edge-column special cases.
 * - **Knight**: L-shape (2+1). No path blocking (knights jump).
 * - **King**: 8-neighborhood (1 square any direction).
 * - **Bishop**: Any diagonal distance (NO collision detection — jumps through pieces).
 * - **Rook**: Any orthogonal distance (NO collision detection).
 * - **Queen**: Combination of bishop + rook (NO collision detection).
 *
 * Faction check: target must be empty (0.0) or enemy.
 * Uses `sqrt((x)²)` for floating-point comparisons — should be `fabs(x)`.
 *
 * @param tabla Board state (read/write)
 * @param dude Selector cursor state (read/write)
 * @param active Selection trigger (true on keypress)
 * @return Always returns false (resets the selection flag)
 * @warning Massive code duplication — white and black branches are copy-pasted
 *          with the faction check inverted. ~800 lines.
 * @see Tablero.h
 * @see README.md § "Bad Practices & Issues" (sqrt abuse, missing collision, duplication)
 * @see README.md § "Architecture" → "Piece Movement Flow"
 */
bool activateSelection(struct Tablero * tabla, struct Selector * dude, bool active) {

	if (active == true) {

		if (dude->select == false) {
			if (tabla->codigoActualPieza.A[dude->posX + 4][dude->posY + 4] > 1100) {
				dude->selectedX = dude->posX + 4;
				dude->selectedY = dude->posY + 4;
				printf("Seleccionaste Pieza -- (%d, %d)\n\n", dude->selectedX, dude->selectedY);
				dude->select = true;
			}

		} else {
			dude->select = false;
			double auxCode = tabla->codigoActualPieza.A[dude->selectedX][dude->selectedY];
			double auxColor = tabla->boolVar.A[dude->selectedX][dude->selectedY];
			double auxAttack = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
			tabla->codigoActualPieza.A[dude->selectedX][dude->selectedY] = 1100;

			if (auxCode > 1100)
				tabla->boolVar.A[dude->selectedX][dude->selectedY] = 0.0;

			// PAWN MOVEMENT (code range 1100-1200)
			if (intervalo(1099, 1200, auxCode) == true) {

				// White pawn
				if (sqrt((auxColor - 1)*(auxColor - 1)) < 0.001) {
					if (sqrt((auxAttack - 2)*(auxAttack - 2)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {
						printf("\nSelected White Piece\n");
						if (dude->selectedX == 0 || dude->selectedX == 7){
							if (dude->selectedX == 0)
								if ((dude->posX + 4 == dude->selectedX + 1 || dude->posX + 4 == dude->selectedX) && dude->posY + 4 == dude->selectedY + 1) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
									if (dude->posX + 4 == dude->selectedX + 1) {
										if (sqrt((auxAttackX - 2)*(auxAttackX - 2)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
									} else {
										if (sqrt((auxAttackX - 2)*(auxAttackX - 2)) >= 0.001 && sqrt((auxAttackX - 1)*(auxAttackX - 1)) >= 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}

									}
								} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

							if (dude->selectedX == 7)
								if ((dude->posX + 4 == dude->selectedX - 1 || dude->posX + 4 == dude->selectedX) && dude->posY + 4 == dude->selectedY + 1) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
									if (dude->posX + 4 == dude->selectedX - 1) {
										if (sqrt((auxAttackX - 2)*(auxAttackX - 2)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
									} else {
										if (sqrt((auxAttackX - 2)*(auxAttackX - 2)) >= 0.001 && sqrt((auxAttackX - 1)*(auxAttackX - 1)) >= 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}

									}
								} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

						} else {

							if ((dude->posX + 4 == dude->selectedX + 1 || dude->posX + 4 == dude->selectedX || dude->posX + 4 == dude->selectedX - 1) && dude->posY + 4 == dude->selectedY + 1) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
									if (dude->posX + 4 == dude->selectedX + 1 || dude->posX + 4 == dude->selectedX - 1) {
										if (sqrt((auxAttackX - 2)*(auxAttackX - 2)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
									} else {
										if (sqrt((auxAttackX - 2)*(auxAttackX - 2)) >= 0.001 && sqrt((auxAttackX - 1)*(auxAttackX - 1)) >= 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}

									}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}
						}
					}else{tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}
				// Black pawn (mirror logic with direction reversed)
				} else {

					if (sqrt((auxColor - 2)*(auxColor - 2)) < 0.001) {
						if (sqrt((auxAttack - 1)*(auxAttack - 1)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {
						printf("\nSelected Black Piece\n");
						if (dude->selectedX == 0 || dude->selectedX == 7){
							if (dude->selectedX == 0)
								if ((dude->posX + 4 == dude->selectedX - 1 || dude->posX + 4 == dude->selectedX) && dude->posY + 4 == dude->selectedY - 1) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
									if (dude->posX + 4 == dude->selectedX - 1) {
										if (sqrt((auxAttackX - 1)*(auxAttackX - 1)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
									} else {
										if (sqrt((auxAttackX - 1)*(auxAttackX - 1)) >= 0.001 && sqrt((auxAttackX - 1)*(auxAttackX - 1)) >= 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}

									}
								} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

							if (dude->selectedX == 7)
								if ((dude->posX + 4 == dude->selectedX + 1 || dude->posX + 4 == dude->selectedX) && dude->posY + 4 == dude->selectedY - 1) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
									if (dude->posX + 4 == dude->selectedX + 1) {
										if (sqrt((auxAttackX - 1)*(auxAttackX - 1)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
									} else {
										if (sqrt((auxAttackX - 1)*(auxAttackX - 1)) >= 0.001 && sqrt((auxAttackX - 1)*(auxAttackX - 1)) >= 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}

									}
								} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

						} else {

							if ((dude->posX + 4 == dude->selectedX + 1 || dude->posX + 4 == dude->selectedX || dude->posX + 4 == dude->selectedX - 1) && dude->posY + 4 == dude->selectedY - 1) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
									if (dude->posX + 4 == dude->selectedX + 1 || dude->posX + 4 == dude->selectedX - 1) {
										if (sqrt((auxAttackX - 1)*(auxAttackX - 1)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
									} else {
										if (sqrt((auxAttackX - 1)*(auxAttackX - 1)) >= 0.001 && sqrt((auxAttackX - 1)*(auxAttackX - 1)) >= 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}

									}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}
						}
					} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}
					} else {
						tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
						printf("\nNo piece selected\n");
					}
				}
			}//end of Peon

			// KNIGHT MOVEMENT (code range 1700-1800)
			if (intervalo(1699, 1800, auxCode) == true) {

				// White knight
				if (sqrt((auxColor - 1)*(auxColor - 1)) < 0.001) {
					if (sqrt((auxAttack - 2)*(auxAttack - 2)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {

							if (
									((dude->posX + 4 == dude->selectedX + 2) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX + 1) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX - 1) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX - 2) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
										if (sqrt((auxAttackX - 2)*(auxAttackX - 2)) < 0.001 || sqrt((auxAttackX - 0)*(auxAttackX - 0)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

					} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}
				// Black knight (same L-shape logic, different faction check)
				} else {
					if (sqrt((auxAttack - 1)*(auxAttack - 1)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {

							if (
									((dude->posX + 4 == dude->selectedX + 2) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX + 1) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX - 1) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX - 2) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
										if (sqrt((auxAttackX - 1)*(auxAttackX - 1)) < 0.001 || sqrt((auxAttackX - 0)*(auxAttackX - 0)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

					} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

				}
			}//end of Knight

			// KING MOVEMENT (code range 1600-1700)
			if (intervalo(1599, 1700, auxCode) == true) {

				// White king — 8-neighborhood
				if (sqrt((auxColor - 1)*(auxColor - 1)) < 0.001) {
					if (sqrt((auxAttack - 2)*(auxAttack - 2)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {

							if (
									((dude->posX + 4 == dude->selectedX - 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX + 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY || dude->posY + 4 == dude->selectedY - 1))
								) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
										if (sqrt((auxAttackX - 2)*(auxAttackX - 2)) < 0.001 || sqrt((auxAttackX - 0)*(auxAttackX - 0)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

					} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}
				// Black king
				} else {
					if (sqrt((auxAttack - 1)*(auxAttack - 1)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {

							if (
									((dude->posX + 4 == dude->selectedX - 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX + 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY || dude->posY + 4 == dude->selectedY - 1))
								) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
										if (sqrt((auxAttackX - 1)*(auxAttackX - 1)) < 0.001 || sqrt((auxAttackX - 0)*(auxAttackX - 0)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

					} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

				}
			}//end of King

			// BISHOP MOVEMENT (code range 1300-1400) — any diagonal, no collision detection
			if (intervalo(1299, 1400, auxCode) == true) {

				if (sqrt((auxColor - 1)*(auxColor - 1)) < 0.001) {
					if (sqrt((auxAttack - 2)*(auxAttack - 2)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {

							if (
									((dude->posX + 4 == dude->selectedX + 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX + 2) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX + 3) && (dude->posY + 4 == dude->selectedY + 3 || dude->posY + 4 == dude->selectedY - 3))
								||	((dude->posX + 4 == dude->selectedX + 4) && (dude->posY + 4 == dude->selectedY + 4 || dude->posY + 4 == dude->selectedY - 4))
								||	((dude->posX + 4 == dude->selectedX + 5) && (dude->posY + 4 == dude->selectedY + 5 || dude->posY + 4 == dude->selectedY - 5))
								||	((dude->posX + 4 == dude->selectedX + 6) && (dude->posY + 4 == dude->selectedY + 6 || dude->posY + 4 == dude->selectedY - 6))
								||	((dude->posX + 4 == dude->selectedX + 7) && (dude->posY + 4 == dude->selectedY + 7 || dude->posY + 4 == dude->selectedY - 7))

								||	((dude->posX + 4 == dude->selectedX - 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX - 2) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX - 3) && (dude->posY + 4 == dude->selectedY + 3 || dude->posY + 4 == dude->selectedY - 3))
								||	((dude->posX + 4 == dude->selectedX - 4) && (dude->posY + 4 == dude->selectedY + 4 || dude->posY + 4 == dude->selectedY - 4))
								||	((dude->posX + 4 == dude->selectedX - 5) && (dude->posY + 4 == dude->selectedY + 5 || dude->posY + 4 == dude->selectedY - 5))
								||	((dude->posX + 4 == dude->selectedX - 6) && (dude->posY + 4 == dude->selectedY + 6 || dude->posY + 4 == dude->selectedY - 6))
								||	((dude->posX + 4 == dude->selectedX - 7) && (dude->posY + 4 == dude->selectedY + 7 || dude->posY + 4 == dude->selectedY - 7))
								) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
									int truthAux = false;
									int i;
										if (sqrt((auxAttackX - 2)*(auxAttackX - 2)) < 0.001 || sqrt((auxAttackX - 0)*(auxAttackX - 0)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

					} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}
				// Black bishop
				} else {
					if (sqrt((auxAttack - 1)*(auxAttack - 1)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {

							if (
									((dude->posX + 4 == dude->selectedX + 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX + 2) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX + 3) && (dude->posY + 4 == dude->selectedY + 3 || dude->posY + 4 == dude->selectedY - 3))
								||	((dude->posX + 4 == dude->selectedX + 4) && (dude->posY + 4 == dude->selectedY + 4 || dude->posY + 4 == dude->selectedY - 4))
								||	((dude->posX + 4 == dude->selectedX + 5) && (dude->posY + 4 == dude->selectedY + 5 || dude->posY + 4 == dude->selectedY - 5))
								||	((dude->posX + 4 == dude->selectedX + 6) && (dude->posY + 4 == dude->selectedY + 6 || dude->posY + 4 == dude->selectedY - 6))
								||	((dude->posX + 4 == dude->selectedX + 7) && (dude->posY + 4 == dude->selectedY + 7 || dude->posY + 4 == dude->selectedY - 7))

								||	((dude->posX + 4 == dude->selectedX - 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX - 2) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX - 3) && (dude->posY + 4 == dude->selectedY + 3 || dude->posY + 4 == dude->selectedY - 3))
								||	((dude->posX + 4 == dude->selectedX - 4) && (dude->posY + 4 == dude->selectedY + 4 || dude->posY + 4 == dude->selectedY - 4))
								||	((dude->posX + 4 == dude->selectedX - 5) && (dude->posY + 4 == dude->selectedY + 5 || dude->posY + 4 == dude->selectedY - 5))
								||	((dude->posX + 4 == dude->selectedX - 6) && (dude->posY + 4 == dude->selectedY + 6 || dude->posY + 4 == dude->selectedY - 6))
								||	((dude->posX + 4 == dude->selectedX - 7) && (dude->posY + 4 == dude->selectedY + 7 || dude->posY + 4 == dude->selectedY - 7))
								) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
										if (sqrt((auxAttackX - 1)*(auxAttackX - 1)) < 0.001 || sqrt((auxAttackX - 0)*(auxAttackX - 0)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

					} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

				}
			}//end of Rook (Bishop, actually — label is wrong in Spanish)

			// ROOK MOVEMENT (code range 1200-1300) — any orthogonal, no collision detection
			if (intervalo(1199, 1300, auxCode) == true) {

				if (sqrt((auxColor - 1)*(auxColor - 1)) < 0.001) {
					if (sqrt((auxAttack - 2)*(auxAttack - 2)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {

							if (
									((dude->posX + 4 == dude->selectedX) && (dude->posY + 4 != dude->selectedY))
								||	((dude->posX + 4 != dude->selectedX) && (dude->posY + 4 == dude->selectedY))
								) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
									int truthAux = false;
									int i;
										if (sqrt((auxAttackX - 2)*(auxAttackX - 2)) < 0.001 || sqrt((auxAttackX - 0)*(auxAttackX - 0)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

					} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}
				// Black rook
				} else {
					if (sqrt((auxAttack - 1)*(auxAttack - 1)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {

							if (
									((dude->posX + 4 == dude->selectedX) && (dude->posY + 4 != dude->selectedY))
								||	((dude->posX + 4 != dude->selectedX) && (dude->posY + 4 == dude->selectedY))
								) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
										if (sqrt((auxAttackX - 1)*(auxAttackX - 1)) < 0.001 || sqrt((auxAttackX - 0)*(auxAttackX - 0)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

					} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

				}
			}//end of Tower

			// QUEEN MOVEMENT (code range 1500-1600) — diagonal + orthogonal
			if (intervalo(1499, 1600, auxCode) == true) {

				if (sqrt((auxColor - 1)*(auxColor - 1)) < 0.001) {
					if (sqrt((auxAttack - 2)*(auxAttack - 2)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {

							if (
									((dude->posX + 4 == dude->selectedX + 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX + 2) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX + 3) && (dude->posY + 4 == dude->selectedY + 3 || dude->posY + 4 == dude->selectedY - 3))
								||	((dude->posX + 4 == dude->selectedX + 4) && (dude->posY + 4 == dude->selectedY + 4 || dude->posY + 4 == dude->selectedY - 4))
								||	((dude->posX + 4 == dude->selectedX + 5) && (dude->posY + 4 == dude->selectedY + 5 || dude->posY + 4 == dude->selectedY - 5))
								||	((dude->posX + 4 == dude->selectedX + 6) && (dude->posY + 4 == dude->selectedY + 6 || dude->posY + 4 == dude->selectedY - 6))
								||	((dude->posX + 4 == dude->selectedX + 7) && (dude->posY + 4 == dude->selectedY + 7 || dude->posY + 4 == dude->selectedY - 7))

								||	((dude->posX + 4 == dude->selectedX - 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX - 2) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX - 3) && (dude->posY + 4 == dude->selectedY + 3 || dude->posY + 4 == dude->selectedY - 3))
								||	((dude->posX + 4 == dude->selectedX - 4) && (dude->posY + 4 == dude->selectedY + 4 || dude->posY + 4 == dude->selectedY - 4))
								||	((dude->posX + 4 == dude->selectedX - 5) && (dude->posY + 4 == dude->selectedY + 5 || dude->posY + 4 == dude->selectedY - 5))
								||	((dude->posX + 4 == dude->selectedX - 6) && (dude->posY + 4 == dude->selectedY + 6 || dude->posY + 4 == dude->selectedY - 6))
								||	((dude->posX + 4 == dude->selectedX - 7) && (dude->posY + 4 == dude->selectedY + 7 || dude->posY + 4 == dude->selectedY - 7))

								||	((dude->posX + 4 == dude->selectedX) && (dude->posY + 4 != dude->selectedY))
								||	((dude->posX + 4 != dude->selectedX) && (dude->posY + 4 == dude->selectedY))
								) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
									int truthAux = false;
									int i;
										if (sqrt((auxAttackX - 2)*(auxAttackX - 2)) < 0.001 || sqrt((auxAttackX - 0)*(auxAttackX - 0)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

					} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}
				// Black queen
				} else {
					if (sqrt((auxAttack - 1)*(auxAttack - 1)) < 0.001 || sqrt((auxAttack - 0)*(auxAttack - 0)) < 0.001) {

							if (
									((dude->posX + 4 == dude->selectedX + 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX + 2) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX + 3) && (dude->posY + 4 == dude->selectedY + 3 || dude->posY + 4 == dude->selectedY - 3))
								||	((dude->posX + 4 == dude->selectedX + 4) && (dude->posY + 4 == dude->selectedY + 4 || dude->posY + 4 == dude->selectedY - 4))
								||	((dude->posX + 4 == dude->selectedX + 5) && (dude->posY + 4 == dude->selectedY + 5 || dude->posY + 4 == dude->selectedY - 5))
								||	((dude->posX + 4 == dude->selectedX + 6) && (dude->posY + 4 == dude->selectedY + 6 || dude->posY + 4 == dude->selectedY - 6))
								||	((dude->posX + 4 == dude->selectedX + 7) && (dude->posY + 4 == dude->selectedY + 7 || dude->posY + 4 == dude->selectedY - 7))

								||	((dude->posX + 4 == dude->selectedX - 1) && (dude->posY + 4 == dude->selectedY + 1 || dude->posY + 4 == dude->selectedY - 1))
								||	((dude->posX + 4 == dude->selectedX - 2) && (dude->posY + 4 == dude->selectedY + 2 || dude->posY + 4 == dude->selectedY - 2))
								||	((dude->posX + 4 == dude->selectedX - 3) && (dude->posY + 4 == dude->selectedY + 3 || dude->posY + 4 == dude->selectedY - 3))
								||	((dude->posX + 4 == dude->selectedX - 4) && (dude->posY + 4 == dude->selectedY + 4 || dude->posY + 4 == dude->selectedY - 4))
								||	((dude->posX + 4 == dude->selectedX - 5) && (dude->posY + 4 == dude->selectedY + 5 || dude->posY + 4 == dude->selectedY - 5))
								||	((dude->posX + 4 == dude->selectedX - 6) && (dude->posY + 4 == dude->selectedY + 6 || dude->posY + 4 == dude->selectedY - 6))
								||	((dude->posX + 4 == dude->selectedX - 7) && (dude->posY + 4 == dude->selectedY + 7 || dude->posY + 4 == dude->selectedY - 7))

								||	((dude->posX + 4 == dude->selectedX) && (dude->posY + 4 != dude->selectedY))
								||	((dude->posX + 4 != dude->selectedX) && (dude->posY + 4 == dude->selectedY))
								) {
									double auxAttackX = tabla->boolVar.A[dude->posX + 4][dude->posY + 4];
										if (sqrt((auxAttackX - 1)*(auxAttackX - 1)) < 0.001 || sqrt((auxAttackX - 0)*(auxAttackX - 0)) < 0.001) {
											dude->selectedX = dude->posX + 4;
											dude->selectedY = dude->posY + 4;
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										} else {
											tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;
										}
							} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

					} else {tabla->boolVar.A[dude->selectedX][dude->selectedY] = auxColor;}

				}
			}//end of Queen

			printf("Mover pieza seleccionada a -- (%d, %d) = %lg.\n\n", dude->selectedX, dude->selectedY, tabla->boolVar.A[dude->selectedX][dude->selectedY]);
			tabla->codigoActualPieza.A[dude->selectedX][dude->selectedY] = auxCode;

			escMatriz(tabla->boolVar);
		}
	}

	return false;
}

/**
 * @brief Render the cursor highlight box at the selector's current position.
 *
 * Converts cursor coordinates (-4..3) to world space:
 *   x = 2 * r * i + sqrt(0.2² + 0.2²)
 *   y = 2 * r * j + sqrt(0.2² + 0.2²)
 *   z = 1.1 (hovering above the board)
 *
 * Scans all 64 positions to find the one matching the cursor, then calls
 * renderSelectorPiece() to draw the blue highlight box.
 *
 * @param dude Selector state (posX, posY, zentrum)
 * @param selectionAux The cursor highlight box mesh
 * @param U Rotation state
 * @see Tablero.h
 * @see README.md § "Developer Gotchas" (Gotcha #10 — cursor vs board coordinates)
 */
void drawSelector(struct Selector * dude, struct SelectorPiece selectionAux, struct rotationMats U) {

	int i;
	int j;
	double r = 0.2;
	for (i =-4; i < 4; i++)
		for (j =-4; j < 4; j++) {
			if (dude->posX == i && dude->posY == j) {
				dude->zentrum.x = 2 * r * i + sqrt(0.2*0.2 + 0.2*0.2);
				dude->zentrum.y =  2 * r * j + sqrt(0.2*0.2 + 0.2*0.2);
				dude->zentrum.z = 1.1;
	        	renderSelectorPiece(selectionAux, dude->zentrum, U);
			}
		}
}