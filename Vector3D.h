/**
 * @file Vector3D.h
 * @brief 3D vector math library — the foundational layer of the Geometry project.
 *
 * Provides Vector3D creation, arithmetic (add/sub/scale), products (dot/cross),
 * normalization, distance, equality checks, and spherical inversion.
 *
 * This file is #included by every other module in the project.
 * All rendering and physics calculations depend on the operations defined here.
 *
 * @see README.md § "File-by-File Explanation" → "Vector3D.h / Vector3D.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "Vector3D.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Vector3D"
 * @see README.md § "Architecture" (Vector3D is the bottom layer of the dependency graph)
 */

#include <stdbool.h>

#ifndef _VECTOR3D_
#define _VECTOR3D_

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief A 3D vector with double-precision components.
 *
 * Used pervasively: vertex positions, normals, rotation axes, piece positions,
 * lattice coordinates, and as scratch variables throughout the rendering pipeline.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "Vector3D"
 */
typedef struct _Vector3D_{
	double x;  /**< X component */
	double y;  /**< Y component */
	double z;  /**< Z component */
}Vector3D;

/**
 * @brief Create and return a Vector3D by value.
 * @param x X component
 * @param y Y component
 * @param z Z component
 * @return A new Vector3D with the given components.
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "Vector3D.c"
 */
Vector3D initVector3D(double x, double y, double z);

/**
 * @brief Create a const Vector3D (identical to initVector3D but returns const).
 * @note Dead code — never called in the active execution paths.
 * @see README.md § "Call Graph & Dead Code" (listed as dead code)
 */
const Vector3D startVector3D(const double x, const double y, const double z);

/**
 * @brief Copy vector w into vector v (in-place update).
 * @param v Destination pointer
 * @param w Source vector
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index"
 */
void updateVector3D(Vector3D * v, Vector3D w);

/**
 * @brief Set vector v components from three doubles (in-place).
 * @param v Destination pointer
 * @param a New X value
 * @param b New Y value
 * @param c New Z value
 */
void updateVector3D1(Vector3D * v, double , double , double);

/**
 * @brief Print vector to stdout as "(x, y, z)".
 */
void writeVector3D(Vector3D v);

/**
 * @brief Compute the Euclidean magnitude (norm) of a vector.
 * @param v Input vector
 * @return sqrt(x² + y² + z²)
 */
double norma(Vector3D v);

/**
 * @brief Vector addition: returns a + b (new vector).
 * @return A new Vector3D = a + b
 */
Vector3D add(Vector3D a, Vector3D b);

/**
 * @brief In-place vector addition: a = a + b.
 */
void updateAdd(Vector3D * a, Vector3D b);

/**
 * @brief Vector subtraction: returns a - b (new vector).
 * @return A new Vector3D = a - b
 */
Vector3D sub(Vector3D a, Vector3D b);

/**
 * @brief In-place vector subtraction: a = a - b.
 *
 * @warning **BUG** — This function actually ADDS instead of subtracts.
 * The body is `a->x += b.x` instead of `a->x -= b.x`.
 * Used by updateInversion3D(), causing incorrect spherical inversion.
 * Prefer the by-value sub() function instead.
 *
 * @see README.md § "Developer Gotchas" (Gotcha #1)
 * @see README.md § "Bad Practices & Issues" → Bug #1 (Vector3D.c:72-74)
 * @see README.md § "Issue Severity Ratings" (Bug — High)
 */
void updateSub(Vector3D * a, Vector3D b);

/**
 * @brief Scalar multiplication: returns a * v (new vector).
 * @return A new Vector3D = a * v
 */
Vector3D scale(double a, Vector3D v);

/**
 * @brief In-place scalar multiplication: v = a * v.
 */
void updateScale(double a, Vector3D * v);

/**
 * @brief Cross product: returns a × b.
 *
 * Used extensively for computing facet normals in the geometry engine.
 * Normal computation formula: normal = unit(cross(b - a, c - a)).
 *
 * @return A new Vector3D = a × b
 * @see README.md § "File-by-File Explanation" → "geometry.h / geometry.c" (facet normal computation)
 */
Vector3D cruz(Vector3D a, Vector3D b);

/**
 * @brief Normalize vector: returns unit vector in direction of a.
 * @return A new Vector3D with magnitude 1.
 */
Vector3D unit(Vector3D a);

/**
 * @brief In-place normalization: a = a / |a|.
 */
void updateUnit(Vector3D * a);

/**
 * @brief Dot product: returns a · b.
 * @return Scalar value.
 */
double dot(Vector3D a, Vector3D b);

/**
 * @brief Euclidean distance between two points.
 * @return |a - b|
 */
double distance(Vector3D a, Vector3D b);

/**
 * @brief Neighborhood check: is x within epsilon of centro?
 * @param x Point to test
 * @param centro Center point
 * @param epsilon Distance threshold
 * @return true if distance(x, centro) < epsilon
 */
bool vencidad(Vector3D x, Vector3D centro, double epsilon);

/**
 * @brief Approximate vector equality check.
 * @param a First vector
 * @param b Second vector
 * @return true if all components differ by less than 1e-11.
 *
 * @note Uses ε = 0.00000000001 per component.
 * More efficient approach: compare squared distance to ε².
 */
bool equalVector(Vector3D a, Vector3D b);

/**
 * @brief Spherical inversion: maps point p through a sphere of radius r centered at gamma.
 *
 * This is the mathematical core of the hyperbolic lattice visualization.
 * Formula: p' = gamma + (r² / d) * unit(p - gamma), where d = |p - gamma|.
 * Points on the sphere (d ≈ r) are returned unchanged.
 *
 * @param p Point to invert
 * @param r Inversion sphere radius
 * @param gamma Inversion sphere center
 * @return The inverted point (new vector).
 * @see README.md § "File-by-File Explanation" → "Vector3D.h / Vector3D.c" (spherical inversion)
 * @see geometry.c :: initInversive3D() (uses this to build hyperbolic lattices)
 */
Vector3D inversion3D(Vector3D p, double r, Vector3D gamma);

/**
 * @brief In-place spherical inversion.
 *
 * @warning Uses updateSub() which has the add/subtract bug.
 * The by-value inversion3D() is correct; this in-place variant may produce wrong results.
 *
 * @see README.md § "Developer Gotchas" (Gotcha #1 — updateSub bug affects this function)
 */
void updateInversion3D(Vector3D * p, double r, Vector3D gamma);

#ifdef __cplusplus
}
#endif

#endif
