BOOT_DISK db 0
cursor_x db 0
cursor_y db 0
char_attr db 0x07

bl_msg db `Bootloader started!\n`, 0
disk_success_msg db `Kernel loaded\n`, 0
disk_error_msg db `Disk error: `, 0
prot_msg db `Entered 32-bit mode\n`, 0
disk_info_msg db `Boot disk: `, 0
