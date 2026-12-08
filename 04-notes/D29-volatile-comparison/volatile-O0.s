	.cpu cortex-m4
	.arch armv7e-m
	.fpu softvfp
	.eabi_attribute 20, 1
	.eabi_attribute 21, 1
	.eabi_attribute 23, 3
	.eabi_attribute 24, 1
	.eabi_attribute 25, 1
	.eabi_attribute 26, 1
	.eabi_attribute 30, 6
	.eabi_attribute 34, 1
	.eabi_attribute 18, 4
	.file	"volatile.c"
	.text
	.global	notice
	.bss
	.align	2
	.type	notice, %object
	.size	notice, 4
notice:
	.space	4
	.text
	.align	1
	.global	wait_notice
	.syntax unified
	.thumb
	.thumb_func
	.type	wait_notice, %function
wait_notice:
	@ args = 0, pretend = 0, frame = 0
	@ frame_needed = 1, uses_anonymous_args = 0
	@ link register save eliminated.
	push	{r7}
	add	r7, sp, #0
	nop
.L2:
	ldr	r3, .L3
	ldr	r3, [r3]
	cmp	r3, #0
	beq	.L2
	nop
	nop
	mov	sp, r7
	@ sp needed
	pop	{r7}
	bx	lr
.L4:
	.align	2
.L3:
	.word	notice
	.size	wait_notice, .-wait_notice
	.ident	"GCC: (Arm GNU Toolchain 15.2.Rel1 (Build arm-15.86)) 15.2.1 20251203"
