#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int *sort(const size_t length, const int *arr) {
  if (length == 0) {
    return NULL;
  }
  int *result = NULL;
  if (length > SIZE_MAX / sizeof(*result)) {
    return NULL;
  }
  result = malloc(length * sizeof(*result));
  if (result == NULL) {
    return NULL;
  }
  if (length == 1) {
    result[0] = arr[0];
    return result;
  }

  const size_t length_a = length / 2;
  const size_t length_b = length - length_a;
  int *a = NULL;
  int *b = NULL;
  a = sort(length_a, arr);
  if (a == NULL) {
    goto failure;
  }
  b = sort(length_b, arr + length_a);
  if (b == NULL) {
    goto failure;
  }

  for (size_t i = 0, j = 0, k = 0; i < length; ++i) {
    if (j == length_a) {
      result[i] = b[k];
      ++k;
    } else if (k == length_b) {
      result[i] = a[j];
      ++j;
    } else if (a[j] <= b[k]) {
      result[i] = a[j];
      ++j;
    } else {
      result[i] = b[k];
      ++k;
    }
  }

  goto cleanup;

failure:
  free(result);
  result = NULL;

cleanup:
  free(a);
  free(b);

  return result;
}

#ifndef TEST
int main() {
  const int arr[] = {10, 15, 20, 5, 6, 6, 30};
  const size_t length = sizeof(arr) / sizeof(*arr);

  int *result = sort(length, arr);

  if (result == NULL) {
    fputs("Failed to allocate memory\n", stderr);
    return EXIT_FAILURE;
  }
  for (size_t i = 0; i < length; ++i) {
    printf("Element #%zu: %d\n", i, result[i]);
  }
  free(result);

  return EXIT_SUCCESS;
}
#endif
