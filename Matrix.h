/**
 * @file Matrix.h
 * @brief Matrix operations, 3D rotation system, and graph algorithms.
 *
 * Provides:
 * - MATRIZ (2D dynamic double array) and MatrixV (2D dynamic Vector3D array)
 * - Memory management: creaEspacioMatriz(), creaEspacioMatrixV(), liberaEspacioMatriz()
 * - rotationMats: Z-axis rotation bundled with column vectors for the rendering pipeline
 * - Graph utilities: adjacency matrices, Dijkstra's shortest path (experimental)
 *
 * @see README.md § "File-by-File Explanation" → "Matrix.h / Matrix.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "Matrix.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "MATRIZ"
 * @see README.md § "Architecture" (Matrix sits above Vector3D in the dependency graph)
 */

#include "list.h"
#include <stdbool.h>
#include "Vector3D.h"

#ifndef _MATRIX_
#define _MATRIX_

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief A dynamically allocated m×n matrix of doubles.
 *
 * Used for: adjacency matrices (Simplex.Adj), rotation matrices (rotationMats.rotZ),
 * board state (Tablero.codigoActualPieza, Tablero.boolVar),
 * and piece sculpture data (Peon.sculpture for Queen/King/Knight).
 *
 * Memory is allocated by creaEspacioMatriz() but freed only by the never-called
 * liberaEspacioMatriz() — all MATRIZ allocations leak.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "MATRIZ"
 * @see README.md § "Memory Allocation Map"
 */
typedef struct _matriz_{
  int m, n;       /**< Dimensions: m rows, n columns */
  double **A;      /**< Row-major 2D array, A[i][j] */
}MATRIZ;

int digitCounter(int n);
void space(int n);

/**
 * @brief Find the index of a value in a linked list.
 * @param pl Pointer to list head
 * @param vertex Value to locate
 * @return Index (0-based) of vertex in the list.
 * @note Dead code — never called in active execution paths.
 * @see README.md § "Call Graph & Dead Code"
 */
int Index(struct lista *pl, int vertex);

/**
 * @brief Allocate an m×n matrix of doubles.
 *
 * Allocates m row pointers, then n doubles per row.
 * On allocation failure, frees any already-allocated rows before returning.
 *
 * @param m Number of rows
 * @param n Number of columns
 * @return MATRIZ with allocated A, or A=NULL on failure.
 * @warning Caller is responsible for freeing — but nothing ever calls liberaEspacioMatriz().
 * @see README.md § "Memory Allocation Map"
 */
MATRIZ creaEspacioMatriz(int m, int n);

/**
 * @brief Read matrix dimensions and entries from stdin.
 * @note Dead code — interactive input, never called in graphics mode.
 */
int leeMatriz(MATRIZ *mat);

/**
 * @brief Print matrix to stdout.
 * @note Prints TRANSPOSED — outer loop over columns, inner over rows.
 * @see README.md § "Developer Gotchas" (Gotcha #12 — transposed output)
 */
int escMatriz(MATRIZ mat);

/**
 * @brief Allocate an n×n zero matrix.
 *
 * The parameter Table1 is passed by value but immediately overwritten —
 * it is purely an output parameter and its input value is ignored.
 *
 * @param Table1 Ignored input (overwritten)
 * @param n Dimension
 * @return n×n zero matrix
 * @see README.md § "Memory Allocation Map" (calls creaEspacioMatriz, leak)
 */
MATRIZ tableZeroReal(MATRIZ Table1, int n);

/**
 * @brief Allocate an n×n zero matrix (thin wrapper).
 * @note Dead code — no caller in active paths.
 */
MATRIZ AdjMatrixWeights(int n);

/**
 * @brief Free a MATRIZ and all its row arrays.
 *
 * This function EXISTS and is correct — but it is NEVER CALLED by any code path.
 * This is why all MATRIZ allocations leak.
 *
 * @see README.md § "Memory Allocation Map"
 * @see README.md § "Developer Gotchas" (the free function exists but is unused)
 */
int liberaEspacioMatriz(MATRIZ *mat);

/**
 * @brief Multiply a 3×3 matrix by a Vector3D.
 *
 * Treats the matrix columns as basis vectors, scales them by v's components,
 * and sums the result. Used for applying rotations to vertices.
 *
 * @param mat 3×3 matrix
 * @param v Input vector
 * @return mat × v (new vector)
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index"
 */
Vector3D matMult3D(MATRIZ mat, Vector3D v);

/**
 * @brief Add a weighted undirected edge to an adjacency matrix.
 * @note Dead code — no caller; experimental graph feature.
 */
void addEdgeWW(MATRIZ mat, int m, int n, double weight);

