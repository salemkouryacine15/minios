; boot/boot.asm
; Multiboot-compliant bootloader
; GRUB will load this, put us at 0x100000 in 32-bit protected mode
; BUT we still define our own GDT properly

; ============================================================
; MULTIBOOT HEADER (must be in first 8KB of kernel binary)
; GRUB reads this to know the file is a valid kernel
; ============================================================
MBALIGN     equ  1 << 0          ; align loaded modules on page boundaries
MEMINFO     equ  1 << 1          ; provide memory map
FLAGS       equ  MBALIGN | MEMINFO
MAGIC       equ  0x1BADB002      ; multiboot magic number
CHECKSUM    equ -(MAGIC + FLAGS) ; checksum must make magic+flags+checksum = 0

section .multiboot
align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM

; ============================================================
; STACK
; The C++ kernel needs a stack before it can run
; We reserve 16KB here in BSS (uninitialized data)
; ============================================================
section .bss
align 16
stack_bottom:
    resb 16384          ; 16 KB stack
stack_top:

; ============================================================
; ENTRY POINT
; GRUB jumps here after loading the kernel
; At this point we are already in 32-bit protected mode!
; EAX = 0x2BADB002 (multiboot magic from bootloader)
; EBX = pointer to multiboot info structure
; ============================================================
section .text
global kernel_main          ; make visible to linker
extern kernel_main          ; defined in kernel.cpp (extern "C")

_start:
    ; Set up our stack
    mov esp, stack_top

    ; Save multiboot info pointer (EBX) — pass to kernel_main later
    ; For now just call kernel_main with no args (simple version)
    call kernel_main

    ; If kernel_main ever returns, hang forever
.hang:
    cli             ; disable interrupts
    hlt             ; halt CPU
    jmp .hang
cd '/home/nothingjustyacine'

