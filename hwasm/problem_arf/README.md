# Problem ARF — распознавание floating point функции

## Описание задачи

Ниже приведена некая функция `foo`:

```assembly
  .globl  foo
  .type foo, @function
foo:
  mov       edi, edi
  pxor      xmm1, xmm1
  sub       rsp, 24
  cvtsi2sd  xmm1, rdi
  movapd    xmm0, xmm1
  movsd     QWORD PTR [rsp], xmm1
  call      log
  movsd     QWORD PTR [rsp+8], xmm0
  movsd     xmm0, QWORD PTR [rsp]
  call      log
  call      log
  addsd     xmm0, QWORD PTR [rsp+8]
  mulsd     xmm0, QWORD PTR [rsp]
  call      round
  add       rsp, 24
  cvttsd2si rax, xmm0
  ret
```

Вам нужно догадаться что это за функция и написать её на языке C.

## Решение

Вначале мы видим подготовительные инструкции обнуления регистров:
```assembly
  mov edi, edi     # обнуляет старшие 32 бита регистра rdi
  pxor xmm1, xmm1  # целиком обнуляет 128-битный регистр xmm1
```

Это делается для корректного проведения последующей конвертации в инструкции `cvtsi2sd`:
```assembly
  cvtsi2sd  xmm1, rdi  # Convert Signed Integer to Scalar Double Precision Floating-Point Value
```

Таким образом мы получаем в младших 64 битах регистра `xmm1` значение `edi`, преобразованное к типу `double`, а в старших - нули.

Далее происходит первый вызов функции `log`:
```assembly
  sub       rsp, 24                # выделели место на стеке (стек при этом выровнен)
  cvtsi2sd  xmm1, rdi              # конвертация: double xmm1 = (double) iarg1;
  movapd    xmm0, xmm1             # сохранили результат конвертации в xmm0 для передачи в log
  movsd     QWORD PTR [rsp], xmm1  # сохранили результат конвертации на стек в *rsp
  call      log                    # xmm0 = log(iarg1); т.к. до вызова положили xmm1 в xmm0
```

После этого набора инструкций мы фактически имеет результат вызова функции `log` от первого целочисленного аргумента функции 
(судя по всему единственного аргумента) в регистре `xmm0`, то есть следующий код на С:
```c
int foo(int iarg1) {
  double xmm1 = (double) iarg1;
  double xmm0 = log(xmm1);
  ...
}
```

Далее идет сохранение промежуточных результатов:
```assembly
  movsd     QWORD PTR [rsp+8], xmm0  # *(rsp + 8) = xmm0;
  movsd     xmm0, QWORD PTR [rsp]    # xmm0 = *rsp; фактически - xmm1, то есть (double) iarg1
```

Далее идут два последовательных вызова функции `log`:
```assembly
  call      log  # xmm0 = log(xmm0) = log((double) iarg1)
  call      log  # xmm0 = log(xmm0) = log(log(xmm0)) = log(log((double) iarg1))
```

Затем мы складываем результат двойного логарифма с одинарным, так как в `*(rsp + 8)` заранее сохранили результат первого.
Полученную сумму умножаем на входной аргумент (конвертированный в `double` и сохраненный в `*rsp`). Результат всех этих операций хранится в `xmm0`.
```assembly
  addsd     xmm0, QWORD PTR [rsp+8]  # Add Scalar Double Precision Floating-Point Values
  mulsd     xmm0, QWORD PTR [rsp]    # Multiply Scalar Double Precision Floating-Point Value
```

Далее мы округляем полученный результат вызовом функции `round`, восстанавливаем стек, преобразовываем результат округления к `int` и возвращаем полученное значение из функции:
```assembly
  call      round      # xmm0 = round(xmm0) = round(...)
  add       rsp, 24    # 
  cvttsd2si rax, xmm0  # Convert With Truncation Scalar Double Precision Floating-Point Value to Signed Integer
  ret                  # return rax
```

В итоге функция на языке `С` с учетом правильно выбранных типов принимает следующий вид:
```c
long foo(unsigned iarg1) {
    double darg1 = (double) iarg1;
    double l1 = log(darg1);
    double l2 = log(log(darg1));
    l1 += l2;
    l1 *= darg1;
    double rl = round(l1);
    long result = (long) rl;
    return result;
}
```

Или в более компактном виде:
```c
long foo(unsigned x) {
  return round((log(log(x)) + log(x)) * x);
}
```

Это функция для ограничения n-го простого числа, может использоваться для вычисления размера решета Эратосфена (но не для малых `n`).