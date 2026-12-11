#ifndef ENGINE_TYPES_H
#define ENGINE_TYPES_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t  i32;

#define FB_MAX_WIDTH  80
#define FB_MAX_HEIGHT 26

typedef enum {
    COL_RESET   = 0,
    COL_WHITE   = 1,
    COL_CYAN    = 2,
    COL_YELLOW  = 3,
    COL_GREEN   = 4,
    COL_RED     = 5,
    COL_MAGENTA = 6,
    COL_BLUE    = 7,
    COL_DIM     = 8
} ColorId;

#endif
