gdt_start:
    dq 0 ; null descriptor - 8 bytes
gdt_code:
    dw 0xffff ; 16 bits of limit
    dw 0 ; 16 bits of base
    db 0 ; 8 bits of base
    db 10011010b ; flags
    db 11001111b ; other flags (4 bits) + last 4 bits of limit
    db 0 ; last 8 bits of base
gdt_data:
    dw 0xffff ; 16 bits of limit
    dw 0 ; 16 bits of base
    db 0 ; 8 bits of base
    db 10010010b ; flags
    db 11001111b ; other flags (4 bits) + last 4 bits of limit
    db 0 ; last 8 bits of base
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1 ; size
    dd gdt_start

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start