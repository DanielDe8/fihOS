%macro ProtectedSwitch 0
    cli
    lgdt [gdt_descriptor]

    mov eax, cr0 ; set last bit of cr0 to 1 -> switch to 32-bit mode
    or eax, 1
    mov cr0, eax

    jmp CODE_SEG:protected_init

    [bits 32]
    protected_init:
        mov ax, DATA_SEG
        mov ds, ax
        mov es, ax
        mov fs, ax
        mov gs, ax
        mov ss, ax

        mov esp, STACK_ADDRESS
        ; continue in protected mode
%endmacro