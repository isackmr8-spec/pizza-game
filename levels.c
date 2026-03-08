/**
 * Global Guess Adventure - Levels Implementation
 * 
 * Implementation of level management and puzzle logic.
 */

#include "levels.h"

/* Global level storage */
static Level g_levels[MAX_LEVELS];
static int g_total_levels = 0;
static int g_levels_initialized = 0;

/* Word puzzle database (ASCII-based patterns) */
static const WordPuzzle g_word_puzzles[] = {
    {"_ _ _ _", "CODE", "A programming instruction"},
    {"_ _ _", "RUN", "Execute a program"},
    {"_ _ _ _", "GAME", "Entertainment software"},
    {"_ _ _ _ _", "PUZZLE", "A brain teaser"},
    {"_ _ _ _ _", "LEVEL", "Game stage"},
    {"_ _ _ _", "HINT", "A helpful clue"},
    {"_ _ _ _", "PLAY", "Start a game"},
    {"_ _ _ _ _", "SCORE", "Points earned"},
    {"_ _ _ _ _ _", "WINNER", "One who succeeds"},
    {"_ _ _ _ _", "GUESS", "Make a guess"}
};

static const int g_word_puzzle_count = sizeof(g_word_puzzles) / sizeof(WordPuzzle);

/* Initialize the player structure */
void init_player(Player* player) {
    if (player == NULL) return;
    
    player->score = 0;
    player->current_level = 1;
    player->total_hints_used = 0;
    player->levels_completed = 0;
    player->total_attempts = 0;
    player->correct_answers = 0;
    player->time_spent = 0.0f;
}

/* Initialize all levels */
void init_levels(void) {
    if (g_levels_initialized) return;
    
    g_total_levels = 0;
    
    /* Level 1-5: Number Guessing (increasing difficulty) */
    for (int i = 0; i < 5; i++) {
        Level* level = &g_levels[g_total_levels];
        level->level_number = i + 1;
        level->type = LEVEL_TYPE_NUMBER_GUESS;
        level->min_range = 1;
        level->max_range = 10 + (i * 10);  // 10, 20, 30, 40, 50
        level->solution = 0;  // Will be generated randomly
        level->hints_available = 3 - (i / 2);  // 3, 3, 2, 2, 1
        level->max_attempts = MAX_ATTEMPTS - (i * 2);  // 10, 8, 6, 4, 2
        level->time_limit = 0;
        level->bonus_points = 10;
        level->penalty_points = 1;
        
        snprintf(level->description, MAX_DESCRIPTION_LEN,
                 "Level %d: Guess the secret number (Range: %d-%d)",
                 level->level_number, level->min_range, level->max_range);
        
        g_total_levels++;
    }
    
    /* Level 6-10: Math Puzzles */
    for (int i = 0; i < 5; i++) {
        Level* level = &g_levels[g_total_levels];
        level->level_number = i + 6;
        level->type = LEVEL_TYPE_MATH;
        level->min_range = 0;
        level->max_range = 0;
        level->solution = 0;
        level->hints_available = 2;
        level->max_attempts = 5 - (i / 3);  // 5, 5, 4, 4, 4
        level->time_limit = 30 + (i * 10);  // 30, 40, 50, 60, 70 seconds
        level->bonus_points = 15;
        level->penalty_points = 2;
        
        snprintf(level->description, MAX_DESCRIPTION_LEN,
                 "Level %d: Solve the math puzzle!", level->level_number);
        
        g_total_levels++;
    }
    
    /* Level 11-15: Word/Pattern Puzzles */
    for (int i = 0; i < 5; i++) {
        Level* level = &g_levels[g_total_levels];
        level->level_number = i + 11;
        level->type = LEVEL_TYPE_WORD_PATTERN;
        level->min_range = 0;
        level->max_range = 0;
        level->solution = 0;
        level->hints_available = 2;
        level->max_attempts = 5;
        level->time_limit = 45 + (i * 15);  // 45, 60, 75, 90, 105 seconds
        level->bonus_points = 20;
        level->penalty_points = 3;
        
        snprintf(level->description, MAX_DESCRIPTION_LEN,
                 "Level %d: Solve the word puzzle!", level->level_number);
        
        g_total_levels++;
    }
    
    /* Level 16+: Mixed Challenges */
    for (int i = 0; i < 5; i++) {
        Level* level = &g_levels[g_total_levels];
        level->level_number = i + 16;
        level->type = LEVEL_TYPE_MIXED;
        level->min_range = 1;
        level->max_range = 100 + (i * 50);
        level->solution = 0;
        level->hints_available = 1;
        level->max_attempts = 3;
        level->time_limit = 60 + (i * 20);
        level->bonus_points = 30 + (i * 10);
        level->penalty_points = 5;
        
        snprintf(level->description, MAX_DESCRIPTION_LEN,
                 "Level %d: Mixed Challenge!", level->level_number);
        
        g_total_levels++;
    }
    
    g_levels_initialized = 1;
}

