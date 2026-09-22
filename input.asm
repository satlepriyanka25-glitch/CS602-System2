section .data
    a dd 10
    b dd 20
    c db 30
    d dw 40
    msg db "Subtraction of %d and %d is %d",10,0

main:
    mov eax,dword[a]
    mov ebx,dword[b]
    sub eax,ebx
    mov dword[c],eax

    push dword[c]
    push dword[b]
    push dword[a]
    push msgf
    add esp,16
    ret
