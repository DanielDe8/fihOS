KERNEL_ADDRESS equ 0x10000
KERNEL_SEGMENT equ KERNEL_ADDRESS / 16 ; KERNEL_ADDRESS = (KERNEL_SEGMENT * 16) + offset (0)
STACK_ADDRESS equ 0x9c00

[org 0x7c00]

jmp 0:main

%include "boot/vars.asm"
%include "boot/print_mem32.asm"
%include "boot/print_bios.asm"
%include "boot/disk.asm"
%include "boot/gdt.asm"
%include "boot/protected.asm"

[bits 16]
main:
    xor ax, ax
    mov ds, ax
    mov ss, ax
    mov sp, STACK_ADDRESS
    cld

    mov [BOOT_DISK], dl

    BiosCLS

    BiosPrint bl_msg

    LoadKernel
    HandleDiskError

    ProtectedSwitch
    [bits 32]

    MemPrint prot_msg

    MemPrint disk_info_msg
    movzx eax, byte [BOOT_DISK]
    MemPrintHex eax

    call KERNEL_ADDRESS

    MemPrint prot_msg

    jmp $

times 510-($-$$) db 0
db 0x55, 0xaa