/**
 * @file geometry.h
 * @brief Central geometry engine: simplices, cube meshes, cubic lattices,
 *        spherical inversion lattices, and cursor/selector visuals.
 *
 * This is the heart of the 3D rendering system. It defines:
 * - Simplex (triangular facet with precomputed normal) — the atomic render unit
 * - MatrixMesh (2D grid of facets) — how piece surfaces are stored
 * - Cube3D (unit cube with 8 vertices + 12 facets)
 * - CubicLattice3D (2D checkerboard grid of cubes — the chess board)
 * - CubicLattice3D3 (3D grid of cubes — the discrete sphere)
 * - SelectorPiece (flat highlight box for the cursor)
 * - MatrixCube / MatrixCube3 (2D and 3D arrays of cubes)
 *
 * The rendering pipeline: init*() creates geometry → update*() repositions →
 * render*() calls renderFacet() which applies rotation via rot3D() and
 * emits GL_TRIANGLES.
 *
 * @see README.md § "File-by-File Explanation" → "geometry.h / geometry.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "geometry.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference"
 * @see README.md § "Architecture" (geometry is the middle layer, between math and app)
 */

#include <stdio.h>
#include <math.h>
#include <GL/glut.h>
#include <stdbool.h>
#include <stdarg.h>
#include "Vector3D.h"
#include "Matrix.h"

#ifndef _GEOMETRY_
#define _GEOMETRY_

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief A list of Vector3D with a count.
 *
 * Used for vertex lists in simplices, cubes, and piece rings.
 * Memory is allocated by startVectorSpace() and never freed.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Vector3DList"
 * @see README.md § "Memory Allocation Map"
 */
	struct Vector3DList{
		int n;           /**< Number of vectors */
		Vector3D * v;    /**< Dynamically allocated array */
	};

	struct Vector3DList startVectorSpace(int n);
	struct Vector3DList VectorSpace(int count, ... );
	void printVectorList(struct Vector3DList lista);

/**
 * @brief A triangular facet — the atomic unit of all 3D rendering.
 *
 * Consists of 3 vertices (stored as a Vector3DList) plus a precomputed
 * unit normal vector for OpenGL lighting. The Adj (adjacency) matrix is
 * allocated but never populated.
 *
 * Created by facet(a,b,c) which computes:
 *   normal = unit(cross(b - a, c - a))
 *
 * Every surface in the project — chess pieces, cubes, lattices, cursors —
 * is composed of Simplex instances arranged in a MatrixMesh.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Simplex"
 * @see geometry.c :: facet() (constructor)
 * @see geometry.c :: renderFacet() (renders one facet via OpenGL)
 * @see geometry.c :: updateFacet() (repositions a facet)
 */
	struct Simplex{
		int dim;                       /**< Dimension (always 3 for triangles) */
		struct Vector3DList vertexSpace; /**< 3 vertices */
		MATRIZ Adj;                     /**< Adjacency matrix (allocated, never populated) */
		Vector3D normal;               /**< Precomputed unit normal for lighting */
	};

	struct Simplex startSimplex(int dim, struct Vector3DList lista);
	struct Simplex SimplexND(int dim_plus_one, ... );

/**
 * @brief Create a triangular facet from three vertices.
 *
 * Computes the unit normal as: normal = unit(cross(b - a, c - a)).
 * This is the fundamental building block — all 3D surfaces are composed
 * of facets created by this function.
 *
 * @param a First vertex
 * @param b Second vertex
 * @param c Third vertex
 * @return Simplex with computed normal
 * @see README.md § "Architecture" → "Initialization Flow" (called by all mesh constructors)
 * @see Peon.c (every piece init calls facet() ~10*n times)
 * @see geometry.c :: initCube3D() (calls facet() 12 times per cube)
 */
	struct Simplex facet(Vector3D a, Vector3D b, Vector3D c);

/**
 * @brief Update a facet's vertices and recompute its normal.
 *
 * Called every frame by piece update functions to reposition meshes.
 * The normal is recomputed as: unit(cross(new_b - new_a, new_c - new_a)).
 *
 * @param Facet Pointer to facet to update
 * @param new_a New first vertex
 * @param new_b New second vertex
 * @param new_c New third vertex
 * @see Peon.c (all update*() functions call this for every facet)
 */
	void updateFacet(struct Simplex * Facet, Vector3D new_a, Vector3D new_b, Vector3D new_c);

