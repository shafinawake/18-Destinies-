#ifndef ENGINE_INPUT_H
#define ENGINE_INPUT_H

#include "engine/types.h"

bool input_read_line(char *buf, size_t size);
char input_read_abc(const char *prompt);
i32  input_read_int(const char *prompt, bool *used_hint);
void input_wait_enter(const char *prompt);

#endif
