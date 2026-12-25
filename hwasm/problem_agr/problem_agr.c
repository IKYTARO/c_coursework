#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void swap(int *arr, int a, int b) {
  int tmp = arr[a];
  arr[a]  = arr[b];
  arr[b]  = tmp;
}

int foo(int *arr, int start, int last) {
  if (start >= last) {
    swap(arr, start, last);
    return last;
  }
  int r = last;
  for (int i = last; i > start; --i) {
    if (arr[i] <= arr[start]) {
      continue;
    }
    swap(arr, i, r--);
  }
  swap(arr, start, r);
  return r;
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

  answ = foo(parr, 0, n - 1);
  printf("%d\n", answ);
  free(parr);
}