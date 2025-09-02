section .text
global ft_strdup
extern malloc
extern ft_strlen
extern ft_strcpy
extern __errno_location

ft_strdup:
    test rdi, rdi
    jz .null_error
    
    push rdi
    call ft_strlen
    inc rax
    mov rdi, rax
    call malloc wrt ..plt
    test rax, rax
    jz .malloc_error
    
    pop rsi
    mov rdi, rax
    push rax
    call ft_strcpy
    pop rax
    ret
    
.malloc_error:
    pop rdi             ; clean stack
    call __errno_location wrt ..plt
    mov dword [rax], 12 ; ENOMEM
    xor rax, rax        ; return NULL
    ret
    
.null_error:
    call __errno_location wrt ..plt
    mov dword [rax], 22 ; EINVAL
    xor rax, rax        ; return NULL
    ret

section .note.GNU-stack noalloc noexec nowrite progbits