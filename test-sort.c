#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct Case {
  const int *arr;
  size_t size;
};

struct Case cases[] = {
    {NULL, 0},
    {(int[]){0}, 1},
    {(int[]){INT_MAX, INT_MIN}, 2},
    {(int[]){INT_MIN, INT_MAX}, 2},
    {(int[]){1, 5, 22, 13}, 4},
    {(int[]){-100, -5, -22, 13}, 4},
    {(int[]){1, 5, 13, 22}, 4},
    {(int[]){22, 16, 11, 11, 1, 0}, 6},
    {(int[]){6, 5, 22, 2}, 4},
    {(int[]){6000, 50, 10, 15, 100, 2000, 2}, 7},
};
const size_t cases_length = sizeof(cases) / sizeof(*cases);

static int compare(const void *a, const void *b) {
  const int arg1 = *(const int *)a;
  const int arg2 = *(const int *)b;
  return (arg1 > arg2) - (arg1 < arg2);
}

bool test_sort(const size_t size, const int *arr,
               int *sort(const size_t, const int *)) {
  bool passed = false;
  int *result = NULL;
  int *expected = NULL;

  result = sort(size, arr);
  if (result == NULL && size == 0) {
    goto success;
  }
  if (result == NULL || size == 0) {
    goto cleanup;
  }

  const size_t expected_size = size * sizeof(*arr);
  expected = malloc(expected_size);
  if (expected == NULL) {
    goto cleanup;
  }
  memcpy(expected, arr, expected_size);
  qsort(expected, size, sizeof(*expected), compare);
  for (size_t i = 0; i < size; ++i) {
    if (result[i] != expected[i]) {
      goto cleanup;
    }
  }

success:
  passed = true;
cleanup:
  free(result);
  free(expected);

  return passed;
}
