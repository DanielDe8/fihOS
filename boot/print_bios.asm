%macro BiosPrint 1
    mov si, %1
    call print_si_bios
%endmacro

%macro BiosPutch 1
    inc byte [cursor_x]

    mov ah, 0x0e
    mov al, %1
    int 0x10
%endmacro

%macro BiosCLS 0
    mov ah, 0x00
    mov al, 0x03
    int 0x10
%endmacro

%macro BiosNL 0
    call nl_16
    call sync_cursor
%endmacro

[bits 16]
print_si_bios:
    mov ah, 0x0e

    char_loop_bios:
        lodsb
        
        or al, al ; check if al=0
        jz end_bios

        cmp al, `\n`
        je print_nl_bios
        
        int 0x10
        inc byte [cursor_x]
        jmp char_loop_bios

    print_nl_bios:
        BiosNL
        jmp char_loop_bios

    end_bios:
        ret

nl_16:
    inc [cursor_y]
    mov [cursor_x], 0
    ret

sync_cursor:
    mov dl, [cursor_x]
    mov dh, [cursor_y]
    mov bh, 0 ; display page
    mov ah, 0x02
    int 0x10

    ret