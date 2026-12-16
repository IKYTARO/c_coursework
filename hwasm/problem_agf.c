#include <stdio.h>
#include <stdlib.h>

/******************************************************************************
 * ЗАДАЧА: Problem AGF — распознавание простой функции
 *
 * ОПИСАНИЕ:
 *   Ниже приведена некая функция f(x, y)
 *
 *   // --- int f(int x, int y) ---
 *   // edi = x
 *   // esi = y
 *   // return value = eax
 *     .globl  foo
 *     .type foo, @function
 *   foo:
 *     mov eax, edi
 *     imul  eax, edi
 *     imul  eax, edi
 *     test  eax, eax
 *     js  .L4
 *     ret
 *   .L4:
 *     imul  esi, esi
 *     add edi, edi
 *     mov edx, 17
 *     sub edx, edi
 *     sub edx, esi
 *     add eax, edx
 *     ret
 *
 *   Вам нужно догадаться что это за функция и написать её на языке C.
 ******************************************************************************/

int foo(int x, int y) {
  int tmp = x * x * x;
  if (tmp >= 0) {
    return tmp;
  }
  y        = y * y;
  x        = x + x;
  int tmp2 = 17;
  tmp2 -= x;
  tmp2 -= y;
  tmp += tmp2;
  return tmp;
}

int main() {
  int x, y, z;
  int res = scanf("%d", &x);
  if (res != 1) {
    fprintf(stderr, "Wrong input\n");
    abort();
  }
  y = 0;
  z = foo(x, y);
  printf("%d\n", z);
}