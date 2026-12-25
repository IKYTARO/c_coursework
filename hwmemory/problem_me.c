#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/******************************************************************************
 * ЗАДАЧА: Problem ME — поиск большинства
 *
 * ОПИСАНИЕ:
 *   Вам заданы указатель на первый элемент произвольного массива и длина массива
 *   (решение этой задачи не предполагает сортировки, так что считайте массив
 *   заданным в неизменяемой памяти).
 *
 *   Скажем, что некое значение образует большинство, если в массиве есть более
 *   половины элементов с таким значением.
 *
 *   Ваша задача написать функцию majority_element с наперёд заданным прототипом,
 *   которая возвращает значение, образующее большинство.
 *
 *       int majority_element(const int *parr, int len);
 *
 *   Если никакое значение не образует большинства, следует вернуть -1.
 *   Рекурсивное решение подойдёт. В качестве задания повышенной сложности,
 *   попробуйте обойтись без рекурсии.
 *
 * ПРИМЕРЫ:
 *   Пример 1
 *   Вход    : {2, 3, 1, 2, 2}, 5
 *   Выход   : 2
 *
 *   Пример 2
 *   Вход    : {9, 1, 1, 9, 2, 2}, 6
 *   Выход   : -1
 ******************************************************************************/

int majority_element(const int *arr, int size) {
  int candidate = arr[0];
  int count     = 1;
  if (size <= 1) {
    return candidate;
  }
  for (int i = 1; i < size; ++i) {
    count = (arr[i] == candidate) ? count + 1 : count - 1;
    if (count == 0) {
      candidate = arr[i];
      count     = 1;
    }
  }
  int ensure_cnt = 0;
  for (int i = 0; i < size; ++i) {
    if (arr[i] == candidate) {
      ensure_cnt++;
    }
  }
  return (ensure_cnt > size / 2) ? candidate : -1;
}

int main() {
  int res, n, i, answ;
  int *arr;

  res = scanf("%d", &n);
  assert(res == 1);
  assert(n > 0);

  arr = calloc(n, sizeof(int));
  for (i = 0; i < n; ++i) {
    res = scanf("%d", arr + i);
    assert(res == 1);
  }

  answ = majority_element(arr, n);

  printf("%d\n", answ);

  free(arr);
  return 0;
}