/**
 * @brief Core OpenGL draw call: render one triangular facet.
 *
 * Pipeline:
 * 1. Set glColor by (mod % 4): 0=gray, 1=red, 2=green, 3=blue
 * 2. Apply rotation to the normal via rot3D(&U, sim.normal)
 * 3. Emit GL_TRIANGLES: for each of 3 vertices, rot3D() then glVertex3f()
 *
 * This is the single most-called function in the render loop — every
 * facet of every piece, cube, and cursor passes through here.
 *
 * @param sim Facet to render
 * @param U Rotation state (U.aux is used as scratch by rot3D)
 * @param mod Color selector: 0=white/gray, 1=red, 2=green, 3=blue
 * @see README.md § "Architecture" → "Render Loop"
 * @see Matrix.c :: rot3D() (applied to both normal and vertices)
 */
	void renderFacet(struct Simplex sim, struct rotationMats U, int mod);
	void printSimplexInfo(struct Simplex sim);

/**
 * @brief Render a simplex using the old X+Z rotation path.
 * @note Deprecated — the active code path uses renderFacet() with rotationMats.
 * @see README.md § "Call Graph & Dead Code"
 */
	void render_2_Simplex(struct Simplex sim, double theta, int ternario);

	void Cube(double r, Vector3D center, double theta);
	void invertedCube(double r, Vector3D center, Vector3D after, double theta);
	void auxSelectPiece(double r, Vector3D center, double theta);

/**
 * @brief Draw a plane of inverted cubes at 4 possible orientations.
 * @note Dead code in active paths — the hyperbolic view uses
 *       CubicLattice3D + renderInvLattice() instead.
 */
	void invertedPlane(double rad, Vector3D center, double theta, int ternario);

/**
 * @brief A 2D grid of Simplex pointers (Simplex**).
 *
 * This is how all mesh surfaces are stored. For chess pieces:
 * - m = number of facet rows (ring connections: 10 for pawn/rook/bishop,
 *   18 for queen, 24 for king, 16 for knight)
 * - n = number of tessellation segments (numPartition = 25)
 *
 * Each row is a "ring" of facets connecting two adjacent vertex rings.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "MatrixMesh"
 * @see geometry.c :: creaMatrixMesh() (allocator)
 * @see Peon.c (every piece stores its surface as a MatrixMesh)
 */
	typedef struct _matrixMesh_{
		int m, n;             /**< Dimensions: m rows × n columns */
		struct Simplex **A;    /**< Row-major 2D array of facets */
	} MatrixMesh;

/**
 * @brief Allocate an m×n matrix of Simplex.
 * @warning Leaks — no corresponding free function exists.
 * @see README.md § "Memory Allocation Map"
 */
	MatrixMesh creaMatrixMesh(int m, int n);

/**
 * @brief Print a MatrixMesh to stdout.
 * @warning **BUG** — outer loop condition uses `j < mesh.m` instead of `i < mesh.m`.
 *          Since j is uninitialized, this is undefined behavior.
 * @note Dead code — never called.
 * @see README.md § "Bad Practices & Issues" → Bug #4 (geometry.c:300)
 */
	void printMatrixMesh(MatrixMesh mesh);

/**
 * @brief A 3D cube defined by 8 vertices and 12 triangular facets.
 *
 * The mesh is 6×2: 6 faces × 2 triangles per face = 12 facets total.
 * Facet layout:
 * - A[0][*]: front face (vertices 0,1,2,3)
 * - A[1][*]: back face  (vertices 4,7,6,5)
 * - A[2][*]: right face (vertices 0,3,7,4)
 * - A[3][*]: left face  (vertices 1,5,6,2)
 * - A[4][*]: top face   (vertices 0,4,5,1)
 * - A[5][*]: bottom face(vertices 3,2,6,7)
 *
 * The invRad, gamma, and counter fields are only meaningful for inverted cubes.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Cube3D"
 * @see README.md § "Developer Gotchas" (Gotcha #3 — counter is a scratch field)
 */
	struct Cube3D {
		double r;                    /**< Half-side length */
		Vector3D position;           /**< Center position */
		struct Vector3DList vertices; /**< 8 corner vertices */
		MatrixMesh mesh;             /**< 6×2 facet grid */
		double invRad;               /**< Inversion sphere radius (inverted cubes only) */
		Vector3D gamma;              /**< Inversion sphere center (inverted cubes only) */
		int counter;                 /**< SCRATCH — loop variable for updateInvCube3D() */
	};

	struct Cube3D initCube3D(double r, Vector3D position);
	void printCube3D(struct Cube3D cube);
	void renderCube3D(struct Cube3D cube, struct rotationMats U);
	void updatedCube3D(struct Cube3D cube, struct rotationMats U, Vector3D position);

