/**
 * Global Guess Adventure - Utilities Implementation
 * 
 * Implementation of utility functions for timer, scoring, hints, and game state.
 */

#include "utils.h"
#include "levels.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* Global game state */
static GameState g_current_state = GAME_STATE_TITLE;
static GameState g_previous_state = GAME_STATE_NONE;

/* Global timer */
static Uint32 g_global_start_ticks = 0;

/* Configuration */
static GameConfig g_config;

/* High scores (in-memory) */
#define MAX_HIGH_SCORES 10
static HighScore g_high_scores[MAX_HIGH_SCORES];
static int g_high_score_count = 0;

/* Initialize configuration with defaults */
void set_default_config(GameConfig* config) {
    if (config == NULL) return;
    
    config->screen_width = 800;
    config->screen_height = 600;
    config->fullscreen = false;
    config->vsync = true;
    config->show_fps = false;
    config->music_volume = 0.7f;
    config->sfx_volume = 1.0f;
    config->language = 0;  /* English */
}

/* Get configuration */
GameConfig* get_config(void) {
    return &g_config;
}

/* Set game state */
void set_game_state(GameState state) {
    g_previous_state = g_current_state;
    g_current_state = state;
}

/* Get current game state */
GameState get_game_state(void) {
    return g_current_state;
}

/* Get state name as string */
const char* get_state_name(GameState state) {
    switch (state) {
        case GAME_STATE_NONE: return "NONE";
        case GAME_STATE_TITLE: return "TITLE";
        case GAME_STATE_PLAYING: return "PLAYING";
        case GAME_STATE_PAUSED: return "PAUSED";
        case GAME_STATE_LEVEL_COMPLETE: return "LEVEL_COMPLETE";
        case GAME_STATE_GAME_OVER: return "GAME_OVER";
        case GAME_STATE_VICTORY: return "VICTORY";
        case GAME_STATE_QUIT: return "QUIT";
        default: return "UNKNOWN";
    }
}

/* Initialize timer */
void init_timer(GameTimer* timer) {
    if (timer == NULL) return;
    
    timer->start_time = 0;
    timer->elapsed = 0;
    timer->paused_time = 0;
    timer->is_paused = false;
    timer->is_running = false;
}

/* Start timer */
void start_timer(GameTimer* timer) {
    if (timer == NULL) return;
    
    timer->start_time = SDL_GetTicks();
    timer->elapsed = 0;
    timer->is_paused = false;
    timer->is_running = true;
}

/* Pause timer */
void pause_timer(GameTimer* timer) {
    if (timer == NULL || !timer->is_running) return;
    
    if (!timer->is_paused) {
        timer->paused_time = SDL_GetTicks();
        timer->is_paused = true;
    }
}

/* Resume timer */
void resume_timer(GameTimer* timer) {
    if (timer == NULL || !timer->is_running) return;
    
    if (timer->is_paused) {
        /* Adjust start time to account for paused time */
        timer->start_time += (SDL_GetTicks() - timer->paused_time);
        timer->is_paused = false;
    }
}

/* Stop timer */
void stop_timer(GameTimer* timer) {
    if (timer == NULL) return;
    
    timer->is_running = false;
    timer->is_paused = false;
}

/* Reset timer */
void reset_timer(GameTimer* timer) {
    if (timer == NULL) return;
    
    timer->start_time = 0;
    timer->elapsed = 0;
    timer->paused_time = 0;
    timer->is_paused = false;
    timer->is_running = false;
}

/* Get timer ticks */
Uint32 get_timer_ticks(GameTimer* timer) {
    if (timer == NULL) return 0;
    if (!timer->is_running) return 0;
    
    if (timer->is_paused) {
        return timer->paused_time - timer->start_time;
    }
    
    return SDL_GetTicks() - timer->start_time;
}

/* Get timer in seconds */
float get_timer_seconds(GameTimer* timer) {
    return get_timer_ticks(timer) / 1000.0f;
}

/* Check if timer is running */
bool is_timer_running(GameTimer* timer) {
    return timer != NULL && timer->is_running;
}

/* Check if timer is paused */
bool is_timer_paused(GameTimer* timer) {
    return timer != NULL && timer->is_paused;
}

/* Update global timer */
void update_global_timer(void) {
    if (g_global_start_ticks == 0) {
        g_global_start_ticks = SDL_GetTicks();
    }
}

/* Get global ticks */
Uint32 get_global_ticks(void) {
    if (g_global_start_ticks == 0) {
        g_global_start_ticks = SDL_GetTicks();
    }
    return SDL_GetTicks() - g_global_start_ticks;
}

/* Get global seconds */
float get_global_seconds(void) {
    return get_global_ticks() / 1000.0f;
}

/* SDL-compatible delay */
void delay(Uint32 ms) {
    SDL_Delay(ms);
}

