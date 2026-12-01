/**
 * @file list.c
 * @brief Implementation of singly-linked list with sorting and search algorithms.
 *
 * Provides a general-purpose singly-linked list of integers with CREATE, READ,
 * UPDATE, DELETE operations, three sorting algorithms (insertion, heap, merge),
 * binary search, and various access and utility functions.
 *
 * Split API design: some functions use double pointers (`struct lista **pl`)
 * to modify the head, others use single pointers (`struct lista *pl`) for
 * read-only access or to return new lists. The "Small" variants (getSmallLista,
 * replaceIntoSmallLista, lengthSub) are the single-pointer versions.
 *
 * In the active code paths, only creaEL(), removeSub(), getSmallLista(), and
 * lengthSub() are actually used — all sorting and search functions are dead code.
 *
 * @see README.md § "File-by-File Explanation" → "list.h / list.c"
 * @see README.md § "Developer Quick-Reference Dictionary" → "Function Index" → "list.c"
 * @see README.md § "Call Graph & Dead Code" (most sorting functions are unused)
 */

#include <stdio.h>
#include <stdlib.h>
#include "list.h"

/** @brief Print list contents to stdout with index numbers. @see list.h */
void impLista(struct lista *pl) {
	struct lista *laux = pl;
	int count = 0;
	while (laux != NULL) {
		printf ("%d.)    %d\n", count, laux->a);
		laux = laux->sig;
		count += 1;
	}
	printf("\n");
}

/**
 * @brief Get element at index i (single-pointer variant).
 *
 * Traverses the list from head to index i. Returns -0205 for out-of-bounds.
 * This is the preferred read-only accessor — used by dijkstraW() and
 * its helpers for vertex queue operations.
 *
 * @see list.h
 */
int getSmallLista(struct lista *pl, int i) {

		if (i != 0 && i < lengthSub(pl)) {
			struct lista *laux = pl;
			int count = 0;
			while (count < i) {
				laux = laux->sig;
				count += 1;
			}
			return laux->a;
		} else {
			if (i == 0)
				return pl->a;
			else {
				return -0205;
			}
		}
}

/**
 * @brief Count elements in list (single-pointer variant).
 *
 * Preferred over lengthLista() for read-only counting — does not
 * risk accidentally modifying the head pointer.
 *
 * @see list.h
 */
int lengthSub(struct lista *pl) {
	int count;
	if (pl == NULL)
		count = 0;
	else {
		count = 0;
		while (pl != NULL) {
			pl = pl->sig;
			count += 1;
		}
	}
	return count;
}

/**
 * @brief Return a new list without the first occurrence of x.
 *
 * Does NOT modify the original list — allocates a new one via creaEL().
 * Uses a two-pass approach: copies elements before the removed item,
 * then copies elements after it. Used by dijkstraW() and vecindadR()
 * to manage the vertex priority queue.
 *
 * @param pl List head (read-only)
 * @param x Value to remove
 * @return New list without first occurrence of x
 * @see list.h
 * @see README.md § "Memory Allocation Map" (allocates new nodes, leaks)
 */
struct lista* removeSub(struct lista *pl, int x) {
	if (pl == NULL){
		//printf("\n\nYour list is empty.\n\n");
			return NULL;
	} else {



		struct lista *K = pl;
		if (K->a == x) {
			return K->sig;
		}
		else {
			struct lista *aux = creaEL(K->a);
			int u = lengthSub(K->sig);
			int i;
			for (i = 0; i < u; i++) {
				K = K->sig;
				if (K->a != x) {
					//////////begin pushing
					struct lista *AUX0 = creaEL(K->a);
					AUX0->sig = aux;
					aux = AUX0;
					/////////end pushing
					AUX0 = NULL;
				}
			}

			struct lista *ret = creaEL(aux->a);
			u = lengthSub(aux->sig);
			K = aux;

			for (i = 0; i < u; i++) {
				K = K->sig;
				if (K->a != x) {
					//////////begin pushing
					struct lista *AUX0 = creaEL(K->a);
					AUX0->sig = ret;
					ret = AUX0;
					/////////end pushing
					AUX0 = NULL;
				}
			}

			return ret;
		}



	}//end first else
}//end of removeSubLista

/**
 * @brief Replace element at index i (single-pointer variant).
 *
 * Reconstructs the list around the modified element. Used by
 * merge sort's merge step.
 *
 * @see list.h
 */
