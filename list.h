/**
 * @file list.h
 * @brief Singly-linked list of integers with sorting and search algorithms.
 *
 * Provides a general-purpose linked list (struct lista) with CRUD operations,
 * three sorting algorithms (insertion, heap, merge), binary search, and
 * various access utilities. Used primarily by the graph algorithms in Matrix.c
 * (Dijkstra's shortest path and its helpers).
 *
 * Note the split API: some functions take `struct lista **pl` (double pointer,
 * can modify the head), others take `struct lista *pl` (single pointer, read-only
 * or return a new list). The "Small" variants (getSmallLista, replaceIntoSmallLista,
 * lengthSub) are the single-pointer versions.
 *
 * @see README.md § "File-by-File Explanation" → "list.h / list.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "list.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "lista"
 * @see README.md § "Call Graph & Dead Code" (most sorting functions are never called)
 */

#ifndef _LISTA_
#define _LISTA_

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief A singly-linked list node holding an integer.
 *
 * Used by dijkstraW() for vertex queues and shortest-path reconstruction.
 * Multiple sorting algorithms operate on this structure, though most are dead code.
 *
 * @see README.md § "Developer Quick-Reference Dictionary" → "Complete Struct Reference" → "lista"
 */
struct lista {
	int a;               /**< Payload integer */
	struct lista *sig;   /**< Next node pointer (NULL = end of list) */
};

/**
 * @brief Allocate and return a new list node.
 * @param x Integer value for the node
 * @return Heap-allocated node, or NULL on failure.
 * @warning Leaks — nothing ever frees list nodes.
 * @see README.md § "Memory Allocation Map"
 */
struct lista* creaEL(int x);

/**
 * @brief Print list contents to stdout with index numbers.
 */
void impLista(struct lista *pl);

/**
 * @brief Push a value onto the front of the list (modifies head).
 * @param pl Double pointer to list head
 * @param x Value to push
 * @return 0 on success, -1 on malloc failure.
 */
int push(struct lista **pl, int x);

/**
 * @brief Swap elements at positions x and x+1.
 *
 * Complex implementation — reconstructs the list around the swapped pair.
 * Used by insertionSort().
 */
int swap(struct lista **pl, int x);

/**
 * @brief Reverse the list in place.
 * @note Dead code — no caller in active paths.
 */
int flipLista(struct lista **pl);

/**
 * @brief Count elements in list (double-pointer variant).
 */
int lengthLista(struct lista **pl);

/**
 * @brief Get value of last element.
 */
int lastLista(struct lista **pl);

/**
 * @brief Get value of first element.
 */
int firstLista(struct lista **pl);

/**
 * @brief Binary search in a sorted list.
 * @param clave Search key
 * @return Index of clave, or -1 if not found.
 * @note Dead code — no caller in active paths.
 */
int binarySearch(struct lista **pl, int clave);

/**
 * @brief Get element at index i (double-pointer variant).
 */
int getLista(struct lista **pl, int i);

/**
 * @brief Insertion sort — O(n²) stable sort.
 * @note Dead code — no caller in active execution paths.
 * @see README.md § "Call Graph & Dead Code"
 */
void insertionSort(struct lista **pl);

/**
 * @brief Heapify a subtree rooted at node i (helper for heapSort).
 */
void heapify(struct lista **pl, int n, int i);

/**
 * @brief Replace element at index i with value x (double-pointer variant).
 */
int replaceIntoLista(struct lista **pl, int i, int x);

/**
 * @brief Heapsort — O(n log n) comparison sort.
 * @note Dead code — no caller.
 */
void heapSort(struct lista **pl);

/**
 * @brief Return a new list without the first occurrence of x (single-pointer variant).
 *
 * Does NOT modify the original list — allocates a new one.
 * Uses a two-pass copy: items before the removed element, then items after.
 *
 * @warning Allocates new list nodes (leaks).
 */
struct lista* removeSub(struct lista *pl, int x);

/**
 * @brief Merge step for merge sort.
 */
int merge(struct lista **pl, int l, int m, int r);

/**
 * @brief Extract sublist [low, high] (helper for merge).
 */
struct lista* cut(struct lista **pl, int m, int n);

/**
 * @brief Get element at index i (single-pointer variant).
 *
 * Safer than getLista() for read-only access — doesn't risk
 * accidentally modifying the head pointer.
 *
 * @return Element value, or -0205 for out-of-bounds.
 */
int getSmallLista(struct lista *pl, int i);

/**
 * @brief Replace element at index i (single-pointer variant).
 */
int replaceIntoSmallLista(struct lista *pl, int i, int x);

/**
 * @brief Merge sort — O(n log n) stable sort.
 * @note Dead code — no caller.
 */
void mergeSort(struct lista **pl, int l, int r);

/**
 * @brief Count elements (single-pointer variant).
 *
 * Preferred over lengthLista() for read-only counting —
 * doesn't risk modifying the head pointer.
 */
int lengthSub(struct lista *pl);


#ifdef __cplusplus
}
#endif

#endif