/**
 * @brief Create a cube and apply spherical inversion to all 8 vertices.
 *
 * This is the key function for hyperbolic lattice construction.
 * Each cube in an inverted lattice has its vertices mapped through
 * inversion3D(v, invRad, gamma).
 *
 * @param r Half-side length
 * @param position Cube center (before inversion)
 * @param invRad Inversion sphere radius
 * @param gamma Inversion sphere center
 * @return Cube3D with all vertices inverted
 * @see Vector3D.c :: inversion3D() (the inversion math)
 * @see geometry.c :: initInvLattice3D() (calls this for every cube in the hyperbolic lattice)
 */
	struct Cube3D initInversive3D(double r, Vector3D position, double invRad, Vector3D gamma);

/**
 * @brief A 2D grid of Cube3D structs.
 * Used by CubicLattice3D.cubicSpace.
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "MatrixCube"
 */
	typedef struct _matrixCube_{
		int m, n;               /**< Grid dimensions */
		struct Cube3D **A;        /**< Row-major 2D array of cubes */
	} MatrixCube;

	MatrixCube creaMatrixCube(int m, int n);

/**
 * @brief A 3D grid of Cube3D structs.
 * Used by CubicLattice3D3.cubicSpace for the discrete sphere.
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "MatrixCube3"
 */
	typedef struct _matrixCube3_{
		int m, n, k;              /**< Grid dimensions */
		struct Cube3D ***A;         /**< 3D array of cubes */
	} MatrixCube3;

	MatrixCube3 creaMatrix3Cube(int m, int n, int k);

/**
 * @brief A 2D cubic lattice — used for the chess board checkerboard pattern.
 *
 * Contains a MatrixCube grid of size (2m × 2n). Each cell holds a Cube3D.
 * The checkerboard pattern is achieved by renderLattice() skipping cells
 * where (i%2 == 0 && j%2 == 0) || (i%2 != 0 && j%2 != 0).
 *
 * Fields i1, j1, k1 are SCRATCH loop variables — see Developer Gotchas #3.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "CubicLattice3D"
 * @see README.md § "Developer Gotchas" (Gotcha #3 — i1/j1/k1 are scratch fields)
 * @see geometry.c :: initCubicLattice3D() (constructor)
 * @see geometry.c :: renderLattice() (renders the checkerboard)
 */
	struct CubicLattice3D {
		MatrixCube cubicSpace;   /**< 2D grid of cubes */
		double r;                /**< Cube half-size */
		Vector3D position;       /**< Lattice origin */
		int mod;                 /**< Unused in rendering */
		int color;               /**< Unused in rendering */
		int sizeX;               /**< Grid width (2*m) */
		int sizeY;               /**< Grid height (2*n) */
		int sizeZ;               /**< Unused (2D lattice only) */
		int i1;                  /**< SCRATCH — loop counter for renderLattice() */
		int j1;                  /**< SCRATCH — loop counter for renderLattice() */
		int k1;                  /**< SCRATCH — unused in 2D lattice */
	};

/**
 * @brief Create a 2D checkerboard cubic lattice.
 *
 * Creates a grid of (2m × 2n) cubes spaced at 2*r intervals.
 *
 * @param r Cube half-size
 * @param mod Unused
 * @param color Unused
 * @param position Lattice center
 * @param m Half-grid width
 * @param n Half-grid height
 * @return Initialized lattice
 * @see Main.c :: display() (creates chess board with m=4, n=4)
 */
	struct CubicLattice3D initCubicLattice3D(double r, int mod, int color, Vector3D position, int m, int n);

