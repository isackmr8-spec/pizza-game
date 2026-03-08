/**
 * Global Guess Adventure - Database Module
 * 
 * This module handles SQLite database operations for:
 * - Player progress persistence
 * - High scores leaderboard
 * - Game statistics
 * 
 * Uses SQLite3 for local storage (no external server needed)
 */

#ifndef DB_H
#define DB_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* SQLite include - comment out if SQLite not available */
#include <sqlite3.h>

/* Maximum constraints */
#define DB_MAX_NAME_LENGTH    64
#define DB_MAX_SCORES         10
#define DB_FILENAME           "game_data.db"

/* Player progress structure for database */
typedef struct {
    int player_id;
    char player_name[DB_MAX_NAME_LENGTH];
    int current_level;
    int total_score;
    int games_played;
    int games_won;
    int total_hints_used;
    int total_correct_answers;
    float total_time_played;
} PlayerRecord;

/* High score entry */
typedef struct {
    int rank;
    char player_name[DB_MAX_NAME_LENGTH];
    int score;
    int levels_completed;
} HighScoreEntry;

/* Database initialization result */
typedef enum {
    DB_INIT_OK = 0,
    DB_INIT_ERROR,
    DB_INIT_SKIP  /* SQLite not available, use in-memory fallback */
} DBInitResult;

/* Function Prototypes */

/* Database Lifecycle */
DBInitResult init_database(void);
void close_database(void);

/* Player Progress */
int save_player_progress(const char* player_name, int current_level, int score,
                         int hints_used, int correct_answers, float time_played);
int load_player_progress(const char* player_name, PlayerRecord* record);
int update_player_progress(const char* player_name, int current_level, int score);
int delete_player_progress(const char* player_name);

/* High Scores / Leaderboard */
int add_high_score(const char* player_name, int score, int levels_completed);
int get_high_scores(HighScoreEntry* entries, int max_entries);
int clear_high_scores(void);

/* Statistics */
int increment_games_played(const char* player_name);
int increment_games_won(const char* player_name);

/* Utility */
const char* get_database_error(void);
int database_exists(void);

#endif /* DB_H */

