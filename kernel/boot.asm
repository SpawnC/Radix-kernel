bits 32
section .text
global start
extern kernel_main
start: lea esp,[stack_top]; call kernel_main; cli; jmp $
section .bss
resb 8192
stack_top:
