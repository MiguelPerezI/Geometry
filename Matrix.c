/**
 * @file Matrix.c
 * @brief Implementation of matrix operations, 3D rotation system, and graph algorithms.
 *
 * This module provides:
 * - Dynamic 2D array allocation (MATRIZ for doubles, MatrixV for Vector3D)
 * - The rotation system used by the entire rendering pipeline:
 *   rotationMats bundles a Z-axis rotation matrix with pre-extracted column vectors
 *   so rot3D() can apply rotations via fast dot products instead of matrix multiplies.
 * - Graph algorithms: Dijkstra's shortest path (experimental, unused in active code)
 * - Utility functions: digit counting, matrix I/O
 *
 * Key architectural role: every vertex and normal passes through rot3D() before
 * rendering, making this module the central transformation layer between the
 * application state and the OpenGL draw calls.
 *
 * @see README.md § "File-by-File Explanation" → "Matrix.h / Matrix.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "Matrix.c"
 * @see README.md § "Architecture" (Matrix sits above Vector3D in the dependency graph)
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include "Matrix.h"
#include "list.h"
#include "Vector3D.h"

/** @brief Count the number of decimal digits in an integer. @see Matrix.h */
int digitCounter(int n) {
    int count = 0;
    if (n == 0) {return 1;}
    while (n != 0) {
          n /= 10;
          ++count;
    }

return count;
}

/** @brief Print n space characters to stdout. @see Matrix.h */
void space(int n) {
     int i;
     for (i = 0; i < n; i++)
         printf(" ");
}

/**
 * @brief Find the index of a value in a linked list.
 * @note Dead code — never called in active execution paths.
 * @see Matrix.h
 * @see README.md § "Call Graph & Dead Code"
 */
int Index(struct lista *pl, int vertex) {
  int i;
  int count = 0;
  struct lista *aux = pl;
  while (vertex != aux->a) {
    aux = aux->sig;
    count += 1;
  }
  return count;
}

/**
 * @brief Allocate an m×n matrix of doubles.
 *
 * Allocates m row pointers, then n doubles per row.
 * On allocation failure, frees any already-allocated rows before returning.
 *
 * @see Matrix.h
 * @see README.md § "Memory Allocation Map"
 */
MATRIZ creaEspacioMatriz(int m, int n)
{
  MATRIZ ret = {m:m, n:n, A:NULL};
  int i;

  ret.A = (double**) malloc (m * sizeof(double*));
  if (ret.A != NULL){
    for(i = 0; i < m; i++){
      ret.A[i] = (double *) malloc (n * sizeof(double));
      if (ret.A[i] == NULL){
        while(i > 0){
          free(ret.A[--i]);
          ret.A[i] = NULL;
        }
        break;
      }
    }
  }

  return ret;
}

/**
 * @brief Allocate an m×n matrix of Vector3D.
 *
 * Used for piece vertex rings (Peon.points) — each row is one concentric
 * ring of vertices at a specific height around the vertical axis.
 *
 * @see Matrix.h
 * @see README.md § "Memory Allocation Map"
 */
MatrixV creaEspacioMatrixV(int m, int n) {
  MatrixV ret = {
                  m : m,
                  n : n,
                  A : NULL
                };
  int i;
  ret.A = (Vector3D**) malloc (m * sizeof(Vector3D*));
  if (ret.A != NULL){
    for(i = 0; i < m; i++){
      ret.A[i] = (Vector3D *) malloc (n * sizeof(Vector3D));
      if (ret.A[i] == NULL){
        while(i > 0){
          free(ret.A[--i]);
          ret.A[i] = NULL;
        }
        break;
      }
    }
  }

  return ret;
}

/**
 * @brief Read matrix dimensions and entries from stdin.
 * @note Dead code — interactive console input, never called in graphics mode.
 * @see Matrix.h
 */
int leeMatriz(MATRIZ *mat)
{
  int m, n, i, j;

  if (mat == NULL) return -1; /*codigo de error*/
  printf("Digite numero de renglones m:");
  scanf("%d", &m);
  printf("Digite numero de columnas n:");
  scanf("%d", &n);
  *mat = creaEspacioMatriz(m, n);
  printf("digite las entradas de la matriz:\n");
  for(i = 0; i < m; i++)
    for (j = 0; j < n; j++){
      printf("[%2d, %2d]=", i, j);
      scanf("%lg", &(mat->A[i][j]));
    }

  return 0; /*codigo de terminacion exita*/
}

/**
 * @brief Print matrix to stdout.
 *
 * @note Prints TRANSPOSED — outer loop iterates over columns (j), inner over rows (i).
 *       This means a 3×3 matrix appears flipped on screen vs. its memory layout.
 * @see Matrix.h
 * @see README.md § "Developer Gotchas" (Gotcha #12)
 */
int escMatriz(MATRIZ mat)
{
  int i, j;

  for (j = 0; j < mat.n; j++){
    printf("\n");
    for (i = 0; i < mat.m; i++){
      printf("%6lg ", mat.A[i][j]);
    }
    printf("\n");
  }
  printf("\n");

  return 0;
}

