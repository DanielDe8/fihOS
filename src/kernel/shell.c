#include "shell.h"

#include "lib/stdio.h"
#include "lib/string.h"
#include "kernel/console.h"
#include "kernel/commands.h"
#include "drivers/vga_attr.h"

uint8_t shell_status_code = 0;

void shell_loop() {
    char input_buffer[SHELL_INP_BUFSIZE];

    while (1) {
        if (shell_status_code) console_set_attr(ATTR_ERROR);
        puts("> ");
        console_set_attr(ATTR_GREENTEXT);

        console_gets(input_buffer, SHELL_INP_BUFSIZE);

        char* argv[SHELL_ARGS_BUFSIZE];
        size_t argc = strsplit(input_buffer, SHELL_ARGS_DELIMITERS, argv, SHELL_ARGS_BUFSIZE);
        if (argc == 0) continue; // continue if empty

        shell_status_code = shell_cmd(argc, argv);
    }
}

uint8_t shell_cmd(size_t argc, char** argv) {
    for (size_t i = 0; i < command_count; i++) {
        if (strcmp(argv[0], command_strings[i]) == 0) {
            return command_functions[i](argc, argv);
        }
    }

    printf("error: command not found: %s\n", argv[0]);
    return 127;
}