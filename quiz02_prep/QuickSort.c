/**
 * File: QuickSort.c
 */

static int Partition(int array[], int n) {
  int p, q, pivot;
  pivot = array[0], p = 1, q = n-1;
  while (1) {
    while (p < q && array[q] >= pivot) q--;

    while (p < q && array[p] <= pivot) p++;
    if (p == q) break;
    {
      int tmp;
      tmp = array[p];
      array[p] = array[q];
      array[q] = tmp;
    } 
  }
  if (array[p] >= pivot) return 0; 
  array[0] = array[p]; array[p] = pivot;
  return p;
}

void QuickSort(int array[], int n) {
  int pivotPosition;
  if (n <= 1) return;
  pivotPosition = Partition(array, n);

  QuickSort(array, pivotPosition);
  QuickSort(array + pivotPosition + 1, n - pivotPosition - 1); 
}

// Without recursion

void QuickSort(int array[], int n) {
    // Stack to hold subarray bounds
    int stack[n];
    int top = -1;

    // Initial bounds
    stack[++top] = 0;
    stack[++top] = n - 1;

    while (top >= 0) {
        int high = stack[top--];
        int low = stack[top--];

        // Partition the subarray
        int pivotIndex = Partition(array + low, high - low + 1) + low;

        // Push left subarray if it has more than one element
        if (pivotIndex - 1 > low) {
            stack[++top] = low;
            stack[++top] = pivotIndex - 1;
        }

        // Push right subarray if it has more than one element
        if (pivotIndex + 1 < high) {
            stack[++top] = pivotIndex + 1;
            stack[++top] = high;
        }
    }
}