/**
 * @brief Free a MATRIZ and all its row arrays.
 *
 * This function is correctly implemented — it frees each row, then the row-pointer array,
 * and zeroes out dimensions. However, it is NEVER CALLED by any active code path.
 * All MATRIZ allocations in the project therefore leak.
 *
 * @see Matrix.h
 * @see README.md § "Memory Allocation Map"
 * @see README.md § "Developer Gotchas" (free exists but is unused)
 */
int liberaEspacioMatriz(MATRIZ * mat)
{
  int i;

  for (i=0; i<mat->m; i++){
    free(mat->A[i]);
    mat->A[i]=NULL;
  }
  free(mat->A);
  mat->A=NULL;
  mat->m = mat->n = 0;

  return 0;
}

/**
 * @brief Create an n×n zero-initialized matrix.
 *
 * The Table1 parameter is passed by value and immediately overwritten —
 * its input value is ignored. It exists purely as an output holder.
 *
 * @see Matrix.h
 * @see README.md § "Memory Allocation Map" (calls creaEspacioMatriz, leaks)
 */
MATRIZ tableZeroReal(MATRIZ Table1, int n) {
      int i;
      int j;

      Table1 = creaEspacioMatriz(n, n);
               for (i = 0; i < n; i++)
                   for (j = 0; j < n; j++)
                       Table1.A[i][j] = 0;
      return Table1;
}

/**
 * @brief Initialize a rotationMats struct for Z-axis rotation.
 *
 * Creates the 3×3 rotation matrix:
 *   [cos(θ)  -sin(θ)  0]
 *   [sin(θ)   cos(θ)  0]
 *   [  0        0     1]
 *
 * And extracts the three column vectors (aX, aY, aZ) for fast dot-product
 * rotation in rot3D(). The scratch field U.aux is initialized to (0,0,0).
 *
 * @see Matrix.h
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "rotationMats"
 * @see Main.c (called for U, V, W rotation instances)
 */
struct rotationMats initRotation(double theta) {

  struct rotationMats U = {theta : theta};

  MATRIZ mat;
  mat = tableZeroReal(mat, 3);
  mat.A[0][0] = cos(theta);  mat.A[0][1] =-sin(theta); mat.A[0][2] = 0;
  mat.A[1][0] = sin(theta);  mat.A[1][1] = cos(theta); mat.A[1][2] = 0;
  mat.A[2][0] = 0;           mat.A[2][1] = 0;          mat.A[2][2] = 1;

  U.aX = initVector3D(mat.A[0][0], mat.A[1][0], mat.A[2][0]);
  U.aY = initVector3D(mat.A[0][1], mat.A[1][1], mat.A[2][1]);
  U.aZ = initVector3D(mat.A[0][2], mat.A[1][2], mat.A[2][2]);

  U.aux = initVector3D(0, 0, 0);

  U.rotZ = mat;

  return U;
}

/**
 * @brief Update an existing rotationMats to a new angle.
 *
 * Recomputes the rotZ matrix entries and their column vector extracts (aX, aY, aZ).
 * Called every frame from TimerFunction() to animate the scene rotation.
 *
 * @see Matrix.h
 * @see Main.c :: TimerFunction() (calls this every 20ms)
 */
void updateRotation(struct rotationMats * U, double theta) {
  U->theta = theta;

  U->rotZ.A[0][0] = cos(theta);  U->rotZ.A[0][1] =-sin(theta); U->rotZ.A[0][2] = 0;
  U->rotZ.A[1][0] = sin(theta);  U->rotZ.A[1][1] = cos(theta); U->rotZ.A[1][2] = 0;
  U->rotZ.A[2][0] = 0;           U->rotZ.A[2][1] = 0;          U->rotZ.A[2][2] = 1;

  U->aX.x = cos(theta); U->aX.y =-sin(theta); U->aX.z = 0;
  U->aY.x = sin(theta); U->aY.y = cos(theta); U->aY.z = 0;
  U->aZ.x =          0; U->aZ.y =          0; U->aZ.z = 1;
}

/**
 * @brief Multiply a 3×3 matrix by a Vector3D.
 *
 * Treats matrix columns as basis vectors: extracts each column into a vector,
 * scales it by the corresponding component of v, then sums the results.
 * Used for applying rotations to vertices.
 *
 * @see Matrix.h
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index"
 */
Vector3D matMult3D(MATRIZ mat, Vector3D  v) {
  Vector3D v0 = initVector3D(mat.A[0][0], mat.A[1][0], mat.A[2][0]);
  Vector3D v1 = initVector3D(mat.A[0][1], mat.A[1][1], mat.A[2][1]);
  Vector3D v2 = initVector3D(mat.A[0][2], mat.A[1][2], mat.A[2][2]);

  v0 = scale(v.x, v0);
  v1 = scale(v.y, v1);
  v2 = scale(v.z, v2);

  Vector3D ret = add(v0, v1);
  ret = add(ret, v2);
  return ret;
}

