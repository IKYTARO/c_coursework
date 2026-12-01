#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

/******************************************************************************
 * ЗАДАЧА: Problem PP -- периоды Пизано
 *
 * ОПИСАНИЕ:
 *   Дано целое положительное число x.
 *   Будем обозначать fib(x) = число Фибоначчи под номером x.
 *
 *   fib(0) = 0
 *   fib(1) = 1
 *   fib(90) = 2880067194370816120
 *
 *   Будем обозначать piz(m) = период Пизано для модуля m.
 *
 *   piz(0) = 0
 *   piz(1) = 1
 *   piz(10) = 60
 *
 *   Вам необходимо написать программу, которая вычисляет fib(x) по модулю m
 *   и длину периода Пизано для модуля m.
 *
 * ПРИМЕРЫ:
 *   Вход: 91 10
 *   Выход: 9 60
 ******************************************************************************/

int get_pisano_period(unsigned m) {
  int first = 0, second = 1, period = 0;
  int tmp = 0;
  do {
    tmp    = (first + second) % m;
    first  = second;
    second = tmp;
    period++;
  } while (first != 0 || second != 1);
  return period;
}

int fib_mod(unsigned n, unsigned m) {
  if (n == 0) {
    return 0;
  }
  int tmp, first = 0, second = 1;
  for (unsigned i = 2; i <= n; i++) {
    tmp    = (first + second) % m;
    first  = second;
    second = tmp;
  }
  return second;
}

int main() {
  unsigned long long n;
  unsigned m;
  if (scanf("%llu %u", &n, &m) != 2) {
    fprintf(stderr, "Usage: problem_fm <n> <m>\n");
    abort();
  }
  int period          = get_pisano_period(m);
  unsigned period_ind = n % period;
  int fib_num         = fib_mod(period_ind, m);
  printf("%d %d\n", fib_num, period);
  return EXIT_SUCCESS;
}