int replaceIntoSmallLista(struct lista *pl, int i, int x) {
	if (pl == NULL){
		printf("\n\nYour list is empty.\n\n");
			return -1;
	} else {

		if (i != 0) {
			struct lista *K = pl;
			struct lista *auxiliar = creaEL(K->a);

			int count;
			for (count = 0; count < i; count++) {
				K = K->sig;
				//////////begin pushing
				struct lista *AUX0 = creaEL(K->a);
				if (AUX0 == NULL)
					return -1;
				AUX0->sig = auxiliar;
				auxiliar = AUX0;
				/////////end pushing
				AUX0 = NULL;
			}
			auxiliar = auxiliar->sig;
			K->a = x;

			for (count = 0; count < i; count++) {
				struct lista *AUX0 = creaEL(auxiliar->a);
				if (AUX0 == NULL)
					return -1;
				AUX0->sig = K;
				K = AUX0;
				auxiliar = auxiliar->sig;
				AUX0 = NULL;
			}
			pl = K;
		} else {
			pl->a = x;
		}

	}//end first else
}

/**
 * @brief Allocate and return a new list node.
 *
 * The only allocation function for list nodes. Called by all list
 * construction operations. Nothing ever calls free() on these nodes —
 * all list allocations leak.
 *
 * @param x Integer value for the node
 * @return Heap-allocated node, or NULL on malloc failure
 * @see list.h
 * @see README.md § "Memory Allocation Map"
 */
struct lista* creaEL(int x) {
	struct lista *ret;
	ret = (struct lista*)malloc(sizeof(struct lista));
	if (ret != NULL) {
		ret->a = x;
		ret->sig = NULL;
	}

	return ret;
}

/**
 * @brief Push a value onto the front of the list (double-pointer variant).
 *
 * Modifies the head pointer. Handles the empty-list case by creating
 * the first node directly.
 *
 * @see list.h
 */
int push(struct lista **pl, int x){
	struct lista *pel;

	if (*pl == NULL){
		pel = creaEL(x);
		if (pel == NULL)
			return -1;
		*pl = pel;
		return 0;
	}
	else {

		struct lista *AUX = creaEL(x);
		if (AUX == NULL)
			return -1;
		AUX->sig = *pl;

		*pl = AUX;
	}

	return 0;
}

/**
 * @brief Replace element at index i with value x (double-pointer variant).
 *
 * Reconstructs the list around the modified element. Used by heapSort(),
 * merge(), and insertionSort().
 *
 * @see list.h
 */
int replaceIntoLista(struct lista **pl, int i, int x) {
	if (*pl == NULL){
		printf("\n\nYour list is empty.\n\n");
			return -1;
	} else {

		if (i != 0) {
			struct lista *K = *pl;
			struct lista *auxiliar = creaEL(K->a);
			int count;
			for (count = 0; count < i; count++) {
				K = K->sig;
				//////////begin pushing
				struct lista *AUX0 = creaEL(K->a);
				if (AUX0 == NULL)
					return -1;
				AUX0->sig = auxiliar;
				auxiliar = AUX0;
				/////////end pushing
				AUX0 = NULL;
			}
			auxiliar = auxiliar->sig;
			K->a = x;

			for (count = 0; count < i; count++) {
				struct lista *AUX0 = creaEL(auxiliar->a);
				if (AUX0 == NULL)
					return -1;
				AUX0->sig = K;
				K = AUX0;
				auxiliar = auxiliar->sig;
				AUX0 = NULL;
			}
			*pl = K;
		} else {
				//////
		struct lista *K = *pl;
		K = K->sig;
		//////////begin pushing
		struct lista *AUX1 = creaEL(x);
			if (AUX1 == NULL)
				return -1;
			AUX1->sig = K;
			K = AUX1;
			/////////end pushing
			*pl = K;
		}

	}//end first else
}

/**
 * @brief Reverse the list in place.
 * @note Dead code — no caller in active execution paths.
 * @see list.h
 */
int flipLista(struct lista **pl) {
	struct lista *AUX = *pl;
	struct lista *aux = creaEL((*pl)->a);
	int i;
	for (i = 0; i < lengthLista(pl)-1; i++) {
		AUX = AUX->sig;
		struct lista *AUX0 = creaEL(AUX->a);
		if (AUX0 == NULL)
			return -1;
		AUX0->sig = aux;
		aux = AUX0;
		AUX0 = NULL;
	}
	*pl = aux;
}

