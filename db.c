/**
 * Global Guess Adventure - Database Implementation
 * 
 * SQLite-based local storage for player progress and high scores.
 * Falls back to in-memory storage if SQLite is not available.
 */

#include "db.h"

/* Database connection handle */
static sqlite3* g_db = NULL;
static char g_db_error[256] = {0};
static bool g_use_memory = false;

/* In-memory fallback data structures */
#define MAX_MEMORY_PLAYERS 10
#define MAX_MEMORY_SCORES 100

typedef struct {
    char name[DB_MAX_NAME_LENGTH];
    int current_level;
    int score;
    int games_played;
    int games_won;
    int hints_used;
    int correct_answers;
    float time_played;
    bool active;
} MemoryPlayer;

typedef struct {
    char name[DB_MAX_NAME_LENGTH];
    int score;
    int levels_completed;
} MemoryScore;

static MemoryPlayer g_memory_players[MAX_MEMORY_PLAYERS];
static MemoryScore g_memory_scores[MAX_MEMORY_SCORES];
static int g_memory_score_count = 0;

/* Forward declarations */
static int init_memory_db(void);
static void close_memory_db(void);

/* Initialize in-memory fallback */
static int init_memory_db(void) {
    memset(g_memory_players, 0, sizeof(g_memory_players));
    memset(g_memory_scores, 0, sizeof(g_memory_scores));
    g_memory_score_count = 0;
    g_use_memory = true;
    printf("[DB] Using in-memory storage (SQLite not available)\n");
    return 0;
}

/* Close in-memory database */
static void close_memory_db(void) {
    g_use_memory = false;
}

/* Create database tables */
static int create_tables(void) {
    char* err_msg = NULL;
    const char* sql;
    
    /* Players table */
    sql = "CREATE TABLE IF NOT EXISTS players ("
          "id INTEGER PRIMARY KEY AUTOINCREMENT,"
          "name TEXT UNIQUE NOT NULL,"
          "current_level INTEGER DEFAULT 1,"
          "total_score INTEGER DEFAULT 0,"
          "games_played INTEGER DEFAULT 0,"
          "games_won INTEGER DEFAULT 0,"
          "total_hints_used INTEGER DEFAULT 0,"
          "total_correct_answers INTEGER DEFAULT 0,"
          "total_time_played REAL DEFAULT 0"
          ");";
    
    if (sqlite3_exec(g_db, sql, NULL, NULL, &err_msg) != SQLITE_OK) {
        snprintf(g_db_error, 256, "Failed to create players table: %s", err_msg);
        sqlite3_free(err_msg);
        return -1;
    }
    
    /* High scores table */
    sql = "CREATE TABLE IF NOT EXISTS high_scores ("
          "id INTEGER PRIMARY KEY AUTOINCREMENT,"
          "player_name TEXT NOT NULL,"
          "score INTEGER NOT NULL,"
          "levels_completed INTEGER DEFAULT 0,"
          "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP"
          ");";
    
    if (sqlite3_exec(g_db, sql, NULL, NULL, &err_msg) != SQLITE_OK) {
        snprintf(g_db_error, 256, "Failed to create high_scores table: %s", err_msg);
        sqlite3_free(err_msg);
        return -1;
    }
    
    return 0;
}

/* Initialize database */
DBInitResult init_database(void) {
    /* Try to open SQLite database */
    int result = sqlite3_open(DB_FILENAME, &g_db);
    
    if (result != SQLITE_OK) {
        snprintf(g_db_error, 256, "Cannot open database: %s", sqlite3_errmsg(g_db));
        sqlite3_close(g_db);
        g_db = NULL;
    } else {
        /* Create tables */
        if (create_tables() != 0) {
            sqlite3_close(g_db);
            g_db = NULL;
        } else {
            printf("[DB] Database initialized successfully: %s\n", DB_FILENAME);
            return DB_INIT_OK;
        }
    }
    
    /* Fall back to in-memory storage */
    init_memory_db();
    return DB_INIT_SKIP;
}

/* Close database */
void close_database(void) {
    if (g_db != NULL) {
        sqlite3_close(g_db);
        g_db = NULL;
    }
    close_memory_db();
    printf("[DB] Database closed\n");
}

