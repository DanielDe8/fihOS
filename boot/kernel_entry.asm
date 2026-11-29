[bits 32]

[extern kmain]

jmp main

putch_al: ; prints char in AL
    mov ah, byte [char_attr]
    mov ecx, eax ; char + attr -> cx

    movzx eax, byte [cursor_y]
    mov edx, 160 ; 80 columns times 2 because of attr
    mul edx
    movzx ebx, byte [cursor_x]
    shl ebx, 1 ; times 2 because of attr

    mov edi, 0xb8000 ; vga text memory address
    add edi, eax ; + y offset
    add edi, ebx ; + x offset

    mov ax, cx ; restore char + attr from cx
    mov word [ds:edi], ax ; ax -> [ds:edi]; ds = data segment, edi = vga mem + offset
    inc byte [cursor_x]

    ret

print_esi_mem:
    char_loop_mem:
        lodsb

        or al, al ; check if al=0
        jz end_mem

        cmp al, `\n`
        je print_nl_mem
        
        call putch_al
        jmp char_loop_mem

    print_nl_mem:
        call mem_nl_32
        jmp char_loop_mem

    end_mem:
        ret

mem_nl_32:
    inc [cursor_y]
    mov [cursor_x], 0
    ret


cursor_x db 0
cursor_y db 4
char_attr db 0x07
msg db `KERNEL ENTRY!\n`, 0

main:
    mov esi, msg
    call print_esi_mem

    call kmain
    jmp $