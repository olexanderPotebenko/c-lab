#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int const arr[] = {1, 2, 13, 25, 0, 10, 22, 25, 100, 10, 33, 8, 6, 23, 60, 8};

int* sort(size_t size, int arr[size]) {
  if(size <= 1) return arr;
  size_t pivot = round((size - 1) / 2.0);
  printf("Pivot index is: %zu\n", pivot);
  printf("Pivot value is: %d\n", arr[pivot]);
  // int *left = malloc(0);
  // int *right = malloc(0);
  int *left = malloc(16 * sizeof(*arr));
  int *right = malloc(16 * sizeof(*arr));
  int l = 0, r = 0;

  for(size_t i = 0; i < size; i++) {
    if(i == pivot) continue;
    else if(arr[i] < arr[pivot]) {
      // left = realloc(left, (l + 1)*sizeof(*arr));
      left[l] = arr[i];
      l++;
    } else {
      // left = realloc(right, (r + 1)*sizeof(*arr));
      right[r] = arr[i];
      r++;
    }
  }
  int* sortedL = malloc(size * sizeof(*arr));
  sortedL = sort(l, left);
  int* sortedR = malloc(size * sizeof(*arr));
  sortedR = sort(r, right);

  int * result = malloc(size * sizeof(*arr));

  for(int i = 0; i < l; i++){
    result[i] = sortedL[i];
  }

  result[l] = arr[pivot];

  for(int i = 0, j = l + 1; i < r; i++, j++) {
    result[j] = sortedR[i];
  }

  free(left);
  free(right);
  // free(sortedL); Cause error
  // free(sortedR);

  return result;
}

int main() {
  char length = sizeof(arr)/sizeof(*arr);
  int* res = malloc(sizeof(arr));
  res = sort(length, (int*)arr);

  for(size_t i = 0; i < length; i++) {
    printf("Element #%zu: %d\n", i, res[i]);
  }

  return 0;
}
