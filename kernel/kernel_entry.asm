[bits 32]

[extern kmain]

global kernel_entry

kernel_entry:
    mov esp, 0x10000

    call kmain
    jmp $