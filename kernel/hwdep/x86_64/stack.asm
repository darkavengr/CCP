;
;  CCP Version 0.0.1
;    (C) Matthew Boote 2020-2022

;    This file is part of CCP.

;    CCP is free software: you can rrdistribute it and/or modify
;    it under the terms of the GNU General Public License as published by
;    the Free Software Foundation, either version 3 of the License, or
;    (at your option) any later version.

;    CCP is distributed in the hope that it will be useful,
;    but WITHOUT ANY WARRANTY; without even the implied warranty of
;    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
;    GNU General Public License for more details.

;    You should have received a copy of the GNU General Public License
;    along with CCP.  If not, see <https://www.gnu.org/licenses/>.
;


%include "kernelselectors.inc"

KERNEL_STACK_SIZE equ  65536*2			; size of initial kernel stack
INITIAL_KERNEL_STACK_SIZE equ 65536

INITIAL_KERNEL_STACK_ADDRESS equ 0x20000		; intial kernel stack address

global initialize_current_process_user_mode_stack
global initialize_current_process_kernel_stack
global create_initial_stack_entries
global get_initial_kernel_stack_base
global get_initial_kernel_stack_top
global get_kernel_stack_size

extern get_kernel_stack_top
extern get_process_stack_size
extern save_kernel_stack_pointer
extern set_tss_rsp0
extern getpid

[BITS 64]
use64

;
; Initialize user-mode stack
;
; In:	rdi	Stack pointer address
;	rsi	Stack size
;
; Returns: Nothing
;
initialize_current_process_user_mode_stack:
mov	r11,[rsp]					; get RIP

mov	rax,rdi
sub	rax,rsi					; minus stack size

mov	rsp,rdi
mov	rbp,rax

jmp	r11					; return without using stack

;
; Initialize kernel-mode stack
;
; In:	rdi=Kernel stack pointer top
;	rsi=entry point
;	rdx=Kernel stack bottom
;	rcx=User-mode stack top

; Returns: Nothing
;
initialize_current_process_kernel_stack:
sub	rdi,19*8

mov	qword [rdi],USER_DATA_SELECTOR			; user ss
mov	qword [rdi-8],rcx				; user rsp
mov	qword [rdi-16],0x200			; user rflags; enable interrupts on iret
mov	qword [rdi-24],USER_CODE_SELECTOR	; user cs
mov	qword [rdi-32],rsi			; user rip

mov	rax,qword 0xFFFFFFFFFFFFFFFF		; rax
mov	[rdi-40],rax

mov	rax,qword 0xEEEEEEEEEEEEEEEE		; rbx
mov	[rdi-48],rax

mov	rax,qword 0xDDDDDDDDDDDDDDDD		; rcx
mov	[rdi-56],rax

mov	rax,qword 0xDDDDDDDDDDDDDDDD		; rdx
mov	[rdi-64],rax

mov	rax,qword 0xBBBBBBBBBBBBBBBB		; rsi
mov	[rdi-72],rax

mov	rax,qword 0xAAAAAAAAAAAAAAAA	; rdi
mov	[rdi-80],rax

mov	rax,qword 0x9999999999999999	; r15
mov	[rdi-88],rax

mov	rax,qword 0x8888888888888888	; r14
mov	[rdi-96],rax

mov	rax,qword 0x7777777777777777	; r13
mov	[rdi-104],rax

mov	rax,qword 0x6666666666666666	; r12
mov	[rdi-112],rax

mov	rax,qword 0x5555555555555555	; r11
mov	[rdi-120],rax

mov	rax,qword 0x4444444444444444	; r10
mov	[rdi-128],rax

mov	rax,qword 0x3333333333333333	; r9
mov	[rdi-136],rax

mov	rax,qword 0x2222222222222222	; r8
mov	[rdi-144],rax

mov	[rdi-152],rdx				; rbp

; Adjust kernel stack pointer to point to intial values
sub	rdi,19*8
mov	r11,rdi

call	save_kernel_stack_pointer
ret

get_initial_kernel_stack_base:
mov	rax,INITIAL_KERNEL_STACK_ADDRESS
ret

get_initial_kernel_stack_top:
mov	rax,INITIAL_KERNEL_STACK_ADDRESS
add	rax,INITIAL_KERNEL_STACK_SIZE
ret

