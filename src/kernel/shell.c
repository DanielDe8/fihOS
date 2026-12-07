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

        char* tokens[SHELL_TOK_BUFSIZE];

        size_t token_count = strsplit(input_buffer, SHELL_TOK_DELIMITERS, tokens, SHELL_TOK_BUFSIZE);

        printf("command: %s, argc: %d\n", tokens[0], token_count);
    }
}