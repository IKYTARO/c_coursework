#include <math.h>
#include <stdio.h>
#include <stdlib.h>

long foo(unsigned x) {
  return round((log(log(x)) + log(x)) * x);
}

int main() {
  unsigned x;
  long z;
  if (scanf("%u", &x) != 1) {
    abort();
  };
  z = foo(x);
  printf("%ld\n", z);
}