/**
 * @brief Swap elements at positions x and x+1.
 *
 * Complex implementation that reconstructs the list around the swapped pair.
 * Used by insertionSort() as its elementary operation.
 *
 * @see list.h
 */
int swap(struct lista **pl, int x){

	if (*pl == NULL){
			return -1;
	}
	else {
		if (x != 0) {
			//printf("Swap index %d with %d.\n", x, x+1);
		int count;
		struct lista *AUX = creaEL((*pl)->a);
		struct lista *K = *pl;


			for (count = 0; count < x - 1; count++) {
				K = K->sig;
				//////////begin pushing
				struct lista *AUX0 = creaEL(K->a);
				if (AUX0 == NULL)
					return -1;
				AUX0->sig = AUX;
				AUX = AUX0;
				/////////end pushing
				AUX0 = NULL;
			}

		struct lista *K1 = K;
		K1 = K1->sig;
		int swap1 = K1->a;
		K1 = K1->sig;
		int swap2 = K1->a;

		K1->a = swap1;
		//////////begin pushing
		struct lista *AUX1 = creaEL(swap2);
			if (AUX1 == NULL)
				return -1;
			AUX1->sig = K1;
			K1 = AUX1;
			/////////end pushing

		for (count = 0; count < x; count++) {
			//////////begin pushing
			struct lista *aux = creaEL(AUX->a);
			if (aux == NULL)
				return -1;
			aux->sig = K1;
			K1 = aux;
			AUX = AUX->sig;
			/////////end pushing
		}

		*pl = K1;
		 K1 = NULL;
		 AUX = NULL;
		 AUX1 = NULL;
		 K = NULL;
		} else {
			//////
		struct lista *K = *pl;

		int swap1 = K->a;
		K = K->sig;
		int swap2 = K->a;

		K->a = swap1;
		//////////begin pushing
		struct lista *AUX1 = creaEL(swap2);
			if (AUX1 == NULL)
				return -1;
			AUX1->sig = K;
			K = AUX1;
			/////////end pushing
			*pl = K;
		}

	}

	return 0;
}

/**
 * @brief Count elements (double-pointer variant).
 * @see list.h
 */
int lengthLista(struct lista **pl) {
	if (*pl == NULL) {
		return 0;
	} else {
		struct lista *AUX = *pl;
		int count = 0;
		while (AUX != NULL) {
			AUX = AUX->sig;
			count += 1;
		}
		return count;
	}
}

/**
 * @brief Binary search in a sorted list.
 * @param clave Search key
 * @return Index of clave, or -1 if not found
 * @note Dead code — no caller in active execution paths.
 * @see list.h
 */
int binarySearch(struct lista **pl, int clave) {
	int central, bajo, alto;
	int valorCentral;
	int b1, c1, a1;
	bajo = firstLista(pl);
	alto = lastLista(pl);
		printf("\n");
		printf("Se revisan los indices:\n");
	while (bajo <= alto) {
		central = (bajo+alto)/2;
		valorCentral = getLista(pl, central);
		printf("%d --------- %d --------- %d\n", bajo, central, alto);

		if (clave == valorCentral)
			return central;
		else
			if (clave < valorCentral)
				alto = central - 1;
			else
				bajo = central + 1;
	}

	return -1;
}

/**
 * @brief Get value of last element.
 * @see list.h
 */
int lastLista(struct lista **pl) {
	if (*pl == NULL)
		return -1;
	else {
		struct lista *AUX = *pl;
		int count = 0;
		while (count < lengthLista(pl) - 1) {
			AUX = AUX->sig;
			count += 1;
		}

		return AUX->a;
	}
}

/**
 * @brief Get value of first element.
 * @see list.h
 */
int firstLista(struct lista **pl) {
	struct lista *AUX = *pl;
	if (*pl == NULL)
		return -1;
	else {
		return AUX->a;
		}
}

/**
 * @brief Get element at index i (double-pointer variant).
 * @see list.h
 */
int getLista(struct lista **pl, int i) {
	if (*pl == NULL)
		return -1;
	else {
		if (i != 0) {
			struct lista *AUX = *pl;
			int count = 0;
			while (count < i) {
				AUX = AUX->sig;
				count += 1;
			}
			return AUX->a;
		} else {
			return (*pl)->a;
		}
	}
}