/**
 * @brief Find neighbors of vertex s in an adjacency graph.
 * @note Only called by dijkstraW() — both are dead code.
 */
struct lista* vecindadR(MATRIZ mat, struct lista *pl, int s);

/**
 * @brief Dijkstra's shortest path algorithm on weighted adjacency matrices.
 *
 * Finds and prints the shortest path from vertex s to vertex f.
 *
 * @param mat Weighted adjacency matrix
 * @param s Source vertex
 * @param f Target vertex
 * @note Dead code — experimental graph algorithm, never used in chess/graphics.
 * @see README.md § "Call Graph & Dead Code"
 */
void dijkstraW(MATRIZ mat, int s, int f);

/**
 * @brief A dynamically allocated m×n matrix of Vector3D.
 *
 * Used primarily as Peon.points — each row represents a ring of vertices
 * at a specific height around the piece's vertical axis, forming the
 * surface-of-revolution mesh.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "MatrixV"
 * @see Peon.c (all piece init functions populate this)
 */
typedef struct _matrixV_{
	int m, n;          /**< Dimensions: m layers, n+1 vertices per ring */
	Vector3D **A;       /**< Row-major 2D array of vectors */
}MatrixV;

/**
 * @brief Allocate an m×n matrix of Vector3D.
 * @warning Leaks — no corresponding free function exists.
 * @see README.md § "Memory Allocation Map"
 */
MatrixV creaEspacioMatrixV(int m, int n);

/**
 * @brief Bundles a Z-axis rotation matrix with its column vectors and scratch space.
 *
 * This struct is the central rotation mechanism for the entire rendering pipeline.
 * Instead of multiplying every vertex by a matrix (expensive), the rotation is
 * stored as three column vectors (aX, aY, aZ). rot3D() applies the rotation by
 * computing dot products with these columns, storing the result in aux.
 *
 * The caller then reads U.aux to get the rotated result.
 *
 * Fields:
 * - theta: current rotation angle in radians
 * - rotZ: 3×3 Z-rotation matrix (kept in sync with theta)
 * - aX, aY, aZ: Column vectors of rotZ (pre-extracted for fast dot products)
 * - aux: Scratch variable — rot3D() writes the rotated result here
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "rotationMats"
 * @see README.md § "Developer Gotchas" (Gotcha #3 — aux is a scratch field, not configuration)
 * @see Matrix.c :: rot3D() (writes to U.aux)
 * @see geometry.c :: renderFacet() (reads U.aux for vertex and normal positions)
 */
struct rotationMats{
	double theta;        /**< Current rotation angle (radians) */
	MATRIZ rotZ;         /**< 3×3 Z-axis rotation matrix */
	Vector3D aX;         /**< First column of rotZ */
	Vector3D aY;         /**< Second column of rotZ */
	Vector3D aZ;         /**< Third column of rotZ */
	Vector3D aux;        /**< Scratch — rot3D() stores rotated vector here */
};

/**
 * @brief Initialize a rotationMats struct for Z-axis rotation by angle theta.
 *
 * Creates the 3×3 rotation matrix:
 *   [cos(θ)  -sin(θ)  0]
 *   [sin(θ)   cos(θ)  0]
 *   [  0        0     1]
 *
 * And extracts column vectors aX, aY, aZ for fast rotation.
 *
 * @param theta Rotation angle in radians
 * @return Initialized rotationMats
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index"
 * @see Main.c (called for U, V, W rotation instances)
 */
struct rotationMats initRotation(double theta);

/**
 * @brief Update an existing rotation to a new angle.
 *
 * Updates rotZ matrix entries and their column vector extracts (aX, aY, aZ).
 * Called every frame from TimerFunction() to animate rotations.
 *
 * @param U Pointer to rotation struct
 * @param theta New rotation angle in radians
 * @see Main.c :: TimerFunction() (calls this every 20ms)
 */
void updateRotation(struct rotationMats * U, double theta);

/**
 * @brief Apply the rotation stored in U to vector v.
 *
 * Computes rotated components via dot products with column vectors:
 *   U->aux.x = v · U->aX
 *   U->aux.y = v · U->aY
 *   U->aux.z = v · U->aZ
 *
 * The result is stored in U->aux — the caller must read it from there.
 * This is the core rotation applied to every vertex and normal before rendering.
 *
 * @param U Rotation struct (result written to U->aux)
 * @param v Vector to rotate
 * @see README.md § "Architecture" → "Render Loop" (every vertex passes through rot3D)
 * @see geometry.c :: renderFacet() (primary caller — rotates vertices and normals)
 */
void rot3D(struct rotationMats * U, Vector3D v);

#ifdef __cplusplus
}
#endif

#endif
