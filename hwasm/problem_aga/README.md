# Problem AGA — распознавание ассемблера ARM

## Описание задачи

Ниже приведена некая функция foo(x, y):

```assembly
foo:
        mov     x6, x0
        ldr     w0, [x0]
        cmp     w1, 1
        ble     .L1
        mov     x3, 1
        mov     w2, w3
        mov     w7, w3
.L6:
        ldr     w4, [x6, x3, lsl 2]
        sub     w5, w2, #1
        add     x3, x3, 1
        cmp     w4, w0
        csinc   w2, w5, w2, ne
        cmp     w2, 0
        csel    w0, w4, w0, eq
        csel    w2, w2, w7, ne
        cmp     w1, w3
        bgt     .L6
.L1:
        ret
```

Вам нужно догадаться что это за функция и написать её на языке C.

## Решение

Здесь легко угадывается цикл по условию `cmp     w1, w3; bgt     .L6`, что означает `while (w1 > w3)`. Также в самом начале мы видим ранний выход из функции по условию `cmp     w1, 1; ble     .L1`, то есть `if (w1 <= 1)`.
Это сразу наталкивает на мысль, что `w3` - это размер массива, а инструкция `ldr     w0, [x0]`, выгружающая значение по адресу `x0`, подтверждает, что первый аргумент является указателем на массив.

Аккуратно разобрав работу с промежуточными переменными мы получаем следующий код на языке С:

```c
int foo(const int *arr, int size) {
  int w0 = *arr;
  if (size <= 1) {
    return w0;
  }
  int w2 = 1;
  for (int i = 1; i < size; ++i) {      // cmp     w1, w3; bgt     .L6
    int w4 = arr[i];                    // ldr     w4, [x6, x3, lsl 2]
    w2 = (w4 != w0) ? w2 - 1 : w2 + 1;  // csinc   w2, w5, w2, ne
    if (w2 == 0) {                      // cmp     w2, 0
      w0 = w4;                          // csel    w0, w4, w0, eq
      w2 = 1;                           // csel    w2, w2, w7, ne
    }
  }
  return w0;
}
```

По виду функции мы можем догадаться, что это - функция поиска большинства (*Boyer–Moore majority vote algorithm*), но без финальной проверки на соответствие мажорному элементу.
Переписав ее с более понятными именами переменным получаем финальный вид функции:

```c
int foo(const int *arr, int size) {
  int prev = *arr;
  if (size <= 1) {
    return prev;
  }
  int cnt = 1;
  for (int i = 1; i < size; ++i) {
    int curr = arr[i];
    cnt      = (curr != prev) ? cnt - 1 : cnt + 1;
    if (cnt == 0) {
      prev = curr;
      cnt  = 1;
    }
  }
  return prev;
}
```