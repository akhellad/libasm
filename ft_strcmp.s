section .text
global ft_strcmp

ft_strcmp:
    xor rcx, rcx
    
.loop:
    mov al, [rdi + rcx]
    mov bl, [rsi + rcx]
    cmp al, bl
    jne .diff
    test al, al
    jz .equal
    inc rcx
    jmp .loop
    
.diff:
    cmp al, bl
    jl .less
    mov rax, 1
    ret
    
.less:
    mov rax, -1
    ret
    
.equal:
    xor rax, rax
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
