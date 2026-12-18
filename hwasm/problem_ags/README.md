# Problem AGS — распознавание вызова функции

## Описание задачи

Ниже приведена некая функция caller в System V AMD ABI, вызывающая из себя функцию callee:

```assembly
  .text
  .globl  caller
  .type caller, @function
caller:
  push  r13
  push  r12
  push  rbp
  push  rbx
  sub rsp, 8
  mov r12d, 1
  test  esi, esi
  je  .L1
  mov eax, edi
  mov ebx, esi
  mov r13d, edx
  mov edx, 0
  div r13d
  mov rbp, rdx
  mov r12d, 1
  jmp .L5
.L3:
  mov edi, ebp
  mov edx, r13d
  mov esi, ebp
  call  callee
  mov ebp, eax
  shr ebx
.L4:
  test  ebx, ebx
  je  .L1
.L5:
  test  bl, 1
  je  .L3
  mov edx, r13d
  mov esi, ebp
  mov edi, r12d
  call  callee
  mov r12d, eax
  sub ebx, 1
  jmp .L4
.L1:
  mov eax, r12d
  add rsp, 8
  pop rbx
  pop rbp
  pop r12
  pop r13
  ret
```

Вам нужно догадаться что это за функция и написать её на языке C. Ответом должна быть только `caller`, функции `main` и `callee` писать не надо.

## Решение

### 1. Общая структура функции

По прологу и эпилогу видно, что функция использует `callee-saved` регистры `rbx`, `rbp`, `r12`, `r13` и выделяет 8 байт на стеке 
(`sub rsp, 8`) — это выравнивание стека перед вызовами callee по **System V AMD64 ABI**. Сама `caller` аргументов на стеке не принимает: 
все три аргумента приходят в `edi` (`arg1`), `esi` (`arg2`), `edx` (`arg3`), а результат возвращается в `eax`.

### 2. Разбор по блокам

- Начало: ранний выход при `arg2 == 0`

```asm
test esi, esi
je .L1
```

`test esi, esi` устанавливает `ZF=1`, если `esi == 0`. `je .L1` переходит при `ZF=1`. В `.L1` возвращается `r12d`, который к этому 
моменту равен 1 (установлен инструкцией mov `r12d`, 1 до проверки). Значит:

```c
if (arg2 == 0) {
    return 1;
}
```

- Подготовка: деление с остатком

```asm
mov eax, edi      ; eax = arg1
mov ebx, esi      ; ebx = arg2 (счётчик)
mov r13d, edx     ; r13d = arg3 (модуль)
mov edx, 0        ; старшая половина делимого = 0
div r13d          ; eax = arg1 / arg3, edx = arg1 % arg3
mov rbp, rdx      ; rbp = arg1 % arg3
mov r12d, 1       ; result = 1
jmp .L5
```

`div r13d` — беззнаковое деление 64-битного `EDX:EAX` на `r13d`. После `mov edx, 0` делимое равно `arg1`, делитель — `arg3`. 
Частное в `eax` не используется, остаток в `edx` сохраняется в `rbp`. Итак:

```c
unsigned result = 1;
unsigned tmp = arg1 % arg3;
```

- Цикл: проверка младшего бита `arg2`

```asm
.L5:
  test bl, 1
  je .L3          ; если arg2 чётное → .L3
```

`test bl, 1` проверяет младший бит `bl` (младшие 8 бит `ebx`, где лежит `arg2`). `je` переходит при `ZF=1`, то есть когда 
бит равен 0 — `arg2` чётное.

- Нечётная ветка (бит = 1):

```asm
mov edx, r13d   ; arg3
mov esi, ebp    ; tmp
mov edi, r12d   ; result
call callee     ; callee(result, tmp, arg3)
mov r12d, eax   ; result = callee(...)
sub ebx, 1      ; arg2--
jmp .L4
```

- Чётная ветка (бит = 0):

```asm
.L3:
  mov edi, ebp    ; tmp
  mov edx, r13d   ; arg3
  mov esi, ebp    ; tmp
  call callee     ; callee(tmp, tmp, arg3)
  mov ebp, eax    ; tmp = callee(...)
  shr ebx         ; arg2 >>= 1
```

`shr ebx` — логический сдвиг вправо на 1 бит, то есть беззнаковое деление `arg2` на 2.

- Проверка условия цикла:

```asm
.L4:
  test ebx, ebx
  je .L1          ; если arg2 == 0 → return result
  jmp .L5
```

- Возврат:

```asm
.L1:
  mov eax, r12d   ; return result
  add rsp, 8
  pop rbx
  pop rbp
  pop r12
  pop r13
  ret
```

### 3. Итоговый алгоритм

После разбора итоговый вид функции на С принимает следующий вид:

```c
unsigned caller(unsigned arg1, unsigned arg2, unsigned arg3) {
    if (arg2 == 0) return 1;
    unsigned result = 1;
    unsigned tmp = arg1 % arg3;
    while (arg2 != 0) {
        if (arg2 & 1) {
            result = callee(result, tmp, arg3);
            arg2--;
        } else {
            tmp = callee(tmp, tmp, arg3);
            arg2 >>= 1;
        }
    }
    return result;
}
```

Функция `caller` очень похожа на "русское-крестьянское" возведение в степень по модулю, а функция `callee` судя по всему выполняет умножение по модулю.
Тогда аргументы и промежуточные переменные имеют следующий смысл:
- `arg1`: база (то что возводим в степень);
- `arg2`: показатель степени;
- `arg3`: модуль;
- `tmp`: текущая степень;
- `result`: накопитель результата.

Переписав функцию в более читаемый вид и подкорректировав имена получаем итоговый вариант функции:

```c
unsigned pow_mod(unsigned base, unsigned exp, unsigned mod) {
    if (exp == 0) {
        return 1;
    }
    unsigned result = 1;
    unsigned power = base % mod;
    while (exp != 0) {
        if (exp & 1) {
            result = callee(result, power, mod);
        }
        power = callee(power, power, mod);
        exp >>= 1;
    }
    return result;
}
```