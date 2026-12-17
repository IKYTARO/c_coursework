	.file	"problem_ap.c"
	.intel_syntax noprefix
	.text
	.globl	is_prime
	.type	is_prime, @function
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
.LFE23:
	.size	is_prime, .-is_prime
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC0:
	.string	"%d"
.LC1:
	.string	"Wrong input\n"
.LC2:
	.string	"%d\n"
	.text
	.globl	main
	.type	main, @function
main:
.LFB24:
	.cfi_startproc
	endbr64
	sub	rsp, 24
	.cfi_def_cfa_offset 32
	mov	rax, QWORD PTR fs:40
	mov	QWORD PTR 8[rsp], rax
	xor	eax, eax
	lea	rsi, 4[rsp]
	lea	rdi, .LC0[rip]
	call	__isoc99_scanf@PLT
	cmp	eax, 1
	je	.L11
	mov	rcx, QWORD PTR stderr[rip]
	mov	edx, 12
	mov	esi, 1
	lea	rdi, .LC1[rip]
	call	fwrite@PLT
.L12:
	mov	rax, QWORD PTR 8[rsp]
	sub	rax, QWORD PTR fs:40
	jne	.L15
	mov	eax, 0
	add	rsp, 24
	.cfi_remember_state
	.cfi_def_cfa_offset 8
	ret
.L11:
	.cfi_restore_state
	mov	edi, DWORD PTR 4[rsp]
	call	is_prime
	mov	edx, eax
	lea	rsi, .LC2[rip]
	mov	edi, 1
	mov	eax, 0
	call	__printf_chk@PLT
	jmp	.L12
.L15:
	call	__stack_chk_fail@PLT
	.cfi_endproc
.LFE24:
	.size	main, .-main
	.ident	"GCC: (Ubuntu 11.4.0-1ubuntu1~22.04.3) 11.4.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	1f - 0f
	.long	4f - 1f
	.long	5
0:
	.string	"GNU"
1:
	.align 8
	.long	0xc0000002
	.long	3f - 2f
2:
	.long	0x3
3:
	.align 8
4:
