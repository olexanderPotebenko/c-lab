#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int const arr[] = {1, 2, 13, 25, 0, 10, 22, 25, 100, 10, 33, 8, 6, 23, 60, 8};
size_t length = sizeof(arr)/sizeof(*arr);

int *sort(size_t size, const int arr[size]) {
  if(size == 0) {
    return NULL;
  }
  int *result = malloc(size * sizeof(*result));
  if(size == 1) {
    result[0] = arr[0];
    return result;
  }
  size_t pivot = (size) / 2.0;
  printf("Pivot index is: %zu\n", pivot);
  printf("Pivot value is: %d\n", arr[pivot]);

  int *left = malloc((size - 1) * sizeof(*left));
  int *right = malloc((size - 1) * sizeof(*right));
  size_t l = 0, r = 0;

  for(size_t i = 0; i < size; i++) {
    if(i == pivot) continue;
    else if(arr[i] < arr[pivot]) {
      left[l] = arr[i];
      l++;
    } else {
      right[r] = arr[i];
      r++;
    }
  }
  int *sortedL = sort(l, left);
  int *sortedR = sort(r, right);

  if(sortedL != NULL) {
    for(size_t i = 0; i < l; i++){
      result[i] = sortedL[i];
    }
  }

  result[l] = arr[pivot];

  if(sortedR != NULL) {
    for(size_t i = 0, j = l + 1; i < r; i++, j++) {
      result[j] = sortedR[i];
    }
  }

  free(left);
  free(right);
  free(sortedL);
  free(sortedR);

  return result;
}

int main() {
  int *res = sort(length, arr);

  for(size_t i = 0; i < length; i++) {
    printf("Element #%zu: %d\n", i, res[i]);
  }
  free(res);

  return 0;
}
