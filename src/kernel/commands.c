#include "commands.h"

#include "lib/types.h"
#include "lib/stdio.h"
#include "kernel/console.h"
#include "kernel/shell.h"

const char* command_strings[] = {
    "help",
    "echo",
    "status"
};

uint8_t (*command_functions[])(size_t, char**) = {
    &cmd_help,
    &cmd_echo,
    &cmd_status
};

const size_t command_count = sizeof(command_strings) / sizeof(const char*);

uint8_t cmd_help(size_t argc, char** args) {
    (void) argc;
    (void) args;

    printf("no help for you lil bro\n");

    return 0;
}

uint8_t cmd_echo(size_t argc, char** args) {
    for (size_t i = 1; i < argc; i++) {
        puts(args[i]);
        putch(' ');
    }
    console_newline();

    return 0;
}

uint8_t cmd_status(size_t argc, char** args) {
    (void) argc;
    (void) args;

    printf("%u\n", shell_status_code);

    return 0;
}