/* Generate a random number guess puzzle */
int generate_number_guess_puzzle(Level* level) {
    if (level == NULL || level->type != LEVEL_TYPE_NUMBER_GUESS) return -1;
    
    srand((unsigned int)time(NULL));
    level->solution = level->min_range + (rand() % (level->max_range - level->min_range + 1));
    
    return level->solution;
}

/* Generate a math puzzle */
int generate_math_puzzle(Level* level, MathOperation op) {
    if (level == NULL || level->type != LEVEL_TYPE_MATH) return -1;
    
    srand((unsigned int)time(NULL));
    
    int difficulty = level->level_number - 5;  // 1-5 for levels 6-10
    int max_num = 10 * difficulty;
    
    MathPuzzle puzzle;
    puzzle.operand1 = 1 + rand() % max_num;
    puzzle.operand2 = 1 + rand() % (max_num / 2 + 1);
    puzzle.operation = op;
    
    switch (op) {
        case MATH_ADD:
            puzzle.expected_result = puzzle.operand1 + puzzle.operand2;
            snprintf(level->description, MAX_DESCRIPTION_LEN,
                     "Level %d: Calculate %d + %d = ?",
                     level->level_number, puzzle.operand1, puzzle.operand2);
            break;
            
        case MATH_SUBTRACT:
            if (puzzle.operand1 < puzzle.operand2) {
                int temp = puzzle.operand1;
                puzzle.operand1 = puzzle.operand2;
                puzzle.operand2 = temp;
            }
            puzzle.expected_result = puzzle.operand1 - puzzle.operand2;
            snprintf(level->description, MAX_DESCRIPTION_LEN,
                     "Level %d: Calculate %d - %d = ?",
                     level->level_number, puzzle.operand1, puzzle.operand2);
            break;
            
        case MATH_MULTIPLY:
            puzzle.operand1 = 1 + rand() % (max_num / 3);
            puzzle.operand2 = 1 + rand() % 10;
            puzzle.expected_result = puzzle.operand1 * puzzle.operand2;
            snprintf(level->description, MAX_DESCRIPTION_LEN,
                     "Level %d: Calculate %d × %d = ?",
                     level->level_number, puzzle.operand1, puzzle.operand2);
            break;
            
        case MATH_DIVIDE:
            puzzle.operand2 = 1 + rand() % 10;
            puzzle.expected_result = 1 + rand() % (max_num / 3);
            puzzle.operand1 = puzzle.operand2 * puzzle.expected_result;
            snprintf(level->description, MAX_DESCRIPTION_LEN,
                     "Level %d: Calculate %d ÷ %d = ?",
                     level->level_number, puzzle.operand1, puzzle.operand2);
            break;
            
        case MATH_MIXED:
        default:
            puzzle.operation = (MathOperation)(rand() % 4);
            return generate_math_puzzle(level, puzzle.operation);
    }
    
    level->solution = puzzle.expected_result;
    return level->solution;
}

/* Generate a word puzzle */
int generate_word_puzzle(Level* level, int difficulty) {
    if (level == NULL || level->type != LEVEL_TYPE_WORD_PATTERN) return -1;
    
    srand((unsigned int)time(NULL));
    int index = rand() % g_word_puzzle_count;
    
    snprintf(level->description, MAX_DESCRIPTION_LEN,
             "Level %d: What word matches '%s'?",
             level->level_number, g_word_puzzles[index].pattern);
    
    /* Store the answer in solution as an index */
    level->solution = index;
    
    return level->solution;
}

/* Generate a mixed puzzle */
int generate_mixed_puzzle(Level* level) {
    if (level == NULL || level->type != LEVEL_TYPE_MIXED) return -1;
    
    srand((unsigned int)time(NULL));
    int puzzle_type = rand() % 3;
    
    switch (puzzle_type) {
        case 0:
            level->type = LEVEL_TYPE_NUMBER_GUESS;
            return generate_number_guess_puzzle(level);
        case 1:
            level->type = LEVEL_TYPE_MATH;
            return generate_math_puzzle(level, (MathOperation)(rand() % 4));
        case 2:
        default:
            level->type = LEVEL_TYPE_WORD_PATTERN;
            return generate_word_puzzle(level, level->level_number - 15);
    }
}

