#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

/******************************************************************************
 * ЗАДАЧА: Problem FM -- вычисления по любому модулю
 *
 * ОПИСАНИЕ:
 *   Дано целое положительное число x и целый положительный модуль m.
 *   Будем обозначать fib(x) = число Фибоначчи под номером x.
 *
 *   fib(0) = 0
 *   fib(1) = 1
 *   fib(90) = 2880067194370816120
 *
 *   Вам необходимо написать программу, которая вычисляет fib(x) по модулю m.
 *
 * ПРИМЕРЫ:
 *   Вход: 90 10
 *   Выход: 0
 *
 *   Вход: 91 10
 *   Выход: 9
 ******************************************************************************/

int fib_mod(unsigned n, unsigned m) {
  if (n == 0) {
    return 0;
  }
  int first = 0, second = 1;
  for (unsigned i = 2; i <= n; i++) {
    int tmp = (first + second) % m;
    first   = second;
    second  = tmp;
  }
  return second;
}

int main() {
  unsigned n, m;
  if (scanf("%u %u", &n, &m) != 2) {
    fprintf(stderr, "Usage: problem_fm <n> <m>\n");
    abort();
  }
  int result = fib_mod(n, m);
  printf("%d\n", result);
  return EXIT_SUCCESS;
}