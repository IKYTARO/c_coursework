#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

/******************************************************************************
 * ЗАДАЧА: Problem AGM — распознавание более сложной функции
 *
 * ОПИСАНИЕ:
 *   Ниже приведена некая функция foo(x, y, z)
 *
 *   // --- int foo(int *x, int y, int z) ---
 *   // edi = x
 *   // esi = y
 *   // edx = z
 *   // return value = eax
 *     .globl  foo
 *     .type foo, @function
 *   foo:
 *     xor r8d, r8d
 *     test  edx, edx
 *     je  .L1
 *     mov eax, edx
 *     sub eax, 1
 *     js  .L7
 *     cdqe
 *     jmp .L4
 *   .L5:
 *     mov DWORD PTR 4[rdi+rax*4], edx
 *     sub rax, 1
 *     test  eax, eax
 *     js  .L1
 *   .L4:
 *     mov edx, DWORD PTR [rdi+rax*4]
 *     mov r8d, eax
 *     cmp edx, esi
 *     jg  .L5
 *     add r8d, 1
 *   .L1:
 *     mov eax, r8d
 *     ret
 *   .L7:
 *     mov r8d, edx
 *     jmp .L1
 *
 *   Вам нужно догадаться что это за функция и написать её на языке C.
 ******************************************************************************/

int foo(int *arr, int key, int last) {
  if (last <= 0) {
    return last;
  }
  int res = last - 1;
  while (res >= 0 && arr[res] > key) {
    arr[res + 1] = arr[res];
    res--;
  }
  return res + 1;
}

int main() {
  int res, answ, n, last, i;
  int *parr;

  res = scanf("%d", &n);
  assert(res == 1);
  assert(n > 0);

  parr = calloc(n, sizeof(int));

  for (i = 0; i < n; ++i) {
    res = scanf("%d", parr + i);
    assert(res == 1);
  }

  res = scanf("%d", &last);
  assert(res == 1);
  assert(last < n);

  answ = foo(parr, parr[last], last);
  printf("%d\n", answ);
  free(parr);
}