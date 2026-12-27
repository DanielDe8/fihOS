#include "commands.h"

#include "lib/types.h"
#include "lib/stdio.h"
#include "kernel/console.h"
#include "kernel/shell.h"
#include "kernel/brainfuck.h"
#include "drivers/disk.h"
#include "drivers/pit.h"
#include "cpu/io.h"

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
    console_newline();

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
    console_newline();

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

    console_clear();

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
    console_newline();

    return 0;
}