#include <stdio.h>
#include <stdlib.h>

int const arr[] = {1, 2, 13, 25, 0, 10, 22, 25, 100, 10, 33, 8, 6, 23, 60, 8};
size_t length = sizeof(arr) / sizeof(*arr);

int *sort(size_t size, const int arr[size]) {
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

  int *left = NULL; 
  int *right = NULL;
  int *sorted_left = NULL;
  int *sorted_right = NULL;
  size_t pivot = size / 2;
  left = malloc((size - 1) * sizeof(*left));
  if (left == NULL) {
    goto failure;
  }
  right = malloc((size - 1) * sizeof(*right));
  if (right == NULL) {
    goto failure;
  }
  size_t l = 0, r = 0;

  for (size_t i = 0; i < size; i++) {
    if (i == pivot) {
      continue;
    }

    if (arr[i] < arr[pivot]) {
      left[l] = arr[i];
      l++;
    } else {
      right[r] = arr[i];
      r++;
    }
  }
  sorted_left = sort(l, left);
  if (l > 0 && sorted_left == NULL) {
    goto failure;
  }
  sorted_right = sort(r, right);
  if (r > 0 && sorted_right == NULL) {
    goto failure;
  }

  for (size_t i = 0; i < l; i++) {
    result[i] = sorted_left[i];
  }

  result[l] = arr[pivot];

  for (size_t i = 0, j = l + 1; i < r; i++, j++) {
    result[j] = sorted_right[i];
  }

  goto cleanup;

failure:
  free(result);
  result = NULL;

cleanup:
  free(sorted_right);
  free(sorted_left);
  free(right);
  free(left);

  return result;
}

int main() {
  int *res = sort(length, arr);
  if (res == NULL) {
    if (length == 0) {
      return 0;
    }

    fputs("Failed to allocate memory\n", stderr);
    return EXIT_FAILURE;
  }

  for (size_t i = 0; i < length; i++) {
    printf("Element #%zu: %d\n", i, res[i]);
  }
  free(res);

  return 0;
}
