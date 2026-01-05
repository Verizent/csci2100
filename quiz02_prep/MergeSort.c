c
/**
 * File: MergeSort.c
 */

#include "MergeSort.h"
#include <stdlib.h>

void Merge(int array[], int a1[], int n1, int a2[], int n2) {
  int p1 = 0, p2 = 0, index = 0;

  while (p1 < n1 && p2 < n2) {
    if (a1[p1] < a2[p2]) array[index++] = a1[p1++];
    else array[index++] = a2[p2++];
  }

  while (p1 < n1) array[index++] = a1[p1++];
  while (p2 < n2) array[index++] = a2[p2++];
}

void MergeSort(int array[], int n) {
  // Base Case
  if (n <= 1) return;
  int n1 = n / 2, n2 = n - n1;
  int *a1 = (int*) malloc(sizeof(int)*n1);
  for (int i = 0; i < n1; i++) a1[i] = array[i];
  int *a2 = (int*) malloc(sizeof(int)*n2);
  for (int i = 0; i < n2; i++) a2[i] = array[n1 + i];

  MergeSort(a1, n1); MergeSort(a2, n2);
  Merge(array, a1, n1, a2, n2);
}