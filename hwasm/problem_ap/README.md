# Problem AP — простые числа на ассемблере

## Описание задачи

Ниже приведена функция наивной проверки числа на простоту на ассемблере (Linux, 64 bit)

```assembly
// --- on entry edi = x (unsigned) ---
// --- returns 1 if prime, 0 if composite ---
start:
mov	eax, 0
cmp	edi, 1
jbe	composite
cmp	edi, 3
jbe	prime
test	dil, 1
je	composite
mov	ecx, 2

loop:

// --- Here something missing ---

jne     loop

composite:
mov     eax, 0
ret
prime:
mov     eax, 1
ret
```

К сожалению, в этом листинге чего-то не хватает, а именно нескольких ассемблерных строчек в указанном месте. Допишите их так, чтобы процедура отработала корректно.

## Решение

Для решения данной задачи напишем свою наивную проверку числа на простоту на языке С. Решение представлено в файле `problem_ap.c` и функция выглядит так:

```c
int is_prime(unsigned n) {
    if (n <= 1) return 0;
    if (n == 3) return 1;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}
```

Далее скомпилируем полученную функцию в ассемблерный код и поместим результат в файл `problem_ap.s`. Для этого выполним команду:

```bash
gcc -S -O1 -masm=intel problem_ap.c -o problem_ap.s
```

В полученном ассемблерном коде находим нашу функцию `is_prime`, она выглядит вот так:

```assembly
is_prime:
.LFB23:
	.cfi_startproc
	endbr64
	mov	eax, 0
	cmp	edi, 1
	jbe	.L1
	cmp	edi, 3
	jbe	.L6
	test	dil, 1
	je	.L7
	mov	ecx, 2
.L3:
	add	ecx, 1
	mov	eax, ecx
	imul	eax, ecx
	cmp	eax, edi
	ja	.L9
	mov	eax, edi
	mov	edx, 0
	div	ecx
	test	edx, edx
	jne	.L3
	mov	eax, 0
.L1:
	ret
.L9:
	mov	eax, 1
	ret
.L6:
	mov	eax, 1
	ret
.L7:
	mov	eax, 0
	ret
	.cfi_endproc
```

Видим, что начало полностью аналогично коду из условия, а искомый цикл представлен меткой `.L3`. Ранний выход из цикла совершается при нахождении делителя числа отличного от 1 и самого себя, то есть на метку `composite` (в нашем коде - это `.L9`).

Таким образом, в ответ пойдет следующее:

```assembly
add	ecx, 1
mov	eax, ecx
imul	eax, ecx
cmp	eax, edi
ja	prime
mov	eax, edi
mov	edx, 0
div	ecx
test	edx, edx
```