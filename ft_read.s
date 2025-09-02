section .text
global ft_read
extern __errno_location

ft_read:
    mov rax, 0          ; syscall number for read
    syscall
    cmp rax, 0          ; check if return < 0 (error)
    jl .error
    ret                 ; success, return number of bytes read
    
.error:
    neg rax             ; make error code positive
    push rax            ; save error code
    call __errno_location wrt ..plt
    pop rdx             ; get error code back
    mov dword [rax], edx ; store error code in errno (errno is int = 4 bytes)
    mov rax, -1         ; return -1 to indicate error
    ret

section .note.GNU-stack noalloc noexec nowrite progbits