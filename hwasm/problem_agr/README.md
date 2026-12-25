# Problem AGR — распознавание функции на RISC-V

## Описание задачи

Ниже приведена некая функция f(x, y, z):

```assembly
foo:
        slli    a5,a1,32
        srli    t4,a5,30
        add     t4,a0,t4
        lw      t3,0(t4)
        mv      a6,a0
        sext.w  a7,a2
        bgeu    a1,a2,.L7
        slli    t1,a7,2
        add     a5,a0,t1
        mv      a4,a7
.L6:
        lw      a3,0(a5)
        add     a2,a6,t1
        addiw   a4,a4,-1
        ble     a3,t3,.L5
        lw      a0,0(a2)
        addiw   a7,a7,-1
        sw      a3,0(a2)
        sw      a0,0(a5)
        slli    t1,a7,2
.L5:
        addi    a5,a5,-4
        bltu    a1,a4,.L6
        lw      t3,0(t4)
        add     a6,a6,t1
        lw      a5,0(a6)
        sw      t3,0(a6)
        sext.w  a0,a7
        sw      a5,0(t4)
        ret
.L7:
        slli    t1,a7,2
        add     a6,a6,t1
        lw      a5,0(a6)
        sw      t3,0(a6)
        mv      a0,a2
        sw      a5,0(t4)
        ret
```

Вам нужно догадаться что это за функция и написать её на языке C.

## Решение

Не разбивая код на отдельные кусочки пройдемся последовательно по каждой инструкции:

```assembly
foo:
        slli    a5,a1,32   // a5 = a1 << 32 = y << 32;
        srli    t4,a5,30   // t4 = a5 >> 30 = (y << 32) >> 30 = y << 2;
        add     t4,a0,t4   // t4 = a0 + t4 = x + (y << 2);
        lw      t3,0(t4)   // t3 = *(t4) = *(x + (y << 2)) = x[y];
        mv      a6,a0      // a6 = a0 = x;
        sext.w  a7,a2      // a7 = z;
        bgeu    a1,a2,.L7  // if (y >= z) goto .L7;
        slli    t1,a7,2    // t1 = a7 << 2 = z << 2;
        add     a5,a0,t1   // a5 = a0 + t1 = x + (z << 2);
        mv      a4,a7      // a4 = a7 = z;
.L6:
        lw      a3,0(a5)   // a3 = *(a5) = x[z];
        add     a2,a6,t1   // a2 = a6 + t1 = x + (z << 2);
        addiw   a4,a4,-1   // a4--;
        ble     a3,t3,.L5  // if (x[z] <= x[y]) goto .L5;
        lw      a0,0(a2)   // a0 = *(a2); x = x + (z << 2);
        addiw   a7,a7,-1   // a7--;
        sw      a3,0(a2)   // *a2 = a3; *a2 = x[z];
        sw      a0,0(a5)   // *a5 = a0; *a5 = x[z];
        slli    t1,a7,2    // t1 = a7 << 2;
.L5:
        addi    a5,a5,-4   // a5 -= 4;
        bltu    a1,a4,.L6  // if (y < a4) goto .L6;
        lw      t3,0(t4)   // t3 = *t4 = x[y];
        add     a6,a6,t1   // a6 = a6 + t1 = x + (a7 << 2);
        lw      a5,0(a6)   // a5 = *a6 = x[a7];
        sw      t3,0(a6)   // *a6 = t3 = x[y];
        sext.w  a0,a7      // a0 = a7;
        sw      a5,0(t4)   // *t4 = a5 = x[a7];
        ret                // return a0;
.L7:
        slli    t1,a7,2    // t1 = a7 << 2 = z << 2;
        add     a6,a6,t1   // a6 = a6 + t1 = x + (z << 2);
        lw      a5,0(a6)   // a5 = *(a6) = x[z];
        sw      t3,0(a6)   // *a6 = t3 = x[y];
        mv      a0,a2      // a0 = a2 = z;
        sw      a5,0(t4)   // *t4 = a5 = x[z];
        ret                // return a0;
```

По операциям загрузки значения по адресу можем догадаться о сигнатуре функции:

```c
int foo(int *arr, int start, int last);
```

По метке `.L7` мы понимаем, что набор инструкций по вычислению адресов и последующей загрузке и записи значения по адресу
на самом деле является обменом значений элементов массива `arr`:

```assembly
        add     a6,a6,t1   // a6 = a6 + t1 = x + (z << 2);
        ...
        sw      t3,0(a6)   // *a6 = t3 = x[y];
```

```assembly
        add     t4,a0,t4   // t4 = a0 + t4 = x + (y << 2);
        ...
        sw      a5,0(t4)   // *t4 = a5 = x[z];
```

Поэтому ранний выход из функции по метке `.L7` выглядит вот так на С:

```c
if (start >= last) {
  int tmp = arr[last];
  arr[last] = arr[start];
  arr[start] = tmp;
  return last;
}
```

Такой `swap` мы можем наблюдать и на метках `.L6` и `.L5`, поэтому вынесем его сразу в отдельную функцию:

```c
void swap(int *arr, int a, int b) {
  int tmp = arr[a];
  arr[a] = arr[b];
  arr[b] = tmp;
}
```

Тогда функция `foo` примет следующий вид:

```c
int foo(int *arr, int start, int last) {
  if (start >= last) {
    swap(arr, start, last);
    return last;
  }
  int r = last;
  for (int i = last; i > start; --i) {
    if (arr[i] <= arr[start]) {
      continue;
    }
    swap(arr, i, r--);
  }
  swap(arr, start, r);
  return r;
}
```

Данная функция делает partitioning для qsort и возвращает номер pivoting element.