#include "commands.h"

#include <types.h>
#include <stdio.h>
#include "drivers/tty.h"
#include "drivers/disk.h"
#include "drivers/pit.h"
#include "fs/fs.h"
#include "cpu/io.h"
#include "programs/shell.h"
#include "programs/brainfuck.h"

const char* command_strings[] = {
    "help",
    "echo",
    "status",
    "bf",
    "bfreset",
    "bfrst",
    "clear",
    "cls",
    "sleep",
    "disklist",
    "lsof",
    "cat"
};

uint8_t (*command_functions[])(size_t, char**) = {
    &cmd_help,
    &cmd_echo,
    &cmd_status,
    &cmd_brainfuck,
    &cmd_brainfuck_reset,
    &cmd_brainfuck_reset,
    &cmd_clear,
    &cmd_clear,
    &cmd_sleep,
    &cmd_disklist,
    &cmd_lsof,
    &cmd_cat
};

const size_t command_count = sizeof(command_strings) / sizeof(const char*);

uint8_t cmd_help(size_t argc, char** argv) {
    (void) argc;
    (void) argv;

    printf("no help for you lil bro\n");

    return 0;
}

uint8_t cmd_echo(size_t argc, char** argv) {
    for (size_t i = 1; i < argc; i++) {
        puts(argv[i]);
        putch(' ');
    }
    tty_newline();

    return 0;
}

uint8_t cmd_status(size_t argc, char** argv) {
    (void) argc;
    (void) argv;

    printf("%u\n", shell_status_code);

    return 0;
}

uint8_t cmd_brainfuck(size_t argc, char** argv) {
    for (size_t i = 1; i < argc; i++) {
        uint8_t ret_code = bf_exec_str(argv[i]);
        if (ret_code != 0) return ret_code;
    }
    tty_newline();

    return 0;
}

uint8_t cmd_brainfuck_reset(size_t argc, char** argv) {
    (void) argc;
    (void) argv;

    bf_reset();

    return 0;
}

uint8_t cmd_clear(size_t argc, char** argv) {
    (void) argc;
    (void) argv;

    tty_clear();

    return 0;
}

uint8_t cmd_sleep(size_t argc, char** argv) {
    (void) argv;

    uint32_t start_milis = pit_milis;

    if (argc < 2) return 1;

    while (pit_milis - start_milis < 1000) { // TODO: argv parsing (no atoi yet)
        hlt();
    }

    return 0;
}

uint8_t cmd_disklist(size_t argc, char** argv) {
    (void) argc;
    (void) argv;

    disk_list();
    tty_newline();

    return 0;
}

uint8_t cmd_lsof(size_t argc, char** argv) {
    (void) argc;
    (void) argv;

    for (size_t fd = 0; fd < FS_MAX_FILES; fd++) {
        fs_file_t* file = &fs_files[fd];
        if (!file->present) continue;

        printf("%d: [VOL %s] %s", fd, file->volume->label, file->volume->mountpoint);
        tty_write(file->path, file->path_len);
        tty_newline();
    }

    tty_newline();

    return 0;
}

static char cat_buf[513];
uint8_t cmd_cat(size_t argc, char** argv) {
    if (argc < 2) return 1;

    ssize_t fd = fs_open(argv[1]);
    if (fd < 0) {
        printf("Open failed: %d\n", fd);
        return 1;
    }

    ssize_t read = fs_read(fd, cat_buf, 512);
    if (read < 0) {
        printf("Read failed: %d\n", read);
        fs_close(fd);
        return 1;
    }

    tty_write(cat_buf, read);
    fs_close(fd);

    return 0;
}