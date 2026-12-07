#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

const int arr[] = { 10, 15, 20,  5, 6, 6, 30  };

int* sort(size_t length, int* arr) {
  if(length == 1) {
    return arr;
  }

  size_t length_a = length / 2;
  size_t length_b = length - length_a;
  int* a = malloc(length_a * sizeof(*arr));
  a = sort(length_a, arr);
  int* b = malloc(length_b * sizeof(*arr));
  b = sort(length_b, arr + length_a);

  int* sorted = malloc(length * sizeof(*arr));
  for(size_t i = 0, j = 0, k = 0; i < length; i++) {
    if(j == length_a) {
      sorted[i] = b[k];
      k++;
    } else if( k == length_b) {
      sorted[i] = a[j];
      j++;
    } else if(a[j] <= b[k]) {
      sorted[i] = a[j];
      j++;
    } else {
      sorted[i] = b[k];
      k++;
    }
  }

  return sorted;
}

int main() {
  size_t length = sizeof(arr)/sizeof(*arr);
  int* result = sort(length, (int*)arr);
  for(int i = 0; i < length; i++) {
    printf("%dth element: %d\n", i, result[i]);
  }

  printf("Done");
}
