bits 32
KEY_F1   equ 0x101
BUF_SIZE equ 128
BUF_MASK equ BUF_SIZE - 1
global keyboard_init
global keyboard_poll
global keyboard_read
global irq1_stub
section .rodata
sc_lower:
    db 0, 27
    db '1234567890-='
    db 8, 9
    db 'qwertyuiop[]'
    db 10, 0
    db "asdfghjkl;'`"
    db 0, '\'
    db 'zxcvbnm,./'
    db 0, '*', 0, ' '
sc_upper:
    db 0, 27
    db '!@#$%^&*()_+'
    db 8, 9
    db 'QWERTYUIOP{}'
    db 10, 0
    db 'ASDFGHJKL:"~'
    db 0, '|'
    db 'ZXCVBNM<>?'
    db 0, '*', 0, ' '
section .bss

align 4
kbd_buf   resw BUF_SIZE        
kbd_head  resb 1               
kbd_tail  resb 1             
kbd_shift resb 1
kbd_caps  resb 1
kbd_ext   resb 1               

section .text
keyboard_init:
    mov byte [kbd_head], 0
    mov byte [kbd_tail], 0
    mov byte [kbd_shift], 0
    mov byte [kbd_caps], 0
    mov byte [kbd_ext], 0
.drain:                       
    in al, 0x64
    test al, 1
    jz .done
    in al, 0x60
    jmp .drain
.done:
    ret

kbd_push:
    movzx ecx, byte [kbd_head]
    lea edx, [ecx + 1]
    and edx, BUF_MASK
    cmp dl, [kbd_tail]
    je .full
    mov [kbd_buf + ecx*2], ax
    mov [kbd_head], dl
.full:
    ret

kbd_feed:
    cmp al, 0xE0
    jne .no_prefix
    mov byte [kbd_ext], 1
    ret
.no_prefix:
    cmp byte [kbd_ext], 0
    je .normal
    mov byte [kbd_ext], 0      
    ret
.normal:
    mov bl, al
    shr bl, 7                  
    and al, 0x7F
    cmp al, 0x2A               
    je .shift
    cmp al, 0x36               
    je .shift
    cmp al, 0x3A             
    je .caps
    test bl, bl
    jnz .out                   
    cmp al, 0x3B
    jb .printable
    cmp al, 0x44
    jbe .fkey
    ret                        
.printable:
    cmp al, 0x39
    ja .out
    movzx ecx, al
    cmp byte [kbd_shift], 0
    jne .upper
    mov dl, [sc_lower + ecx]
    jmp .have_char
.upper:
    mov dl, [sc_upper + ecx]
.have_char:
    test dl, dl
    jz .out
    cmp byte [kbd_caps], 0
    je .push_char
    mov dh, dl                 
    or dh, 0x20
    cmp dh, 'a'
    jb .push_char
    cmp dh, 'z'
    ja .push_char
    xor dl, 0x20
.push_char:
    movzx eax, dl
    call kbd_push
.out:
    ret
.shift:
    xor bl, 1                  
    mov [kbd_shift], bl
    ret
.caps:
    test bl, bl
    jnz .out
    xor byte [kbd_caps], 1
    ret
.fkey:
    movzx eax, al
    add eax, KEY_F1 - 0x3B
    call kbd_push
    ret

irq1_stub:
    pushad
    cld
    in al, 0x60
    call kbd_feed
    mov al, 0x20              
    out 0x20, al
    popad
    iretd

keyboard_poll:
    movzx ecx, byte [kbd_tail]
    cmp cl, [kbd_head]
    je .empty
    movzx eax, word [kbd_buf + ecx*2]
    inc ecx
    and ecx, BUF_MASK
    mov [kbd_tail], cl
    ret
.empty:
    mov eax, -1
    ret

keyboard_read:
.again:
    cli
    call keyboard_poll
    cmp eax, -1
    jne .got
    sti
    hlt                      
    jmp .again
.got:
    sti
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
