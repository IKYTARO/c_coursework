#include <stdio.h>

int is_prime(unsigned n) {
  if (n <= 1)
    return 0;
  if (n == 3)
    return 1;
  for (int i = 2; i * i <= n; i++) {
    if (n % i == 0) {
      return 0;
    }
  }
  return 1;
}

int main() {
  int n;
  if (scanf("%d", &n) != 1) {
    fprintf(stderr, "Wrong input\n");
    return 0;
  }
  int result = is_prime(n);
  printf("%d\n", result);
  return 0;
}