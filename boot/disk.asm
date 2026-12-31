%include "out/boot/kernel_sectors.asm"

%macro LoadKernel 0
    mov ax, KERNEL_SEGMENT
    mov es, ax ; segment = KERNEL_SEGMENT
    xor bx, bx ; offset = 0

    mov al, KERNEL_SECTORS ; read x sectors
    mov ah, 0x02 ; read sectors function
    mov ch, 0 ; cylinder 0
    mov cl, 2 ; start from sector 2
    mov dh, 0 ; head 0
    mov dl, [BOOT_DISK]
    int 0x13
%endmacro

%macro HandleDiskError 0
    jnc %%no_error ; carry = error
    BiosPrint disk_error_msg
    BiosNL
    jmp %%end

    %%no_error:
        BiosPrint disk_success_msg
        jmp %%end

    %%end:
%endmacro