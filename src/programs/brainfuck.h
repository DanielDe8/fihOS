#pragma once

#include "lib/types.h"

#define BF_ARRAY_SIZE 65536

// typedef enum {
//     bf_inc_tok,
//     bf_dec_tok,
//     bf_left_tok,
//     bf_right_tok,
//     bf_in_tok,
//     bf_out_tok,
//     bf_loop_start,
//     bf_loop_end
// } bf_token_t;

void bf_reset();
uint8_t bf_exec_str(const char* str);