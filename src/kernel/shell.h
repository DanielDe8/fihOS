#pragma once

#include "lib/types.h"

#define SHELL_INP_BUFSIZE 256
#define SHELL_ARGS_BUFSIZE 128
#define SHELL_ARGS_DELIMITERS " \t\r\n"

extern uint8_t shell_status_code;

void shell_loop();
uint8_t shell_cmd(size_t argc, char** argv);