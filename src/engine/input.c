#include "engine/input.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool input_read_line(char *buf, size_t size) {
    if (!fgets(buf, (int)size, stdin)) {
        buf[0] = '\0';
        return false;
    }
    size_t len = strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[--len] = '\0';
    }
    return true;
}

char input_read_abc(const char *prompt) {
    char buf[64];
    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (!input_read_line(buf, sizeof(buf))) return 'a';
        for (size_t i = 0; buf[i]; ++i) {
            if (!isspace((unsigned char)buf[i])) {
                char c = (char)tolower((unsigned char)buf[i]);
                if (c == 'a' || c == 'b' || c == 'c') return c;
                break;
            }
        }
        printf("  [!] Please enter a, b, or c.\n");
    }
}

i32 input_read_int(const char *prompt, bool *used_hint) {
    char buf[64];
    if (used_hint) *used_hint = false;
    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (!input_read_line(buf, sizeof(buf))) return 0;
        if ((buf[0] == 'h' || buf[0] == 'H') && used_hint) {
            *used_hint = true;
            return -999999;
        }
        char *endp = NULL;
        long v = strtol(buf, &endp, 10);
        if (endp != buf && (*endp == '\0' || isspace((unsigned char)*endp))) {
            return (i32)v;
        }
        printf("  [!] Enter an integer (or 'h' for a hint).\n");
    }
}

void input_wait_enter(const char *prompt) {
    char buf[16];
    printf("%s", prompt);
    fflush(stdout);
    input_read_line(buf, sizeof(buf));
}
