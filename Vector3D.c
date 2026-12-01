/**
 * @file Vector3D.c
 * @brief Implementation of the 3D vector math library.
 *
 * This is the foundational math layer. Every other module depends on these
 * vector operations for 3D positions, normals, rotations, and spherical inversion.
 *
 * Key operations:
 * - Arithmetic: add, sub, scale (by-value and in-place variants)
 * - Products: dot (scalar), cruz (cross) — used for normal computation
 * - Utilities: norma (magnitude), unit (normalize), distance
 * - Spherical inversion: inversion3D (by-value, correct), updateInversion3D (in-place, BUGGY)
 *
 * @warning updateSub() has a bug — it adds instead of subtracts (line 72).
 *          This affects updateInversion3D() which calls it.
 *
 * @see README.md § "File-by-File Explanation" → "Vector3D.h / Vector3D.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "Vector3D.c"
 * @see README.md § "Bad Practices & Issues" → Bug #1 (updateSub)
 * @see README.md § "Developer Gotchas" → Gotcha #1
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include "Vector3D.h"

/** @brief Create and return a Vector3D by value. @see Vector3D.h */
Vector3D initVector3D(double x, double y, double z) {

	Vector3D ret;

		ret.x = x;
		ret.y = y;
		ret.z = z;

	return ret;
}

/** @brief Create a const Vector3D. @note Dead code. @see Vector3D.h */
const Vector3D startVector3D(const double x, const double y, const double z) {

	Vector3D ret;

		ret.x = x;
		ret.y = y;
		ret.z = z;

	return ret;
}

/** @brief Copy vector w into v. @see Vector3D.h */
void updateVector3D(Vector3D * v, Vector3D w) {
	v->x = w.x;
	v->y = w.y;
	v->z = w.z;
}

/** @brief Set v from three doubles. @see Vector3D.h */
void updateVector3D1(Vector3D * v, double a, double b, double c) {
	v->x = a;
	v->y = b;
	v->z = c;
}

/** @brief Print vector to stdout. @see Vector3D.h */
void writeVector3D(Vector3D v) {
	printf("(%lg, %lg, %lg)", v.x, v.y, v.z);
}

/** @brief Euclidean magnitude. @see Vector3D.h */
double norma(Vector3D v) {
	return sqrt((v.x * v.x) + (v.y * v.y) + (v.z * v.z));
}

/** @brief Vector addition (returns new). @see Vector3D.h */
Vector3D add(Vector3D a, Vector3D b) {
	Vector3D ret;
	ret.x = a.x + b.x;
	ret.y = a.y + b.y;
	ret.z = a.z + b.z;
	return ret;
}

/** @brief In-place addition: a += b. @see Vector3D.h */
void updateAdd(Vector3D * a, Vector3D b) {
	a->x = a->x + b.x;
	a->y = a->y + b.y;
	a->z = a->z + b.z;
}

/** @brief Vector subtraction (returns new). @see Vector3D.h */
Vector3D sub(Vector3D a, Vector3D b) {
	Vector3D ret;
	ret.x = a.x - b.x;
	ret.y = a.y - b.y;
	ret.z = a.z - b.z;
	return ret;
}

/**
 * @brief In-place subtraction: a -= b.
 *
 * @warning **BUG** — The body uses `+` instead of `-`.
 * This function ADDS instead of subtracts.
 * Used by updateInversion3D(), causing incorrect spherical inversion.
 *
 * @see README.md § "Bad Practices & Issues" → Bug #1
 * @see README.md § "Developer Gotchas" → Gotcha #1
 */
void updateSub(Vector3D * a, Vector3D b) {
	a->x = a->x + b.x;  // BUG: should be a->x - b.x
	a->y = a->y + b.y;  // BUG: should be a->y - b.y
	a->z = a->z + b.z;  // BUG: should be a->z - b.z
}

/** @brief Scalar multiplication (returns new). @see Vector3D.h */
Vector3D scale(double a, Vector3D v) {
	Vector3D ret;
	ret.x = a * v.x;
	ret.y = a * v.y;
	ret.z = a * v.z;
	return ret;
}

