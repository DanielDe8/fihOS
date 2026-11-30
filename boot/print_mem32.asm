%macro MemPutch 1
    mov al, %1
    call putch_al
%endmacro

%macro MemPrint 1
    mov esi, %1
    call print_esi_mem
%endmacro

%macro MemPrintHex 1
    mov eax, %1
    call print_eax_hex
%endmacro

%macro MemNL 0
    call mem_nl_32
%endmacro

[bits 32]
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

print_eax_hex:
    mov edi, outstr ; output to write to
    mov esi, hexstr
    mov ecx, 8 ; 8 nibbles (= hex chars) in 32 bit reg

    hex_loop:
        rol eax, 4 ; rot left by one nibble
        mov ebx, eax ; temp
        and ebx, 0x0f ; only last nibble
        mov bl, [esi + ebx] ; hexstr[ebx]
        mov [edi], bl ; set outstr
        inc edi
        dec ecx
        jnz hex_loop

        MemPrint outstr
        ret

mem_nl_32:
    inc [cursor_y]
    mov [cursor_x], 0
    ret

hexstr db "0123456789abcdef"
outstr db "00000000", 0