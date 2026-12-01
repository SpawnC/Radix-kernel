bits 32
MB_MAGIC    equ 0x1BADB002
MB_FLAGS    equ 0x00000003          
MB_CHECKSUM equ -(MB_MAGIC + MB_FLAGS)
section .multiboot
align 4
    dd MB_MAGIC
    dd MB_FLAGS
    dd MB_CHECKSUM
section .text
global start
extern kernel_main
start:
    cli
    mov esp, stack_top
    push ebx                       
    push eax                       
    call kernel_main
.hang:
    cli
    hlt
    jmp .hang
section .bss
align 16
stack_bottom:
    resb 16384
stack_top:
section .note.GNU-stack noalloc noexec nowrite progbits