/**
 * @brief Apply Z-axis rotation to a vector using pre-extracted column vectors.
 *
 * This is the single most critical transformation function in the rendering pipeline.
 * Instead of a full matrix-vector multiply, it computes three dot products:
 *   U->aux.x = v · U->aX
 *   U->aux.y = v · U->aY
 *   U->aux.z = v · U->aZ
 *
 * The result is stored in U->aux — the caller must read it from U->aux on return.
 * Every vertex and normal in the scene passes through this function before glVertex3f.
 *
 * @see Matrix.h
 * @see README.md § "Architecture" → "Render Loop"
 * @see geometry.c :: renderFacet() (primary caller — rotates vertices and normals)
 */
void rot3D(struct rotationMats * U, Vector3D v) {

  U->aux.x = (v.x * U->aX.x) + (v.y * U->aX.y) + (v.z * U->aX.z);
  U->aux.y = (v.x * U->aY.x) + (v.y * U->aY.y) + (v.z * U->aY.z);
  U->aux.z = (v.x * U->aZ.x) + (v.y * U->aZ.y) + (v.z * U->aZ.z);

}

/**
 * @brief Create an n×n weighted adjacency matrix initialized to zero.
 * @note Dead code — no caller in active execution paths.
 * @see Matrix.h
 * @see README.md § "Call Graph & Dead Code"
 */
MATRIZ AdjMatrixWeights(int n) {
  MATRIZ B;
  B = tableZeroReal(B, n);
  return B;
}

/**
 * @brief Add a weighted undirected edge to an adjacency matrix.
 * @note Dead code — experimental graph feature, never used.
 * @see Matrix.h
 */
void addEdgeWW(MATRIZ mat, int m, int n, double weight) {
  if (m == n) {
    mat.A[m][n] = 0;
  } else {
    mat.A[m][n] = weight;
    mat.A[n][m] = weight;
  }

}

/**
 * @brief Find all neighbors of vertex s in an adjacency graph.
 * @note Only called by dijkstraW() — both are dead code.
 * @see Matrix.h
 */
struct lista* vecindadR(MATRIZ mat, struct lista *pl, int s) {
  struct lista *connection = creaEL(1313130013);
  int u = lengthSub(pl);
  int i;
  for (i = 0; i < u; i++) {
    int ii = getSmallLista(pl, i);
    if (mat.A[ii][s] != 0.0) {
      struct lista *aux = creaEL(ii);
      aux->sig = connection;
      connection = aux;
    }
  }

  connection = removeSub(connection, 1313130013);

  return connection;
}

/**
 * @brief Dijkstra's shortest path algorithm on a weighted adjacency matrix.
 *
 * Finds the shortest path from vertex s to vertex f, printing each vertex
 * along the path to stdout. Uses a priority queue implemented as a linked list
 * with linear-scan minimum extraction (O(V²) overall).
 *
 * @param mat Weighted adjacency matrix
 * @param s Source vertex index
 * @param f Target vertex index
 * @note Dead code — experimental graph algorithm, never used in chess/graphics.
 * @see Matrix.h
 * @see README.md § "Call Graph & Dead Code"
 */
void dijkstraW(MATRIZ mat, int s, int f) {
  double dist[mat.n];
  int prev[mat.n];

  prev[s] = -1;

  int i;
  for (i = 0; i < mat.n; i++) {
    dist[i] = 1000000000;
  }

  dist[s] = 0;

  struct lista *Q = creaEL(mat.n - 1);
  for (i = mat.n - 2; i >= 0; i--) {
    struct lista *aux = creaEL(i);
    aux->sig = Q;
    Q = aux;
  }

  struct lista *A = Q;

int bound = 0;
  while (Q != NULL) {

    double recordd = 1000010007;
    int winner;
    for (i = 0; i < lengthSub(Q); i++) {
      int ii = getSmallLista(Q, i);
      if (dist[ii] < recordd) {
        recordd = dist[ii];
      }
    }

    for (i = 0; i < lengthSub(Q); i++) {
      int ii = getSmallLista(Q, i);
      if (dist[ii] == recordd){
        winner = ii;
      }
    }

    int v = winner;
    Q = removeSub(Q, v);

    struct lista *ball = vecindadR(mat, Q, v);
    ball = removeSub(ball, v);

    for (i = 0; i < lengthSub(ball); i++) {

      int ii = getSmallLista(ball, i);
      double alt = dist[v] + mat.A[v][ii];

        if (alt < dist[ii]) {
          dist[ii] = alt;
          prev[ii] = v;
        }
    }

    bound += 1;
  }

  struct lista *shortesPath = creaEL(f);
  int w = prev[f];
  struct lista *AUX1 = creaEL(w);
    AUX1->sig = shortesPath;
    shortesPath = AUX1;
  while (w != -1) {
    w = prev[w];
    if (w != -1) {
      struct lista *AUX = creaEL(w);
      AUX->sig = shortesPath;
      shortesPath = AUX;
    }

  }

  removeSub(shortesPath, -1);
  int k;
  struct lista *auxPath = shortesPath;
  for (k = 0; k < lengthSub(shortesPath); k++) {
    printf("%d - ", getSmallLista(shortesPath, k));
  }

}// end of dijlstra