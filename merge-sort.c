#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

const int arr[] = { 10, 15, 20,  5, 6, 6, 30  };

int* sort(size_t length, const int* arr) {
  if(length == 0) {
    return NULL;
  }
  int* sorted = malloc(length * sizeof(*sorted));
  if(sorted == NULL) {
    return NULL;
  }
  if(length == 1) {
    sorted[0] = arr[0];
    return sorted;
  }

  size_t length_a = length / 2;
  size_t length_b = length - length_a;
  int* a = sort(length_a, arr);
  if(a == NULL) {
    free(sorted);
    return NULL;
  }
  int* b = sort(length_b, arr + length_a);
  if(b == NULL) {
    free(sorted);
    free(a);
    return NULL;
  }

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

  free(a);
  free(b);

  return sorted;
}

int main() {
  size_t length = sizeof(arr)/sizeof(*arr);
  int* result = sort(length, arr);

  if (result == NULL) {
    if(length == 0) {
      return 0;
    }

    fputs("Failed to allocate memory\n", stderr);
    return EXIT_FAILURE;
  }
  for(size_t i = 0; i < length; i++) {
    printf("%zuth element: %d\n", i, result[i]);
  }
  free(result);

  printf("Done");
}