/* Calculate score */
int calculate_score(int correct, int attempts, int hints_used, float time_bonus) {
    if (!correct) return 0;
    
    int base_score = 10;
    int attempt_bonus = (attempts > 0) ? (attempts * 2) : 0;
    int hint_penalty = hints_used * 5;
    int time_bonus_int = (int)time_bonus;
    
    int total = base_score + attempt_bonus - hint_penalty + time_bonus_int;
    return (total > 0) ? total : 1;
}

/* Calculate time bonus */
int calculate_time_bonus(Uint32 time_used, int time_limit) {
    if (time_limit <= 0) return 0;
    if (time_used >= (Uint32)time_limit) return 0;
    
    /* Bonus decreases as time used increases */
    float ratio = 1.0f - ((float)time_used / (float)time_limit);
    return (int)(10 * ratio);
}

/* Calculate level bonus */
int calculate_level_bonus(int level_number) {
    return level_number * 5;
}

/* Get hint cost */
int get_hint_cost(int hints_remaining) {
    /* Cost increases as fewer hints remain */
    if (hints_remaining >= 3) return 5;
    if (hints_remaining >= 2) return 10;
    if (hints_remaining >= 1) return 15;
    return 20;
}

/* Format hint for display */
const char* format_hint(int hint_number, const char* hint_text) {
    static char buffer[256];
    snprintf(buffer, 256, "Hint %d: %s", hint_number, hint_text ? hint_text : "");
    return buffer;
}

/* Check if file exists */
bool file_exists(const char* filename) {
    if (filename == NULL) return false;
    
    FILE* file = fopen(filename, "r");
    if (file != NULL) {
        fclose(file);
        return true;
    }
    return false;
}

/* Read file content */
char* read_file_content(const char* filename) {
    if (filename == NULL) return NULL;
    
    FILE* file = fopen(filename, "r");
    if (file == NULL) return NULL;
    
    /* Get file size */
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    /* Allocate buffer */
    char* content = (char*)malloc(size + 1);
    if (content == NULL) {
        fclose(file);
        return NULL;
    }
    
    /* Read content */
    size_t read_size = fread(content, 1, size, file);
    content[read_size] = '\0';
    
    fclose(file);
    return content;
}

/* Write file content */
int write_file_content(const char* filename, const char* content) {
    if (filename == NULL || content == NULL) return -1;
    
    FILE* file = fopen(filename, "w");
    if (file == NULL) return -1;
    
    size_t written = fwrite(content, 1, strlen(content), file);
    fclose(file);
    
    return (written == strlen(content)) ? 0 : -1;
}

