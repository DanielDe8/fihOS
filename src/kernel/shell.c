#include "shell.h"

#include "lib/stdio.h"
#include "lib/string.h"
#include "kernel/console.h"

void shell_loop() {
    char input_buffer[SHELL_INP_BUFSIZE];

    while (1) {
        puts("> ");

        console_gets(input_buffer, SHELL_INP_BUFSIZE);

        if (*input_buffer == 0) continue; // continue if empty

        char* args[SHELL_ARGS_BUFSIZE];

        size_t argc = strsplit(input_buffer, SHELL_ARGS_DELIMITERS, args, SHELL_ARGS_BUFSIZE);

        printf("command: %s, argc: %d\n", args[0], argc);
    }
}