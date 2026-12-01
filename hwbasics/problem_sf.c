#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define NUMS_COUNT 45

/******************************************************************************
 * ЗАДАЧА: Problem SF -- система чисел Фибоначчи
 *
 * ОПИСАНИЕ:
 *   Дано положительное число x, не больше чем 2^31-1 (обычный int на большинстве
 *   систем).
 *   Необходимо найти его единственное представление суммой чисел Фибоначчи если
 *   запретить в представлении две единицы рядом.
 *
 *   Возможно вы захотите мемоизировать числа Фибоначчи чтобы быстро искать
 *   ближайшее число Фибоначчи (как 28657 для 30987).
 *
 * ПРИМЕРЫ:
 *   Вход: 1
 *   Выход: 1
 *
 *   Вход: 4
 *   Выход: 101
 *
 *   Вход: 11
 *   Выход: 10100
 ******************************************************************************/

int fib_numbers[NUMS_COUNT] = {0};

void calculate_fib_numbers() {
  fib_numbers[0] = 1;
  fib_numbers[1] = 2;
  for (int i = 2; i < NUMS_COUNT; i++) {
    fib_numbers[i] = fib_numbers[i - 2] + fib_numbers[i - 1];
  }
}

int get_nearest_id(int n, int max_possible_id) {
  int nearest_fib_id = 0;

  if (max_possible_id == 0) {
    return 0;
  }

  if (max_possible_id == NUMS_COUNT) {
    while (fib_numbers[nearest_fib_id] <= n) {
      nearest_fib_id++;
    }
    return nearest_fib_id - 1;
  }

  nearest_fib_id = max_possible_id;
  while (fib_numbers[nearest_fib_id] > n) {
    nearest_fib_id--;
  }
  return nearest_fib_id;
}

unsigned *convert_to_sf(int n, int *size) {
  int curr_id              = get_nearest_id(n, NUMS_COUNT);
  unsigned *representation = (unsigned *)calloc(curr_id + 1, sizeof(unsigned));
  if (!representation) {
    return NULL;
  }
  *size = curr_id + 1;
  while (n != 0) {
    representation[curr_id] = 1;
    n                       = n - fib_numbers[curr_id];
    curr_id                 = get_nearest_id(n, curr_id - 2);
  }
  return representation;
}

int main() {
  int n;
  if (scanf("%d", &n) != 1) {
    fprintf(stderr, "Usage: problem_sf <n>\n");
    abort();
  }
  if (n == 0) {
    printf("0\n");
  } else {
    calculate_fib_numbers();
    int repr_size            = 0;
    unsigned *representation = convert_to_sf(n, &repr_size);
    if (representation) {
      for (int i = repr_size - 1; i >= 0; i--) {
        printf("%u", representation[i]);
      }
      printf("\n");
      free(representation);
    }
  }
  return EXIT_SUCCESS;
}