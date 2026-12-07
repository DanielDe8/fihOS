#include "shell.h"

#include "lib/stdio.h"
#include "lib/string.h"
#include "kernel/console.h"
#include "kernel/commands.h"

void shell_loop() {
    char input_buffer[SHELL_INP_BUFSIZE];

    while (1) {
        puts("> ");

        console_gets(input_buffer, SHELL_INP_BUFSIZE);

        char* args[SHELL_ARGS_BUFSIZE];
        size_t argc = strsplit(input_buffer, SHELL_ARGS_DELIMITERS, args, SHELL_ARGS_BUFSIZE);
        if (argc == 0) continue; // continue if empty

        uint8_t status_code = shell_cmd(argc, args);
        printf("%d ", status_code);
    }
}

uint8_t shell_cmd(size_t argc, char** args) {
    for (size_t i = 0; i < command_count; i++) {
        if (strcmp(args[0], command_strings[i]) == 0) {
            return command_functions[i](argc, args);
        }
    }

    printf("error: command not found: %s\n", args[0]);
    return 1;
}