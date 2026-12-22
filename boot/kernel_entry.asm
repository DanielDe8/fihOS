[bits 32]

[extern kmain]

global kernel_entry

kernel_entry:
    call kmain
    jmp $