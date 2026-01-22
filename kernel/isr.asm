global keyboard_handler
extern keyboard_handler_c

keyboard_handler:
    pusha
    call keyboard_handler_c
    mov al, 0x20
    out 0x20, al
    popa
    iretd