/**
 * @brief Create a lattice of spherically-inverted cubes (hyperbolic space).
 *
 * Each cube is created via initInversive3D(), which applies spherical
 * inversion to all 8 vertices. This creates the distinctive curved-space
 * visualization seen in the hyperbolic view.
 *
 * @param r Cube half-size
 * @param mod Unused
 * @param color Unused
 * @param position Lattice center
 * @param m Half-grid width
 * @param n Half-grid height
 * @param invRad Inversion sphere radius (1.1 in Main.c)
 * @param gamma Inversion sphere center
 * @return Initialized inverted lattice
 * @see Main.c :: display() (creates 7 of these at different Z-depths)
 */
	struct CubicLattice3D initInvLattice3D(double r, int mod, int color, Vector3D position, int m, int n, double invRad, Vector3D gamma);

/**
 * @brief Render a 2D lattice with checkerboard pattern.
 * Skips cells where i%2 == j%2 (creates the alternating pattern).
 * @see Main.c :: display() (called for the chess board)
 */
	void renderLattice(struct CubicLattice3D lattice, struct rotationMats U);

/**
 * @brief Render an inverted lattice with animated position offsets.
 *
 * Updates each cube's position via updateInvCube3D() before rendering.
 * Skips the center cell (i != sizeX/2 && j != sizeY/2) to avoid
 * the singularity at the inversion sphere center.
 *
 * @param lattice Inverted lattice
 * @param U Rotation state
 * @param position Animation offset (animated in Main.c via zentrum)
 * @see Main.c :: display() (called 7 times for the hyperbolic view)
 */
	void renderInvLattice(struct CubicLattice3D lattice, struct rotationMats U, Vector3D position);

/**
 * @brief Render a 3D lattice filtered by a spherical shell.
 * @note Dead code — initCubicLattice3D3() is called in Main.c
 *       but renderLattice3() is never invoked.
 * @see README.md § "Call Graph & Dead Code"
 */
	void renderDiscreteSphere(struct CubicLattice3D lattice, struct rotationMats U);

/**
 * @brief A 3D cubic lattice for the discrete sphere visualization.
 *
 * Contains a MatrixCube3 (3D array) of cubes. The i1/j1/k1 fields
 * are scratch loop variables.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "CubicLattice3D3"
 */
	struct CubicLattice3D3 {
		MatrixCube3 cubicSpace;  /**< 3D grid of cubes */
		double r;                /**< Cube half-size */
		Vector3D position;       /**< Lattice center */
		int mod;                 /**< Filter modulus for renderLattice3() */
		int color;               /**< Unused */
		int sizeX, sizeY, sizeZ; /**< Grid dimensions */
		int i1, j1, k1;          /**< SCRATCH — loop counters */
	};

	struct Lattice3D {
		MatrixCube * cubicSpace;
		double r;
		Vector3D position;
		int mod;
		int color;
		int sizeX;
		int sizeY;
		int sizeZ;
		int i1;
		int j1;
		int k1;
	};

/**
 * @brief Create a 3D cubic lattice (discrete sphere).
 *
 * Creates (2m × 2n × 2k) cubes at spacing 2*R where R = 8/50 = 0.16.
 * Called once in Main.c with m=n=k=25 for a 50³ grid.
 *
 * @note The created lattice is never rendered — renderLattice3() is dead code.
 * @see README.md § "Call Graph & Dead Code"
 */
	struct CubicLattice3D3 initCubicLattice3D3(double r, int mod, int color, Vector3D position, int m, int n, int k);
	void renderLattice3(struct CubicLattice3D3 lattice, struct rotationMats U, int mod, double bound);

/**
 * @brief A flat rectangular box rendered under the cursor.
 *
 * Same 8-vertex/12-facet structure as Cube3D, but thin in Z (z ± 0.2*r).
 * Rendered in blue (mod=3) showing only the 4 side faces (not top/bottom),
 * creating an open-frame highlight effect.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "SelectorPiece"
 * @see geometry.c :: initSelectorPiece() (constructor)
 * @see geometry.c :: renderSelectorPiece() (renders 4 side faces)
 * @see Tablero.c :: drawSelector() (calls renderSelectorPiece)
 */
	struct SelectorPiece {
		double r;                    /**< Half-side length */
		Vector3D position;           /**< Center position */
		struct Vector3DList vertices; /**< 8 corner vertices */
		MatrixMesh mesh;             /**< 6×2 facet grid */
	};

	struct SelectorPiece initSelectorPiece(double r, Vector3D position);
	void renderSelectorPiece(struct SelectorPiece cube, Vector3D newPosition, struct rotationMats U);
	void updateSelectorPiece(struct SelectorPiece * selectorAux, Vector3D newPosition);

#ifdef __cplusplus
}
#endif

#endif
