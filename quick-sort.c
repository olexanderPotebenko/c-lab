#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int *sort(const size_t size, const int *arr) {
  if (size == 0) {
    return NULL;
  }

  int *result = malloc(size * sizeof(*result));
  if (result == NULL) {
    return NULL;
  }
  if (size == 1) {
    result[0] = arr[0];
    return result;
  }

  int *sorted_left = NULL;
  int *sorted_right = NULL;
  const size_t pivot = size / 2;
  size_t size_left = 0;
  size_t size_right = 0;

  for (size_t i = 0; i < size; ++i) {
    if (arr[i] < arr[pivot]) {
      result[size_left] = arr[i];
      ++size_left;
    } else if (arr[i] > arr[pivot]) {
      result[size - 1 - size_right] = arr[i];
      ++size_right;
    }
  }
  if (size_left != 0) {
    sorted_left = sort(size_left, result);
    if (sorted_left == NULL) {
      goto failure;
    }
    memcpy(result, sorted_left, size_left * sizeof(*sorted_left));
  }
  const size_t size_equal = size - size_left - size_right;
  for (size_t i = 0; i < size_equal; ++i) {
    result[size_left + i] = arr[pivot];
  }
  if (size_right != 0) {
    sorted_right = sort(size_right, result + size - size_right);
    if (sorted_right == NULL) {
      goto failure;
    }
    memcpy(result + size - size_right, sorted_right,
           size_right * sizeof(*sorted_right));
  }

  goto cleanup;

failure:
  free(result);
  result = NULL;

cleanup:
  free(sorted_right);
  free(sorted_left);

  return result;
}

#ifndef TEST
int main() {
  const int arr[] = {1, 2, 13, 25, 0, 10, 22, 25, 100, 10, 33, 8, 6, 23, 60, 8};
  const size_t length = sizeof(arr) / sizeof(*arr);

  int *res = sort(length, arr);
  if (res == NULL) {
    fputs("Failed to allocate memory\n", stderr);
    return EXIT_FAILURE;
  }

  for (size_t i = 0; i < length; i++) {
    printf("Element #%zu: %d\n", i, res[i]);
  }
  free(res);

  return EXIT_SUCCESS;
}
#endif
