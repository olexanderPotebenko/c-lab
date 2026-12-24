#undef NDEBUG

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define TEST
#include "merge-sort.c"
#include "test-sort.c"

int main(void) {
  for (size_t i = 0; i < cases_length; ++i) {
    assert(test_sort(cases[i].size, cases[i].arr, sort));
  }
  printf("All tests passed!\n");
  return EXIT_SUCCESS;
}
