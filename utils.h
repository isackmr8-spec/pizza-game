/**
 * Global Guess Adventure - Utilities Module
 * 
 * Contains utility functions for timer, scoring, hints, and game state.
 */

#ifndef UTILS_H
#define UTILS_H

#include <SDL2/SDL.h>
#include <time.h>
#include <stdbool.h>

/* Game States */
typedef enum {
    GAME_STATE_NONE = 0,
    GAME_STATE_TITLE,
    GAME_STATE_PLAYING,
    GAME_STATE_PAUSED,
    GAME_STATE_LEVEL_COMPLETE,
    GAME_STATE_GAME_OVER,
    GAME_STATE_VICTORY,
    GAME_STATE_QUIT
} GameState;

/* Timer Structure */
typedef struct {
    Uint32 start_time;
    Uint32 elapsed;
    Uint32 paused_time;
    bool is_paused;
    bool is_running;
} GameTimer;

/* High Score Entry */
typedef struct {
    char player_name[32];
    int score;
    int levels_completed;
    time_t date;
} HighScore;

/* Game Configuration */
typedef struct {
    int screen_width;
    int screen_height;
    bool fullscreen;
    bool vsync;
    bool show_fps;
    float music_volume;
    float sfx_volume;
    int language;  /* 0 = English */
} GameConfig;

/* Function Prototypes */

/* Game State Management */
void set_game_state(GameState state);
GameState get_game_state(void);
const char* get_state_name(GameState state);

/* Timer Functions */
void init_timer(GameTimer* timer);
void start_timer(GameTimer* timer);
void pause_timer(GameTimer* timer);
void resume_timer(GameTimer* timer);
void stop_timer(GameTimer* timer);
void reset_timer(GameTimer* timer);
Uint32 get_timer_ticks(GameTimer* timer);
float get_timer_seconds(GameTimer* timer);
bool is_timer_running(GameTimer* timer);
bool is_timer_paused(GameTimer* timer);

/* Global Game Timer */
void update_global_timer(void);
Uint32 get_global_ticks(void);
float get_global_seconds(void);
void delay(Uint32 ms);

/* Scoring */
int calculate_score(int correct, int attempts, int hints_used, float time_bonus);
int calculate_time_bonus(Uint32 time_used, int time_limit);
int calculate_level_bonus(int level_number);

/* Hints */
int get_hint_cost(int hints_remaining);
const char* format_hint(int hint_number, const char* hint_text);

/* High Scores */
void load_high_scores(const char* filename);
void save_high_scores(const char* filename);
void add_high_score(const char* name, int score, int levels);
HighScore* get_high_scores(int* count);
void sort_high_scores(void);
void clear_high_scores(void);

/* Configuration */
void load_config(const char* filename);
void save_config(const char* filename);
void set_default_config(GameConfig* config);
GameConfig* get_config(void);

/* File Operations */
bool file_exists(const char* filename);
char* read_file_content(const char* filename);
int write_file_content(const char* filename, const char* content);

/* String Utilities */
void trim_whitespace(char* str);
void to_uppercase(char* str);
void to_lowercase(char* str);
bool string_equals_ignore_case(const char* a, const char* b);

/* Number Utilities */
int random_int(int min, int max);
float random_float(float min, float max);
int clamp_int(int value, int min, int max);
float clamp_float(float value, float min, float max);

/* Time Utilities */
const char* format_time(Uint32 ticks);
const char* get_current_date_string(void);

/* Logging */
void log_message(const char* level, const char* message);
void log_error(const char* message);
void log_info(const char* message);
void log_debug(const char* message);

/* Debug */
void debug_print_state(void);
void debug_print_player(void);

#endif /* UTILS_H */

