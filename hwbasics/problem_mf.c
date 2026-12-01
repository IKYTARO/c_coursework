#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

/******************************************************************************
 * ЗАДАЧА: Problem MF -- матрицы Фибоначчи
 *
 * ОПИСАНИЕ:
 *   В этом упражнении вам надо будет возводить матрицы 2x2 в степени по модулю m.
 *   Дано: четыре положительных числа x00, x01, x10, x11 а также целые
 *   положительные числа n и m. Все числа не превышают числа 2^31 - 1.
 *   Матрица формируется в row-major order, т.е. следующим образом:
 *
 *       x00 x01
 *       x10 x11
 *
 *   Необходимо: быстро возвести матрицу X в степень n по модулю m.
 *
 * ПРИМЕРЫ:
 *   Вход: 1 1 1 0 20 10
 *   Выход: 6 5 5 1
 *
 *   Вход: 1 1 1 0 20000 64
 *   Выход: 34 5 5 29
 *
 *   Вход: 1 2 3 0 20000 64
 *   Выход: 39 26 39 26
 ******************************************************************************/

struct matrix_t {
  unsigned data[4];
};

void print_matrix(struct matrix_t *m) {
  for (int i = 0; i < 4; i++) {
    printf("%u ", m->data[i]);
  }
  printf("\n");
}

struct matrix_t identity() {
  struct matrix_t result = {0};
  result.data[0]         = 1;
  result.data[3]         = 1;
  return result;
}

struct matrix_t matrix_mul(struct matrix_t a, struct matrix_t b, unsigned m) {
  struct matrix_t c = {0};
  c.data[0]         = (a.data[0] * b.data[0] + a.data[1] * b.data[2]) % m;
  c.data[1]         = (a.data[0] * b.data[1] + a.data[1] * b.data[3]) % m;
  c.data[2]         = (a.data[2] * b.data[0] + a.data[3] * b.data[2]) % m;
  c.data[3]         = (a.data[2] * b.data[1] + a.data[3] * b.data[3]) % m;
  return c;
}

struct matrix_t matrix_pow(struct matrix_t a, unsigned n, unsigned m) {
  struct matrix_t result = identity();
  while (n > 0) {
    if (n & 1) {
      result = matrix_mul(result, a, m);
    }
    a = matrix_mul(a, a, m);
    n >>= 1;
  }
  return result;
}

int main() {
  struct matrix_t a;
  for (int i = 0; i < 4; i++) {
    if (scanf("%u", &a.data[i]) != 1) {
      fprintf(stderr, "Error reading matrix data\n");
      abort();
    }
  }
  unsigned n, m;
  if (scanf("%u %u", &n, &m) != 2) {
    fprintf(stderr, "Error reading pow and module\n");
    abort();
  }
  struct matrix_t result = matrix_pow(a, n, m);
  print_matrix(&result);
  return EXIT_SUCCESS;
}