/* Trim whitespace from string */
void trim_whitespace(char* str) {
    if (str == NULL) return;
    
    /* Trim leading whitespace */
    while (*str == ' ' || *str == '\t' || *str == '\n' || *str == '\r') {
        str++;
    }
    
    /* Trim trailing whitespace */
    char* end = str + strlen(str) - 1;
    while (end > str && (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')) {
        *end = '\0';
        end--;
    }
}

/* Convert string to uppercase */
void to_uppercase(char* str) {
    if (str == NULL) return;
    
    while (*str) {
        if (*str >= 'a' && *str <= 'z') {
            *str = *str - ('a' - 'A');
        }
        str++;
    }
}

/* Convert string to lowercase */
void to_lowercase(char* str) {
    if (str == NULL) return;
    
    while (*str) {
        if (*str >= 'A' && *str <= 'Z') {
            *str = *str + ('a' - 'A');
        }
        str++;
    }
}

/* Compare strings ignoring case */
bool string_equals_ignore_case(const char* a, const char* b) {
    if (a == NULL || b == NULL) return false;
    
    while (*a && *b) {
        char ca = *a;
        char cb = *b;
        
        /* Convert to lowercase for comparison */
        if (ca >= 'A' && ca <= 'Z') ca += ('a' - 'A');
        if (cb >= 'A' && cb <= 'Z') cb += ('a' - 'A');
        
        if (ca != cb) return false;
        a++;
        b++;
    }
    
    return (*a == *b);
}

/* Generate random integer */
int random_int(int min, int max) {
    if (min >= max) return min;
    
    /* Use SDL_GetTicks for seeding */
    static unsigned int seed = 0;
    if (seed == 0) {
        seed = (unsigned int)SDL_GetTicks();
        srand(seed);
    }
    
    return min + (rand() % (max - min + 1));
}

/* Generate random float */
float random_float(float min, float max) {
    if (min >= max) return min;
    
    /* Use SDL_GetTicks for seeding */
    static unsigned int seed = 0;
    if (seed == 0) {
        seed = (unsigned int)SDL_GetTicks();
        srand(seed);
    }
    
    float r = (float)rand() / (float)RAND_MAX;
    return min + (r * (max - min));
}

/* Clamp integer */
int clamp_int(int value, int min, int max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

/* Clamp float */
float clamp_float(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

/* Format time as string */
const char* format_time(Uint32 ticks) {
    static char buffer[32];
    Uint32 seconds = ticks / 1000;
    Uint32 minutes = seconds / 60;
    seconds = seconds % 60;
    Uint32 milliseconds = ticks % 1000;
    
    snprintf(buffer, 32, "%02u:%02u.%03u", minutes, seconds, milliseconds);
    return buffer;
}

/* Get current date as string */
const char* get_current_date_string(void) {
    static char buffer[64];
    time_t now = time(NULL);
    struct tm* timeinfo = localtime(&now);
    
    strftime(buffer, 64, "%Y-%m-%d %H:%M:%S", timeinfo);
    return buffer;
}

/* Load high scores from file */
void load_high_scores(const char* filename) {
    if (filename == NULL) return;
    
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        /* No high scores file yet */
        g_high_score_count = 0;
        return;
    }
    
    g_high_score_count = 0;
    while (g_high_score_count < MAX_HIGH_SCORES &&
           fscanf(file, "%31s %d %d", 
                  g_high_scores[g_high_score_count].player_name,
                  &g_high_scores[g_high_score_count].score,
                  &g_high_scores[g_high_score_count].levels_completed) == 3) {
        g_high_scores[g_high_score_count].date = time(NULL);
        g_high_score_count++;
    }
    
    fclose(file);
}

/* Save high scores to file */
void save_high_scores(const char* filename) {
    if (filename == NULL) return;
    
    FILE* file = fopen(filename, "w");
    if (file == NULL) return;
    
    for (int i = 0; i < g_high_score_count; i++) {
        fprintf(file, "%s %d %d\n",
                g_high_scores[i].player_name,
                g_high_scores[i].score,
                g_high_scores[i].levels_completed);
    }
    
    fclose(file);
}

/* Add high score */
void add_high_score(const char* name, int score, int levels) {
    if (name == NULL || g_high_score_count >= MAX_HIGH_SCORES) return;
    
    strncpy(g_high_scores[g_high_score_count].player_name, name, 31);
    g_high_scores[g_high_score_count].player_name[31] = '\0';
    g_high_scores[g_high_score_count].score = score;
    g_high_scores[g_high_score_count].levels_completed = levels;
    g_high_scores[g_high_score_count].date = time(NULL);
    
    g_high_score_count++;
    
    /* Sort and keep only top scores */
    sort_high_scores();
}

/* Get high scores array */
HighScore* get_high_scores(int* count) {
    if (count != NULL) {
        *count = g_high_score_count;
    }
    return g_high_scores;
}

/* Sort high scores (bubble sort) */
void sort_high_scores(void) {
    for (int i = 0; i < g_high_score_count - 1; i++) {
        for (int j = 0; j < g_high_score_count - i - 1; j++) {
            if (g_high_scores[j].score < g_high_scores[j + 1].score) {
                HighScore temp = g_high_scores[j];
                g_high_scores[j] = g_high_scores[j + 1];
                g_high_scores[j + 1] = temp;
            }
        }
    }
    
    /* Keep only top scores */
    if (g_high_score_count > MAX_HIGH_SCORES) {
        g_high_score_count = MAX_HIGH_SCORES;
    }
}

/* Clear all high scores */
void clear_high_scores(void) {
    g_high_score_count = 0;
}

/* Load configuration from file */
void load_config(const char* filename) {
    set_default_config(&g_config);
    
    if (filename == NULL || !file_exists(filename)) {
        return;
    }
    
    /* Simple config loading - in production, use JSON or XML parser */
    /* For now, just set defaults */
}

/* Save configuration to file */
void save_config(const char* filename) {
    if (filename == NULL) return;
    
    FILE* file = fopen(filename, "w");
    if (file == NULL) return;
    
    fprintf(file, "screen_width=%d\n", g_config.screen_width);
    fprintf(file, "screen_height=%d\n", g_config.screen_height);
    fprintf(file, "fullscreen=%d\n", g_config.fullscreen);
    fprintf(file, "vsync=%d\n", g_config.vsync);
    fprintf(file, "show_fps=%d\n", g_config.show_fps);
    fprintf(file, "music_volume=%.2f\n", g_config.music_volume);
    fprintf(file, "sfx_volume=%.2f\n", g_config.sfx_volume);
    fprintf(file, "language=%d\n", g_config.language);
    
    fclose(file);
}

/* Log message */
void log_message(const char* level, const char* message) {
    if (level == NULL || message == NULL) return;
    printf("[%s] %s\n", level, message);
}

/* Log error */
void log_error(const char* message) {
    log_message("ERROR", message);
}

/* Log info */
void log_info(const char* message) {
    log_message("INFO", message);
}

/* Log debug */
void log_debug(const char* message) {
    log_message("DEBUG", message);
}

/* Debug print game state */
void debug_print_state(void) {
    printf("Game State: %s (Previous: %s)\n", 
           get_state_name(g_current_state),
           get_state_name(g_previous_state));
}

/* Debug print player info */
void debug_print_player(void) {
    /* This would print player info if we had access to the player struct */
    printf("Debug: Player info not available\n");
}

