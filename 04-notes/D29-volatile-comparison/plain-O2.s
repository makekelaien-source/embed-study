	.cpu cortex-m4
	.arch armv7e-m
	.fpu softvfp
	.eabi_attribute 20, 1
	.eabi_attribute 21, 1
	.eabi_attribute 23, 3
	.eabi_attribute 24, 1
	.eabi_attribute 25, 1
	.eabi_attribute 26, 1
	.eabi_attribute 30, 2
	.eabi_attribute 34, 1
	.eabi_attribute 18, 4
	.file	"plain.c"
	.text
	.align	1
	.p2align 2,,3
	.global	wait_notice
	.syntax unified
	.thumb
	.thumb_func
	.type	wait_notice, %function
wait_notice:
	@ args = 0, pretend = 0, frame = 0
	@ frame_needed = 0, uses_anonymous_args = 0
	@ link register save eliminated.
	ldr	r3, .L5
	ldr	r3, [r3]
	cbz	r3, .L3
	bx	lr
.L3:
	b	.L3
.L6:
	.align	2
.L5:
	.word	.LANCHOR0
	.size	wait_notice, .-wait_notice
	.global	notice
	.bss
	.align	2
	.set	.LANCHOR0,. + 0
	.type	notice, %object
	.size	notice, 4
notice:
	.space	4
	.ident	"GCC: (Arm GNU Toolchain 15.2.Rel1 (Build arm-15.86)) 15.2.1 20251203"
