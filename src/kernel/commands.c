#include "commands.h"

#include "lib/types.h"
#include "lib/stdio.h"

const char* command_strings[] = {
    "help",
    "fih"
};

uint8_t (*command_functions[])(size_t, char**) = {
    &cmd_help,
    &cmd_fih
};

const size_t command_count = sizeof(command_strings) / sizeof(const char*);

uint8_t cmd_help(size_t argc, char** args) {
    (void) argc;
    (void) args;

    printf("no help for you lil bro\n");
    return 0;
}

uint8_t cmd_fih(size_t argc, char** args) {
    (void) argc;
    (void) args;

    printf(":fih:\n");
    return 0;
}