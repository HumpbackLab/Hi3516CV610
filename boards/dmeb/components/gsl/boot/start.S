/*
 * Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <platform.h>

.globl _start
.globl	sm_vect_table
.globl	reset_vect_table
_start:
	b       reset

/*
 *************************************************************************
 *
 * Interrupt handling
 *
 *************************************************************************
 */
soft_reset:
	/* reset */
	b       .

.balignl 32, 0xdeadbeef
reset_vect_table:
b	.		/* Reset			*/
b	.		/* Undefined instruction	*/
b	boot		/* Secure monitor call	TODO	*/
b	.		/* Prefetch abort		*/
b	.		/* Data abort			*/
b	.		/* Reserved			*/
b	.		/* IRQ				*/
b	.		/* FIQ				*/


.balignl 32, 0xdeadbeef
sm_vect_table:
b	.		/* Reset			*/
b	.		/* Undefined instruction	*/
b	handle_smc	/* Secure monitor call	TODO	*/
b	.		/* Prefetch abort		*/
b	.		/* Data abort			*/
b	.		/* Reserved			*/
b	.		/* IRQ				*/
b	.		/* FIQ				*/

.balignl 16, 0xdeadbeef

.macro read_mvbar reg
mrc p15, 0, \reg, c12, c0, 1
.endm

.macro write_mvbar reg
mcr p15, 0, \reg, c12, c0, 1
.endm


reset:
	ldr	r0, =reset_vect_table
	write_mvbar r0
	smc #0
boot:
dbg_ctl:
boot_core_check:
	/* set stack to sram */
	ldr     r0, =STACK_ADDR
	mov     sp, r0
	
	/* clear_bss */
	ldr r0, =__bss_start
	mov r1, #0
	ldr r2, =__bss_end
	subs r2, r2, r0
	bl clear_data

	ldr	r0, =sm_vect_table
	write_mvbar r0

	/********add here******/
	bl main_entry

clear_data:
	add r2, r0, r2
	mov r3, #0x4

clear_data_loop:
	str r1, [r0]
	adds r0, r0, r3
	cmp r0, r2
	blt clear_data_loop
	bx lr
