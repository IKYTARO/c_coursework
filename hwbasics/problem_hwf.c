#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define FIB_COUNT 45

/******************************************************************************
 * ЗАДАЧА: Домашнее задание HWF -- Фибоначчиевый ним
 *
 * ОПИСАНИЕ:
 *   Два игрока играют в интересную игру: изначально дано N спичек. Первый игрок
 *   берёт любое количество, но не все сразу спички. Теперь второй может взять
 *   не больше, чем вдвое больше чем первый. Далее первый берёт не больше чем вдвое
 *   больше второго. И так далее. Выигрывает тот, кто взял последнюю спичку.
 *
 *   Ваша посылка должна состоять из функции, которая по общему количеству
 *   оставшихся (total) и количеству допустимых к взятию (possible) спичек
 *   будет возвращать сколько спичек она хочет взять.
 *
 *   int next_turn(int total, int possible);
 *
 *   Разумеется, ваша функция всегда должна делать оптимальный ход. Если
 *   оптимальный ход невозможен (все ходы плохи), разумно взять одну спичку
 *   и дать противнику шанс сделать ошибку.
 *
 * ПРИМЕРЫ:
 *   Партия 1:
 *   11 спичек. Первый берёт 4, второй может взять до 8 и берёт 7, победа.
 *   Запись партии: 11.4,7!
 *
 *   Партия 2: 11.3,3,5!
 *
 *   Партия 3: 11.3.2.1.1.1.1.2!
 ******************************************************************************/

static int fib_numbers[FIB_COUNT] = {1, 2};
static int fib_ready              = 0;

static void ensure_fib_numbers() {
  if (fib_ready) {
    return;
  }
  for (int i = 2; i < FIB_COUNT; i++) {
    fib_numbers[i] = fib_numbers[i - 2] + fib_numbers[i - 1];
  }
  fib_ready = 1;
}

int get_least_significant_digit(int n) {
  ensure_fib_numbers();
  int curr_digit = FIB_COUNT - 1;
  while (curr_digit > 1 && fib_numbers[curr_digit] > n) {
    curr_digit--;
  }
  int lsd = curr_digit;
  while (curr_digit >= 0) {
    if (fib_numbers[curr_digit] <= n) {
      n   = n - fib_numbers[curr_digit];
      lsd = curr_digit;
    }
    curr_digit--;
  }
  return fib_numbers[lsd];
}

int next_turn(int total, int possible) {
  int optimal = get_least_significant_digit(total);
  if (optimal > 2 * possible) {
    return 1;
  }
  return optimal;
}

int main() {
  int n, q, res;
  res = scanf("%d%d", &n, &q);
  if (res != 2) {
    fprintf(stderr, "Wrong input\n");
    abort();
  }
  n = next_turn(n, q);
  printf("%d\n", n);
  return EXIT_SUCCESS;
}