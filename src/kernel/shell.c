#include "shell.h"

#include "lib/stdio.h"
#include "lib/string.h"
#include "kernel/console.h"

void shell_loop() {
    char input_buffer[SHELL_INP_BUFSIZE];

    while (1) {
        puts("> ");

        console_gets(input_buffer, SHELL_INP_BUFSIZE);

        char* args[SHELL_ARGS_BUFSIZE];
        size_t argc = strsplit(input_buffer, SHELL_ARGS_DELIMITERS, args, SHELL_ARGS_BUFSIZE);
        if (argc == 0) continue; // continue if empty

        uint8_t status_code = shell_cmd(argc, args);
    }
}

uint8_t shell_cmd(size_t argc, char** args) {
    printf("%s %d\n", args[0], argc);
    return 0;
}