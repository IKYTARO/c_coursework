#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int foo(const int *arr, int size) {
  int prev = *arr;
  if (size <= 1) {
    return prev;
  }
  int cnt = 1;
  for (int i = 1; i < size; ++i) {
    int curr = arr[i];
    cnt      = (curr != prev) ? cnt - 1 : cnt + 1;
    if (cnt == 0) {
      prev = curr;
      cnt  = 1;
    }
  }
  return prev;
}

int main() {
  int res, answ, n, i;
  int *parr;

  res = scanf("%d", &n);
  assert(res == 1);
  assert(n > 0);

  parr = calloc(n, sizeof(int));

  for (i = 0; i < n; ++i) {
    res = scanf("%d", parr + i);
    assert(res == 1);
  }

  answ = foo(parr, n);
  printf("%d\n", answ);
  free(parr);
}