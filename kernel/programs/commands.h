#pragma once

#include <types.h>
#include <stdio.h>

extern const char* command_strings[];
extern uint8_t (*command_functions[])(size_t, char**);
extern const size_t command_count;

uint8_t cmd_help(size_t argc, char** argv);
uint8_t cmd_echo(size_t argc, char** argv);
uint8_t cmd_status(size_t argc, char** argv);
uint8_t cmd_brainfuck(size_t argc, char** argv);
uint8_t cmd_brainfuck_reset(size_t argc, char** argv);
uint8_t cmd_clear(size_t argc, char** argv);
uint8_t cmd_sleep(size_t argc, char** argv);
uint8_t cmd_disklist(size_t argc, char** argv);
uint8_t cmd_lsof(size_t argc, char** argv);
uint8_t cmd_cat(size_t argc, char** argv);