/* Get a level by number */
Level* get_level(int level_number) {
    if (!g_levels_initialized) {
        init_levels();
    }
    
    if (level_number < 1 || level_number > g_total_levels) {
        return NULL;
    }
    
    return &g_levels[level_number - 1];
}

/* Get total number of levels */
int get_total_levels(void) {
    if (!g_levels_initialized) {
        init_levels();
    }
    return g_total_levels;
}

/* Check numeric answer */
int check_answer(Level* level, int user_answer) {
    if (level == NULL) return 0;
    return (user_answer == level->solution) ? 1 : 0;
}

/* Check string answer (for word puzzles) */
int check_answer_string(Level* level, const char* user_answer) {
    if (level == NULL || user_answer == NULL) return 0;
    
    if (level->type == LEVEL_TYPE_WORD_PATTERN) {
        int index = level->solution;
        if (index >= 0 && index < g_word_puzzle_count) {
            return (strcasecmp(user_answer, g_word_puzzles[index].answer) == 0) ? 1 : 0;
        }
    }
    
    /* Also check numeric conversion */
    int numeric_answer = atoi(user_answer);
    return check_answer(level, numeric_answer);
}

/* Get a hint for the current level */
const char* get_hint(Level* level, int hint_number) {
    static char hint_buffer[128];
    
    if (level == NULL || hint_number < 1) return NULL;
    
    switch (level->type) {
        case LEVEL_TYPE_NUMBER_GUESS:
            if (hint_number == 1) {
                int range = level->max_range - level->min_range;
                snprintf(hint_buffer, 128, "The number is between %d and %d",
                         level->min_range, level->max_range);
            } else if (hint_number == 2) {
                int midpoint = (level->min_range + level->max_range) / 2;
                snprintf(hint_buffer, 128, "Try numbers around %d", midpoint);
            } else {
                int quarter = level->min_range + (level->max_range - level->min_range) / 4;
                snprintf(hint_buffer, 128, "The number is greater than %d", quarter);
            }
            break;
            
        case LEVEL_TYPE_MATH:
            snprintf(hint_buffer, 128, "Think about the operation carefully!");
            break;
            
        case LEVEL_TYPE_WORD_PATTERN:
            if (hint_number == 1) {
                int index = level->solution;
                if (index >= 0 && index < g_word_puzzle_count) {
                    snprintf(hint_buffer, 128, "Hint: %s", g_word_puzzles[index].hint);
                }
            } else {
                snprintf(hint_buffer, 128, "The answer starts with '%c'",
                         g_word_puzzles[level->solution].answer[0]);
            }
            break;
            
        default:
            snprintf(hint_buffer, 128, "Keep trying!");
            break;
    }
    
    return hint_buffer;
}

/* Use a hint */
int use_hint(Player* player, Level* level) {
    if (player == NULL || level == NULL) return 0;
    if (level->hints_available <= 0) return 0;
    
    level->hints_available--;
    player->total_hints_used++;
    player->score -= 5;  /* Hint cost */
    
    return 1;
}

/* Update player score */
void update_score(Player* player, int correct) {
    if (player == NULL) return;
    
    if (correct) {
        player->score += 10;
        player->correct_answers++;
    } else {
        player->score = (player->score > 0) ? player->score - 1 : 0;
    }
    player->total_attempts++;
}

/* Level up the player */
void level_up(Player* player) {
    if (player == NULL) return;
    player->current_level++;
    player->levels_completed++;
}

/* Reset player progress */
void reset_player(Player* player) {
    if (player == NULL) return;
    init_player(player);
}

/* Display level information */
void display_level_info(Level* level) {
    if (level == NULL) return;
    
    printf("\n========================================\n");
    printf("  %s\n", level->description);
    printf("========================================\n");
    printf("  Hints Available: %d\n", level->hints_available);
    printf("  Max Attempts: %d\n", level->max_attempts);
    if (level->time_limit > 0) {
        printf("  Time Limit: %d seconds\n", level->time_limit);
    }
    printf("  Bonus Points: %d\n", level->bonus_points);
    printf("========================================\n\n");
}

/* Display the puzzle */
void display_puzzle(Level* level) {
    if (level == NULL) return;
    printf("  %s\n\n", level->description);
}

/* Get operation symbol string */
const char* get_operation_symbol(MathOperation op) {
    switch (op) {
        case MATH_ADD: return "+";
        case MATH_SUBTRACT: return "-";
        case MATH_MULTIPLY: return "×";
        case MATH_DIVIDE: return "÷";
        default: return "?";
    }
}

/* Free levels memory */
void free_levels(void) {
    g_levels_initialized = 0;
    g_total_levels = 0;
}

