/**
 * @file Peon.h
 * @brief 3D chess piece mesh generation and rendering.
 *
 * Despite the name "Peon" (Spanish: Pawn), this file provides the mesh
 * construction, update, and rendering for ALL SIX chess piece types:
 * Pawn, Rook (Torre), Bishop (Arfil), Queen (Reina), King (Rey), Knight (Caballero).
 *
 * Each piece is built as a SURFACE OF REVOLUTION — concentric rings of vertices
 * at different heights and radii, connected by triangular facets into a MatrixMesh.
 *
 * Three construction patterns exist:
 * 1. **Hardcoded** (Pawn, Rook, Bishop) — 6 rings with fixed hardcoded radii
 * 2. **Data-driven** (Queen, King, Knight) — a "sculpture" matrix stores
 *    (radius, height) pairs per layer, enabling complex profiles and animation
 *
 * Each piece type follows an init → update → render pattern:
 * - init*(): Create the mesh once (called once at startup)
 * - update*(): Reposition all vertices relative to a new board position (every frame)
 * - render*(): Call update*(), then draw all facets via renderFacet() (every frame)
 *
 * Color scheme: white pieces use mod=0 (gray), black pieces use mod=1 (red).
 *
 * @see README.md § "File-by-File Explanation" → "Peon.h / Peon.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "Peon.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Peon"
 * @see README.md § "Architecture" (Peon depends on geometry, Matrix, Vector3D)
 */

#include <stdio.h>
#include <math.h>
#include <GL/glut.h>
#include <stdbool.h>
#include "Vector3D.h"
#include "Matrix.h"
#include "geometry.h"

#ifndef _MESH_
#define _MESH_

#ifdef __cplusplus
extern "C" {
#endif

///////////////
//			 //
//    PEON   //
//           //
///////////////

/**
 * @brief 3D mesh for a chess piece — built as a surface of revolution.
 *
 * The piece is constructed from `layers` concentric rings of vertices
 * (stored in `points` as a MatrixV where each row is one ring).
 * Adjacent rings are connected by triangular facets stored in `mesh`
 * (a MatrixMesh where each row connects one pair of adjacent rings).
 *
 * Key fields:
 * - points: MatrixV of dimensions (layers × (numPartition+1)).
 *   points.A[i][j] is vertex j of ring i.
 * - mesh: MatrixMesh of dimensions (facetRows × numPartition).
 *   mesh.A[2*i][j] and mesh.A[2*i+1][j] are the two triangles
 *   connecting ring i to ring i+1 at segment j.
 * - sculpture: (layers × 2) MATRIZ storing (radius, height) per layer.
 *   Used only by Queen, King, Knight for data-driven profiles.
 * - i, j: **Scratch loop variables** — not configuration fields.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Peon"
 * @see README.md § "Developer Gotchas" (Gotcha #3 — i, j are scratch fields)
 * @see README.md § "Developer Gotchas" (Gotcha #13 — layers field is uninitialized for Pawn/Rook/Bishop)
 */
	struct Peon{
		Vector3D position;   /**< Piece center position on the board */
		MatrixV points;      /**< Vertex rings (each row = one height layer) */
		double radius;       /**< Base radius of the piece */
		int numPartition;    /**< Tessellation segments per ring (25) */
		bool white;          /**< Color: true=gray, false=red */
		MatrixMesh mesh;     /**< Facet grid — the piece surface */
		int i;               /**< SCRATCH — loop variable in update/render */
		int j;               /**< SCRATCH — loop variable in update/render */
		double ocilation;    /**< Oscillation phase (used by Queen/King/Knight) */
		int layers;          /**< Number of vertex rings (only set by Queen/King/Knight) */
		MATRIZ sculpture;    /**< (radius, height) per layer — data-driven profile */
	};

	// Pawn (Peon) — 6 rings, 10 facet rows
	struct Peon initPeon(int n, Vector3D c, double radius, bool w);
	void renderPawn(struct Peon peon, Vector3D position, struct rotationMats U);
	void updatePawn(struct Peon * peon, Vector3D newPosition);


///////////////
//			 //
//   TORRE   //
//           //
///////////////

	// Rook (Torre) — 6 rings, 10 facet rows
	struct Peon initTorre(int n, Vector3D c, double r, bool w);
	void updateTorre(struct Peon * torre, Vector3D newPosition);
	void renderTorre(struct Peon torre, Vector3D position, struct rotationMats U);

/////////////////
//			   //
//    ARFIL    //
//             //
/////////////////

	// Bishop (Arfil) — 6 rings, 10 facet rows, offset layer 2
	struct Peon initArfil(int n, Vector3D c, double r, bool w);
	void updateArfil(struct Peon * torre, Vector3D newPosition);
	void renderArfil(struct Peon torre, Vector3D position, struct rotationMats U);

/////////////////
//			   //
//    REINA    //
//             //
/////////////////

	// Queen (Reina) — 12 rings, 18 facet rows, DATA-DRIVEN profile
	struct Peon initReina(int n, Vector3D c, double r, bool w);
	void auxUpdatePleaseReina(int i, struct Peon * dude, double radio, double altura, Vector3D newPosition, double var);
	void updateReina(struct Peon * torre, Vector3D newPosition, double var);
	void renderReina(struct Peon torre, Vector3D position, struct rotationMats U, double var);


/////////////////
//			   //
//     REY     //
//             //
/////////////////

	// King (Rey) — 18 rings, 24 facet rows, DATA-DRIVEN profile, tallest piece
	struct Peon initRey(int n, Vector3D c, double r, bool w);
	void auxUpdatePleaseRey(int i, struct Peon * dude, double radio, double altura, Vector3D newPosition, double var);
	void updateRey(struct Peon * torre, Vector3D newPosition, double var);
	void renderRey(struct Peon torre, Vector3D position, struct rotationMats U, double var);


//////////////////s
//			    //
//    KNIGHT    //
//              //
//////////////////

	// Knight (Caballero) — 10 rings, 16 facet rows, DATA-DRIVEN profile, asymmetric
	struct Peon initCaballero(int n, Vector3D c, double r, bool w);
	void auxUpdatePleaseCaballero(int i, struct Peon * dude, double radio, double altura, Vector3D newPosition, double var);
	void updateCaballero(struct Peon * torre, Vector3D newPosition, double var);
	void renderCaballero(struct Peon torre, Vector3D position, struct rotationMats U, double var);


#ifdef __cplusplus
}
#endif

#endif