/** @brief In-place scalar multiplication: v *= a. @see Vector3D.h */
void updateScale(double a, Vector3D * v) {
	v->x = a * v->x;
	v->y = a * v->y;
	v->z = a * v->z;
}

/**
 * @brief Cross product: a × b.
 *
 * Used extensively for computing facet normals:
 *   normal = unit(cross(b - a, c - a))
 *
 * @see geometry.c :: facet() (primary consumer)
 * @see Vector3D.h
 */
Vector3D cruz(Vector3D a, Vector3D b) {
	return initVector3D(( a.y * b.z) - ( a.z * b.y),
						(-a.x * b.z) + ( a.z * b.x),
						( a.x * b.y) - ( a.y * b.x));
}

/** @brief Dot product: a · b. @see Vector3D.h */
double dot(Vector3D a, Vector3D b) {
	return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

/** @brief Euclidean distance between two points. @see Vector3D.h */
double distance(Vector3D a, Vector3D b) {
	Vector3D resta = sub(a, b);
	return norma(resta);
}

/**
 * @brief Approximate vector equality with per-component epsilon.
 * @note Uses ε = 1e-11 per component. Would be more efficient as a squared-distance check.
 * @see Vector3D.h
 */
bool equalVector(Vector3D a, Vector3D b) {
	double epsilon = 0.00000000001;
	bool T;

	double d1 = sqrt(sub(a, b).x * sub(a, b).x);
	double d2 = sqrt(sub(a, b).y * sub(a, b).y);
	double d3 = sqrt(sub(a, b).z * sub(a, b).z);

	if (d1 < epsilon && d2 < epsilon && d3 < epsilon)
		T = true;
	else
		T = false;

	return T;
}

/** @brief Normalize vector (returns new). @see Vector3D.h */
Vector3D unit(Vector3D a) {
	double d = norma(a);
	Vector3D ret = scale(1/d, a);
	return ret;
}

/** @brief In-place normalization. @see Vector3D.h */
void updateUnit(Vector3D * a) {
	updateScale(1/sqrt((a->x * a->x) + (a->y * a->y) + (a->z * a->z)), a);
}

/** @brief Proximity check: is x within epsilon of centro? @see Vector3D.h */
bool vencidad(Vector3D x, Vector3D centro, double epsilon) {
	if (distance(x, centro) < epsilon)
		return true;
	else
		return false;
}

/**
 * @brief Spherical inversion (returns new vector).
 *
 * Maps point p through a sphere of radius r centered at gamma.
 * Formula: p' = gamma + (r² / d) * unit(p - gamma)
 * Points on the sphere surface (d ≈ r) are returned unchanged.
 *
 * This is the mathematical core of the hyperbolic lattice visualization.
 *
 * @see Vector3D.h
 * @see geometry.c :: initInversive3D() (uses this to build inverted cubes)
 * @see README.md § "File-by-File Explanation" → "Vector3D.h / Vector3D.c"
 */
Vector3D inversion3D(Vector3D p, double r, Vector3D gamma) {
	double d = distance(p, gamma);
	double check = sqrt((d - r) * (d - r));
	if (check < 0.0000001) {return p;}
	else {
		double dd = (r * r)/d;
		Vector3D u = unit(sub(p, gamma));
		u = scale(dd, u);
		u = add(u, gamma);

		return u;
	}
}

/**
 * @brief In-place spherical inversion.
 *
 * @warning Uses updateSub() which has the add/subtract bug.
 * The by-value inversion3D() is correct; this variant may produce wrong results.
 *
 * @see Vector3D.h
 * @see README.md § "Developer Gotchas" → Gotcha #1
 */
void updateInversion3D(Vector3D * p, double r, Vector3D gamma) {
	double d = sqrt(((p->x - gamma.x) * (p->x - gamma.x)) + ((p->y - gamma.y) * (p->y - gamma.y)) + ((p->z - gamma.z) * (p->z - gamma.z)));
	double check = sqrt((d - r) * (d - r));
	if (check < 0.0000001) {;}
	else {
		double dd = (r * r)/d;
		updateSub(p, gamma);    // BUG: updateSub adds, so this computes p + gamma instead of p - gamma
		updateUnit(p);
		updateScale(dd, p);
		updateAdd(p, gamma);
	}
}
