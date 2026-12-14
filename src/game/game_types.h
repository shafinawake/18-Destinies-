#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include "engine/types.h"

#define NUM_LEVELS   4
#define NUM_QUESTIONS 8
#define NUM_PUZZLES   8
#define NUM_ENDINGS  18


typedef struct {
    char player_name[32];
    char q_answers[NUM_QUESTIONS];   /* a,b or c */
    
    u8   chosen[NUM_LEVELS];         /*base-3 pair code */
    
    bool puzzle_solved[NUM_PUZZLES]; /* true if solved */
    
    i32  puzzles_cleared;
    
    i32  hints_used;
    i32  current_level;              /* levels */
    u8   xor_result;                 /* choices  */
    i32  ending_id;                  /* ending id from all endings  1 to 18 */
    
} GameState;

static inline u8 encode_choice_pair(char first, char second) {
    u8 a = 0;
    u8 b = 0;
    
    if (first >= 'a' && first <= 'c') {
        a = (u8)(first - 'a');
        
    } else if (first >= 'A' && first <= 'C') {
        a = (u8)(first - 'A');
    }
    

    if (second >= 'a' && second <= 'c') {
        b = (u8)(second - 'a');
        
    } else if (second >= 'A' && second <= 'C') {
        b = (u8)(second - 'A');
    }


    return (u8)(a * 3 + b + 1);
}

#endif