/* Save player progress */
int save_player_progress(const char* player_name, int current_level, int score,
                         int hints_used, int correct_answers, float time_played) {
    if (player_name == NULL || strlen(player_name) == 0) {
        return -1;
    }
    
    if (g_use_memory || g_db == NULL) {
        /* Find or create player in memory */
        int idx = -1;
        for (int i = 0; i < MAX_MEMORY_PLAYERS; i++) {
            if (g_memory_players[i].active && strcmp(g_memory_players[i].name, player_name) == 0) {
                idx = i;
                break;
            }
            if (idx == -1 && !g_memory_players[i].active) {
                idx = i;
            }
        }
        
        if (idx == -1) {
            printf("[DB] Memory player storage full\n");
            return -1;
        }
        
        MemoryPlayer* p = &g_memory_players[idx];
        strncpy(p->name, player_name, DB_MAX_NAME_LENGTH - 1);
        p->current_level = current_level;
        p->score = score;
        p->hints_used = hints_used;
        p->correct_answers = correct_answers;
        p->time_played = time_played;
        p->active = true;
        
        printf("[DB] Saved progress for player: %s (Level %d, Score: %d)\n", 
               player_name, current_level, score);
        return 0;
    }
    
    /* SQLite implementation */
    sqlite3_stmt* stmt;
    const char* sql = "INSERT OR REPLACE INTO players (name, current_level, total_score, "
                      "total_hints_used, total_correct_answers, total_time_played) "
                      "VALUES (?, ?, ?, ?, ?, ?);";
    
    if (sqlite3_prepare_v2(g_db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        snprintf(g_db_error, 256, "%s", sqlite3_errmsg(g_db));
        return -1;
    }
    
    sqlite3_bind_text(stmt, 1, player_name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, current_level);
    sqlite3_bind_int(stmt, 3, score);
    sqlite3_bind_int(stmt, 4, hints_used);
    sqlite3_bind_int(stmt, 5, correct_answers);
    sqlite3_bind_double(stmt, 6, time_played);
    
    int result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (result != SQLITE_DONE) {
        snprintf(g_db_error, 256, "%s", sqlite3_errmsg(g_db));
        return -1;
    }
    
    printf("[DB] Saved progress for player: %s (Level %d, Score: %d)\n", 
           player_name, current_level, score);
    return 0;
}

/* Load player progress */
int load_player_progress(const char* player_name, PlayerRecord* record) {
    if (player_name == NULL || record == NULL) {
        return -1;
    }
    
    memset(record, 0, sizeof(PlayerRecord));
    
    if (g_use_memory || g_db == NULL) {
        for (int i = 0; i < MAX_MEMORY_PLAYERS; i++) {
            if (g_memory_players[i].active && 
                strcmp(g_memory_players[i].name, player_name) == 0) {
                MemoryPlayer* p = &g_memory_players[i];
                strncpy(record->player_name, p->name, DB_MAX_NAME_LENGTH - 1);
                record->current_level = p->current_level;
                record->total_score = p->score;
                record->games_played = p->games_played;
                record->games_won = p->games_won;
                record->total_hints_used = p->hints_used;
                record->total_correct_answers = p->correct_answers;
                record->total_time_played = p->time_played;
                return 0;
            }
        }
        return -1;  /* Player not found */
    }
    
    /* SQLite implementation */
    sqlite3_stmt* stmt;
    const char* sql = "SELECT name, current_level, total_score, games_played, games_won, "
                      "total_hints_used, total_correct_answers, total_time_played "
                      "FROM players WHERE name = ?;";
    
    if (sqlite3_prepare_v2(g_db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        snprintf(g_db_error, 256, "%s", sqlite3_errmsg(g_db));
        return -1;
    }
    
    sqlite3_bind_text(stmt, 1, player_name, -1, SQLITE_TRANSIENT);
    
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        strncpy(record->player_name, (const char*)sqlite3_column_text(stmt, 0), DB_MAX_NAME_LENGTH - 1);
        record->current_level = sqlite3_column_int(stmt, 1);
        record->total_score = sqlite3_column_int(stmt, 2);
        record->games_played = sqlite3_column_int(stmt, 3);
        record->games_won = sqlite3_column_int(stmt, 4);
        record->total_hints_used = sqlite3_column_int(stmt, 5);
        record->total_correct_answers = sqlite3_column_int(stmt, 6);
        record->total_time_played = (float)sqlite3_column_double(stmt, 7);
        sqlite3_finalize(stmt);
        return 0;
    }
    
    sqlite3_finalize(stmt);
    return -1;  /* Player not found */
}

/* Update player progress */
int update_player_progress(const char* player_name, int current_level, int score) {
    if (player_name == NULL) {
        return -1;
    }
    
    if (g_use_memory || g_db == NULL) {
        for (int i = 0; i < MAX_MEMORY_PLAYERS; i++) {
            if (g_memory_players[i].active && 
                strcmp(g_memory_players[i].name, player_name) == 0) {
                g_memory_players[i].current_level = current_level;
                g_memory_players[i].score = score;
                return 0;
            }
        }
        return save_player_progress(player_name, current_level, score, 0, 0, 0);
    }
    
    /* SQLite implementation */
    sqlite3_stmt* stmt;
    const char* sql = "UPDATE players SET current_level = ?, total_score = ? WHERE name = ?;";
    
    if (sqlite3_prepare_v2(g_db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return -1;
    }
    
    sqlite3_bind_int(stmt, 1, current_level);
    sqlite3_bind_int(stmt, 2, score);
    sqlite3_bind_text(stmt, 3, player_name, -1, SQLITE_TRANSIENT);
    
    int result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    return (result == SQLITE_DONE) ? 0 : -1;
}

/* Delete player progress */
int delete_player_progress(const char* player_name) {
    if (player_name == NULL) {
        return -1;
    }
    
    if (g_use_memory || g_db == NULL) {
        for (int i = 0; i < MAX_MEMORY_PLAYERS; i++) {
            if (g_memory_players[i].active && 
                strcmp(g_memory_players[i].name, player_name) == 0) {
                g_memory_players[i].active = false;
                return 0;
            }
        }
        return -1;
    }
    
    /* SQLite implementation */
    char* err_msg;
    char sql[256];
    snprintf(sql, 256, "DELETE FROM players WHERE name = '%s';", player_name);
    
    if (sqlite3_exec(g_db, sql, NULL, NULL, &err_msg) != SQLITE_OK) {
        sqlite3_free(err_msg);
        return -1;
    }
    
    return 0;
}

/* Add high score */
int add_high_score(const char* player_name, int score, int levels_completed) {
    if (player_name == NULL) {
        return -1;
    }
    
    if (g_use_memory || g_db == NULL) {
        /* Add to memory scores */
        if (g_memory_score_count >= MAX_MEMORY_SCORES) {
            /* Remove lowest score */
            int min_idx = 0;
            for (int i = 1; i < g_memory_score_count; i++) {
                if (g_memory_scores[i].score < g_memory_scores[min_idx].score) {
                    min_idx = i;
                }
            }
            g_memory_scores[min_idx] = g_memory_scores[g_memory_score_count - 1];
            g_memory_score_count--;
        }
        
        MemoryScore* s = &g_memory_scores[g_memory_score_count];
        strncpy(s->name, player_name, DB_MAX_NAME_LENGTH - 1);
        s->score = score;
        s->levels_completed = levels_completed;
        g_memory_score_count++;
        
        /* Sort by score (descending) */
        for (int i = 0; i < g_memory_score_count - 1; i++) {
            for (int j = i + 1; j < g_memory_score_count; j++) {
                if (g_memory_scores[j].score > g_memory_scores[i].score) {
                    MemoryScore temp = g_memory_scores[i];
                    g_memory_scores[i] = g_memory_scores[j];
                    g_memory_scores[j] = temp;
                }
            }
        }
        
        printf("[DB] Added high score: %s - %d\n", player_name, score);
        return 0;
    }
    
    /* SQLite implementation */
    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO high_scores (player_name, score, levels_completed) VALUES (?, ?, ?);";
    
    if (sqlite3_prepare_v2(g_db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return -1;
    }
    
    sqlite3_bind_text(stmt, 1, player_name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, score);
    sqlite3_bind_int(stmt, 3, levels_completed);
    
    int result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    printf("[DB] Added high score: %s - %d\n", player_name, score);
    return (result == SQLITE_DONE) ? 0 : -1;
}

/* Get high scores */
int get_high_scores(HighScoreEntry* entries, int max_entries) {
    if (entries == NULL || max_entries <= 0) {
        return 0;
    }
    
    memset(entries, 0, sizeof(HighScoreEntry) * max_entries);
    
    if (g_use_memory || g_db == NULL) {
        int count = (g_memory_score_count < max_entries) ? g_memory_score_count : max_entries;
        for (int i = 0; i < count; i++) {
            entries[i].rank = i + 1;
            strncpy(entries[i].player_name, g_memory_scores[i].name, DB_MAX_NAME_LENGTH - 1);
            entries[i].score = g_memory_scores[i].score;
            entries[i].levels_completed = g_memory_scores[i].levels_completed;
        }
        return count;
    }
    
    /* SQLite implementation */
    sqlite3_stmt* stmt;
    const char* sql = "SELECT player_name, score, levels_completed FROM high_scores "
                      "ORDER BY score DESC LIMIT ?;";
    
    if (sqlite3_prepare_v2(g_db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return 0;
    }
    
    sqlite3_bind_int(stmt, 1, max_entries);
    
    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW && count < max_entries) {
        entries[count].rank = count + 1;
        strncpy(entries[count].player_name, (const char*)sqlite3_column_text(stmt, 0), DB_MAX_NAME_LENGTH - 1);
        entries[count].score = sqlite3_column_int(stmt, 1);
        entries[count].levels_completed = sqlite3_column_int(stmt, 2);
        count++;
    }
    
    sqlite3_finalize(stmt);
    return count;
}

/* Clear high scores */
int clear_high_scores(void) {
    if (g_use_memory || g_db == NULL) {
        g_memory_score_count = 0;
        memset(g_memory_scores, 0, sizeof(g_memory_scores));
        return 0;
    }
    
    /* SQLite implementation */
    char* err_msg;
    if (sqlite3_exec(g_db, "DELETE FROM high_scores;", NULL, NULL, &err_msg) != SQLITE_OK) {
        sqlite3_free(err_msg);
        return -1;
    }
    
    return 0;
}

/* Increment games played */
int increment_games_played(const char* player_name) {
    if (player_name == NULL) {
        return -1;
    }
    
    if (g_use_memory || g_db == NULL) {
        for (int i = 0; i < MAX_MEMORY_PLAYERS; i++) {
            if (g_memory_players[i].active && 
                strcmp(g_memory_players[i].name, player_name) == 0) {
                g_memory_players[i].games_played++;
                return 0;
            }
        }
        return -1;
    }
    
    /* SQLite implementation */
    sqlite3_stmt* stmt;
    const char* sql = "UPDATE players SET games_played = games_played + 1 WHERE name = ?;";
    
    if (sqlite3_prepare_v2(g_db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return -1;
    }
    
    sqlite3_bind_text(stmt, 1, player_name, -1, SQLITE_TRANSIENT);
    
    int result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    return (result == SQLITE_DONE) ? 0 : -1;
}

/* Increment games won */
int increment_games_won(const char* player_name) {
    if (player_name == NULL) {
        return -1;
    }
    
    if (g_use_memory || g_db == NULL) {
        for (int i = 0; i < MAX_MEMORY_PLAYERS; i++) {
            if (g_memory_players[i].active && 
                strcmp(g_memory_players[i].name, player_name) == 0) {
                g_memory_players[i].games_won++;
                return 0;
            }
        }
        return -1;
    }
    
    /* SQLite implementation */
    sqlite3_stmt* stmt;
    const char* sql = "UPDATE players SET games_won = games_won + 1 WHERE name = ?;";
    
    if (sqlite3_prepare_v2(g_db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return -1;
    }
    
    sqlite3_bind_text(stmt, 1, player_name, -1, SQLITE_TRANSIENT);
    
    int result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    return (result == SQLITE_DONE) ? 0 : -1;
}

/* Get database error message */
const char* get_database_error(void) {
    return g_db_error;
}

/* Check if database file exists */
int database_exists(void) {
    if (g_db != NULL) {
        return 1;
    }
    return 0;
}