/**
 * @brief Insertion sort — O(n²) stable comparison sort.
 * @note Dead code — no caller in active execution paths.
 * @see list.h
 * @see README.md § "Call Graph & Dead Code"
 */
void insertionSort(struct lista **pl) {
	int i;
	int a0, a1;

	int o1 = getLista(pl, 1);
	//printf("\n o1 = %d \n", o1);
	for (i = 0; i < lengthLista(pl); i++) {
		int j = i;
		if (j > 0) {
			while (getLista(pl, j-1) > getLista(pl, j)) {
				swap(pl, j-1);
				j = j - 1;
			}
		}
	}
}//end of insertionSort

/**
 * @brief Heapify a subtree rooted at node i (helper for heapSort).
 *
 * Ensures the max-heap property for a subtree, used by heapSort().
 *
 * @see list.h
 */
void heapify(struct lista **pl, int n, int i) {
	int largest = i;
	int l = 2*i + 1;
	int r = 2*i + 2;

	if (l < n && getLista(pl, l) > getLista(pl, largest))
		largest = l;

	if (r < n && getLista(pl, r) > getLista(pl, largest))
		largest = r;

	if (largest != i) {
		int swap = getLista(pl, i);
		replaceIntoLista(pl, i, getLista(pl, largest));
		replaceIntoLista(pl, largest, swap);

		heapify(pl, n, largest);
	}
}

/**
 * @brief Heapsort — O(n log n) comparison sort.
 * @note Dead code — no caller in active execution paths.
 * @see list.h
 */
void heapSort(struct lista **pl) {
	int n = lengthLista(pl);
	for (int i = (n/2) - 1; i >= 0; i--)
		heapify(pl, n, i);

	for (int i = n - 1; i > 0; i--) {
		int temp = getLista(pl, 0);
		replaceIntoLista(pl, 0, getLista(pl, i));
		replaceIntoLista(pl, i, temp);
		heapify(pl, i, 0);
	}
}

/**
 * @brief Extract sublist [low, high] (helper for merge sort).
 *
 * Returns a new list containing elements at indices low through high.
 * Uses a two-pass copy to preserve element order.
 *
 * @see list.h
 */
struct lista* cut(struct lista **pl, int low, int high) {
	struct lista *K1 = *pl;
	int i;
	for (i = 0; i < low; i++)
		K1 = K1->sig;

	struct lista *R = creaEL(K1->a);

	for (i = 0; i < high - low; i++) {
				K1 = K1->sig;
				//////////begin pushing
				struct lista *AUX0 = creaEL(K1->a);

				AUX0->sig = R;
				R = AUX0;
				/////////end pushing

				AUX0 = NULL;
			}

	struct lista *ll = creaEL(R->a);
	for (i = 0; i < high - low; i++) {
		R = R->sig;
		struct lista *AUX0 = creaEL(R->a);
		AUX0->sig = ll;
		ll = AUX0;
	}
	R = ll;

	//*pl = R;
	return R;
}

/**
 * @brief Merge step for merge sort.
 *
 * Merges two sorted subarrays [l..m] and [m+1..r] into sorted order.
 *
 * @see list.h
 */
int merge(struct lista **pl, int l, int m, int r){
	int n1 = m - l + 1;
	int n2 = r - m;

	struct lista *L = cut(pl, l, l + n1 - 1);
	struct lista *R = cut(pl, m + 1, m + n2);

	int i;
	int j;

	i = 0; j = 0;

	int k = l;
	while (i < n1 && j < n2) {
		if (getSmallLista(L, i) <= getSmallLista(R, j)){
			replaceIntoLista(pl, k, getSmallLista(L, i));
			i++;
		} else {
			replaceIntoLista(pl, k, getSmallLista(R, j));
			j++;
		}
		k++;
	}

	while (i < n1) {
		replaceIntoLista(pl, k, getSmallLista(L, i));
			i++;
			k++;
	}

	while (i < n2) {
		replaceIntoLista(pl, k, getSmallLista(R, j));
			j++;
			k++;
	}

}

/**
 * @brief Merge sort — O(n log n) stable comparison sort.
 * @note Dead code — no caller in active execution paths.
 * @param l Left index
 * @param r Right index
 * @see list.h
 */
void mergeSort(struct lista **pl, int l, int r) {
	if (l < r) {
		int m = (l + r)/2;
		mergeSort(pl, l, m);
		mergeSort(pl, m+1, r);
		merge(pl, l, m, r);
	}
}