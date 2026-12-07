#include "shell.h"

#include "lib/stdio.h"
#include "lib/string.h"
#include "kernel/console.h"

void shell_loop() {
    char input_buffer[SHELL_BUFFER_SIZE];

    while (1) {
        puts("> ");

        console_gets(input_buffer, SHELL_BUFFER_SIZE);

        if (*input_buffer == 0) continue; // continue if empty

        char* tokens[SHELL_MAX_TOKENS];

        size_t token_count = strsplit(input_buffer, " ", tokens, SHELL_MAX_TOKENS);

        printf("command: %s, argc: %d\n", tokens[0], token_count);
    }
}