/**
 * Global Guess Adventure - Levels Module
 * 
 * This module handles level data and puzzle logic for the game.
 * Includes number guessing, math puzzles, and word/pattern puzzles.
 */

#ifndef LEVELS_H
#define LEVELS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

/* Level Types */
#define LEVEL_TYPE_NUMBER_GUESS 1
#define LEVEL_TYPE_MATH          2
#define LEVEL_TYPE_WORD_PATTERN  3
#define LEVEL_TYPE_MIXED         4

/* Maximum constraints */
#define MAX_LEVELS            50
#define MAX_DESCRIPTION_LEN   256
#define MAX_HINTS             3
#define MAX_ATTEMPTS          10

/* Level Data Structure */
typedef struct {
    int level_number;
    int type;                    // LEVEL_TYPE_*
    char description[MAX_DESCRIPTION_LEN];
    int solution;                // Main answer (for number/math)
    int min_range;               // For number guessing
    int max_range;               // For number guessing
    int hints_available;
    int max_attempts;
    int time_limit;              // 0 = no limit, >0 = seconds
    int bonus_points;            // For quick completion
    int penalty_points;          // Per wrong attempt
} Level;

/* Math operation types */
typedef enum {
    MATH_ADD = 0,
    MATH_SUBTRACT,
    MATH_MULTIPLY,
    MATH_DIVIDE,
    MATH_MIXED
} MathOperation;

/* Math puzzle data */
typedef struct {
    int operand1;
    int operand2;
    MathOperation operation;
    int expected_result;
} MathPuzzle;

/* Word/Pattern puzzle data */
typedef struct {
    char pattern[64];
    char answer[32];
    char hint[128];
} WordPuzzle;

/* Player Progress Structure */
typedef struct {
    int score;
    int current_level;
    int total_hints_used;
    int levels_completed;
    int total_attempts;
    int correct_answers;
    float time_spent;            // Total time in current level
} Player;

/* Function Prototypes */

/* Level Management */
void init_levels(void);
void free_levels(void);
Level* get_level(int level_number);
int get_total_levels(void);

/* Puzzle Generation */
int generate_number_guess_puzzle(Level* level);
int generate_math_puzzle(Level* level, MathOperation op);
int generate_word_puzzle(Level* level, int difficulty);
int generate_mixed_puzzle(Level* level);

/* Puzzle Validation */
int check_answer(Level* level, int user_answer);
int check_answer_string(Level* level, const char* user_answer);

/* Hint System */
const char* get_hint(Level* level, int hint_number);
int use_hint(Player* player, Level* level);

/* Player Management */
void init_player(Player* player);
void update_score(Player* player, int correct);
void level_up(Player* player);
void reset_player(Player* player);

/* Level Display */
void display_level_info(Level* level);
void display_puzzle(Level* level);

/* Math Puzzle Helpers */
int generate_math_operation(MathOperation op, int difficulty);
const char* get_operation_symbol(MathOperation op);

#endif /* LEVELS_H */

