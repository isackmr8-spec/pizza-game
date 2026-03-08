/**
 * Global Guess Adventure - Main Entry Point
 * 
 * A puzzle/strategy game where players guess numbers, solve math puzzles,
 * and progress through levels.
 * 
 * Build Instructions:
 *   Windows: gcc main.c levels.c input.c graphics.c audio.c utils.c -o game -lSDL2 -lSDL2_ttf -lSDL2_mixer
 *   Linux:   gcc main.c levels.c input.c graphics.c audio.c utils.c -o game -lSDL2 -lSDL2_ttf -lSDL2_mixer
 *   Mac:     gcc main.c levels.c input.c graphics.c audio.c utils.c -o game -framework SDL2 -framework SDL2_ttf -framework SDL2_mixer
 * 
 * WebAssembly: emcc main.c levels.c input.c graphics.c audio.c utils.c -o index.html -s USE_SDL=2 -s USE_SDL_TTF=2 -s USE_SDL_MIXER=2
 */

#include "levels.h"
#include "input.h"
#include "graphics.h"
#include "audio.h"
#include "utils.h"
#include "db.h"

/* Game Constants */
#define TARGET_FPS         60
#define FRAME_DELAY        (1000 / TARGET_FPS)
#define MAX_INPUT_LENGTH   32

/* Game Screens */
typedef enum {
    SCREEN_TITLE = 0,
    SCREEN_GAME,
    SCREEN_LEVEL_COMPLETE,
    SCREEN_GAME_OVER,
    SCREEN_VICTORY,
    SCREEN_PAUSE
} GameScreen;

/* Game Global Variables */
static Player g_player;
static Level* g_current_level = NULL;
static GameScreen g_current_screen = SCREEN_TITLE;
static GameTimer g_level_timer;
static char g_user_input[MAX_INPUT_LENGTH] = {0};
static int g_input_position = 0;
static bool g_input_focused = false;
static int g_current_attempt = 0;
static char g_feedback_message[128] = {0};
static bool g_show_feedback = false;

/* Forward function declarations */
static void init_game(void);
static void cleanup_game(void);
static void game_loop(void);
static void update(void);
static void render(void);
static void handle_input(void);
static void start_level(int level_num);
static void process_answer(void);
static void show_feedback(const char* message, bool is_correct);
static void next_level(void);
static void restart_game(void);

/* Initialize the game */
static void init_game(void) {
    /* Initialize SDL */
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
        exit(1);
    }
    
    /* Initialize graphics */
    if (init_graphics() < 0) {
        fprintf(stderr, "Graphics initialization failed\n");
        SDL_Quit();
        exit(1);
    }
    
    /* Initialize input */
    if (!init_input()) {
        fprintf(stderr, "Input initialization failed\n");
        shutdown_graphics();
        SDL_Quit();
        exit(1);
    }
    
    /* Initialize audio */
    if (init_audio() < 0) {
        fprintf(stderr, "Warning: Audio initialization failed, continuing without audio\n");
    }
    
    /* Load audio files (optional - will work without them) */
    load_sound_effects();
    load_music_tracks();
    
    /* Initialize levels */
    init_levels();
    
    /* Initialize player */
    init_player(&g_player);
    
    /* Initialize timer */
    init_timer(&g_level_timer);
    
    /* Initialize database for player progress and high scores */
    if (init_database() == DB_INIT_OK) {
        printf("[DB] SQLite database initialized\n");
    } else {
        printf("[DB] Using fallback in-memory storage\n");
    }
    
    /* Set initial screen */
    g_current_screen = SCREEN_TITLE;
    
    log_info("Game initialized successfully");
}

/* Cleanup game resources */
static void cleanup_game(void) {
    /* Save player progress to database before exiting */
    if (g_player.score > 0) {
        save_player_progress("Player1", g_player.current_level, g_player.score,
                           g_player.total_hints_used, g_player.correct_answers,
                           g_player.time_spent);
        
        /* Add to high scores if score is significant */
        if (g_player.score > 50) {
            add_high_score("Player1", g_player.score, g_player.levels_completed);
        }
    }
    
    /* Close database */
    close_database();
    
    /* Free levels */
    free_levels();
    
    /* Shutdown audio */
    shutdown_audio();
    
    /* Shutdown input */
    shutdown_input();
    
    /* Shutdown graphics */
    shutdown_graphics();
    
    /* Quit SDL */
    SDL_Quit();
    
    log_info("Game cleanup complete");
}

/* Start a specific level */
static void start_level(int level_num) {
    g_current_level = get_level(level_num);
    
    if (g_current_level == NULL) {
        /* No more levels - victory! */
        g_current_screen = SCREEN_VICTORY;
        return;
    }
    
    /* Generate puzzle based on level type */
    switch (g_current_level->type) {
        case LEVEL_TYPE_NUMBER_GUESS:
            generate_number_guess_puzzle(g_current_level);
            break;
            
        case LEVEL_TYPE_MATH: {
            MathOperation op = MATH_ADD;
            int diff = level_num - 5;
            if (diff == 2) op = MATH_SUBTRACT;
            else if (diff == 3) op = MATH_MULTIPLY;
            else if (diff >= 4) op = MATH_DIVIDE;
            generate_math_puzzle(g_current_level, op);
            break;
        }
        
        case LEVEL_TYPE_WORD_PATTERN:
            generate_word_puzzle(g_current_level, level_num - 10);
            break;
            
        case LEVEL_TYPE_MIXED:
            generate_mixed_puzzle(g_current_level);
            break;
            
        default:
            generate_number_guess_puzzle(g_current_level);
            break;
    }
    
    /* Reset level-specific variables */
    g_user_input[0] = '\0';
    g_input_position = 0;
    g_current_attempt = 0;
    g_show_feedback = false;
    g_feedback_message[0] = '\0';
    
    /* Start timer */
    start_timer(&g_level_timer);
    
    g_current_screen = SCREEN_GAME;
}

/* Process user answer */
static void process_answer(void) {
    if (g_current_level == NULL) return;
    
    g_current_attempt++;
    
    int is_correct = 0;
    
    /* Check answer based on level type */
    if (g_current_level->type == LEVEL_TYPE_WORD_PATTERN) {
        is_correct = check_answer_string(g_current_level, g_user_input);
    } else {
        int answer = atoi(g_user_input);
        is_correct = check_answer(g_current_level, answer);
    }
    
    if (is_correct) {
        /* Calculate score */
        int time_bonus = 0;
        if (g_current_level->time_limit > 0) {
            time_bonus = calculate_time_bonus(get_timer_ticks(&g_level_timer), 
                                               g_current_level->time_limit);
        }
        
        int level_score = calculate_score(1, g_current_attempt, 0, (float)time_bonus);
        g_player.score += level_score + g_current_level->bonus_points;
        g_player.correct_answers++;
        
        show_feedback("Correct! Well done!", true);
        
        /* Play success sound */
        play_sound(SOUND_CORRECT);
        
        /* Move to level complete screen after delay */
        SDL_Delay(1000);
        g_current_screen = SCREEN_LEVEL_COMPLETE;
        
    } else {
        /* Wrong answer */
        g_player.score = (g_player.score > 0) ? g_player.score - g_current_level->penalty_points : 0;
        g_player.total_attempts++;
        
        /* Check if out of attempts */
        if (g_current_attempt >= g_current_level->max_attempts) {
            show_feedback("Out of attempts! Try again.", false);
            
            /* Play wrong sound */
            play_sound(SOUND_WRONG);
            
            /* Show game over after delay */
            SDL_Delay(1500);
            g_current_screen = SCREEN_GAME_OVER;
        } else {
            char buffer[128];
            snprintf(buffer, 128, "Wrong! %d attempts remaining.", 
                    g_current_level->max_attempts - g_current_attempt);
            show_feedback(buffer, false);
            
            /* Play wrong sound */
            play_sound(SOUND_WRONG);
        }
    }
    
    /* Clear input */
    g_user_input[0] = '\0';
    g_input_position = 0;
}

/* Show feedback message */
static void show_feedback(const char* message, bool is_correct) {
    if (message == NULL) return;
    
    strncpy(g_feedback_message, message, 127);
    g_feedback_message[127] = '\0';
    g_show_feedback = true;
}

/* Move to next level */
static void next_level(void) {
    g_player.current_level++;
    g_player.levels_completed++;
    
    /* Play level up sound */
    play_sound(SOUND_LEVEL_UP);
    
    start_level(g_player.current_level);
}

/* Restart the game */
static void restart_game(void) {
    init_player(&g_player);
    g_user_input[0] = '\0';
    g_input_position = 0;
    g_current_attempt = 0;
    g_show_feedback = false;
    
    g_current_screen = SCREEN_TITLE;
}

/* Handle input during the game */
static void handle_input(void) {
    /* Handle SDL events */
    InputEventType event = handle_input_events();
    
    if (event == INPUT_EVENT_QUIT) {
        g_current_screen = SCREEN_TITLE;  /* Will exit in update */
        set_game_state(GAME_STATE_QUIT);
        return;
    }
    
    /* Get current keys */
    int mouse_x = get_mouse_x();
    int mouse_y = get_mouse_y();
    
    /* Screen-specific input handling */
    switch (g_current_screen) {
        case SCREEN_TITLE:
            if (is_key_just_pressed(KEY_ENTER)) {
                play_sound(SOUND_BUTTON_CLICK);
                restart_game();
                start_level(1);
            }
            if (is_key_just_pressed(KEY_ESCAPE)) {
                set_game_state(GAME_STATE_QUIT);
            }
            break;
            
        case SCREEN_GAME:
            /* Handle text input */
            if (g_input_focused) {
                /* Check for backspace */
                if (is_key_just_pressed(KEY_BACKSPACE)) {
                    if (g_input_position > 0) {
                        g_input_position--;
                        g_user_input[g_input_position] = '\0';
                    }
                }
                
                /* Check for enter/submit */
                if (is_key_just_pressed(KEY_ENTER)) {
                    if (g_input_position > 0) {
                        process_answer();
                    }
                }
                
                /* Get text input from SDL event */
                const char* text = get_text_input();
                if (text != NULL && strlen(text) > 0) {
                    size_t text_len = strlen(text);
                    if (g_input_position + text_len < MAX_INPUT_LENGTH - 1) {
                        strcpy(g_user_input + g_input_position, text);
                        g_input_position += (int)text_len;
                    }
                    clear_text_input();
                }
            }
            
            /* Toggle input focus with mouse click on input box */
            if (is_mouse_button_just_pressed(SDL_BUTTON_LEFT)) {
                /* Check if clicked on input box area (approximate) */
                if (mouse_x >= 250 && mouse_x <= 550 && 
                    mouse_y >= 400 && mouse_y <= 450) {
                    g_input_focused = !g_input_focused;
                    if (g_input_focused) {
                        start_text_input();
                    } else {
                        stop_text_input();
                    }
                }
            }
            
            /* Handle hint button */
            if (is_key_just_pressed(KEY_H)) {
                if (g_current_level && g_current_level->hints_available > 0) {
                    use_hint(&g_player, g_current_level);
                    const char* hint = get_hint(g_current_level, 
                                                 3 - g_current_level->hints_available);
                    if (hint) {
                        show_feedback(hint, false);
                    }
                    play_sound(SOUND_HINT);
                }
            }
            
            /* Pause with P or ESC */
            if (is_key_just_pressed(KEY_P) || is_key_just_pressed(KEY_ESCAPE)) {
                g_current_screen = SCREEN_PAUSE;
                pause_timer(&g_level_timer);
            }
            break;
            
        case SCREEN_PAUSE:
            if (is_key_just_pressed(KEY_P) || is_key_just_pressed(KEY_ESCAPE)) {
                g_current_screen = SCREEN_GAME;
                resume_timer(&g_level_timer);
            }
            if (is_key_just_pressed(KEY_ENTER)) {
                restart_game();
            }
            break;
            
        case SCREEN_LEVEL_COMPLETE:
            if (is_key_just_pressed(KEY_ENTER) || is_key_just_pressed(KEY_SPACE)) {
                next_level();
            }
            break;
            
        case SCREEN_GAME_OVER:
            if (is_key_just_pressed(KEY_ENTER)) {
                restart_game();
            }
            break;
            
        case SCREEN_VICTORY:
            if (is_key_just_pressed(KEY_ENTER)) {
                restart_game();
            }
            break;
            
        default:
            break;
    }
    
    /* Update input state for next frame */
    update_input_state();
}

/* Update game logic */
static void update(void) {
    /* Check quit condition */
    if (get_game_state() == GAME_STATE_QUIT) {
        return;
    }
    
    /* Update cursor blink for input box */
    static Uint32 last_cursor_toggle = 0;
    Uint32 current_ticks = SDL_GetTicks();
    if (current_ticks - last_cursor_toggle > 500) {
        last_cursor_toggle = current_ticks;
        set_input_box_cursor_visible(!g_input_focused);
    }
}

/* Render the current screen */
static void render(void) {
    /* Clear screen */
    clear_screen();
    
    switch (g_current_screen) {
        case SCREEN_TITLE:
            render_title_screen();
            break;
            
        case SCREEN_GAME:
            if (g_current_level) {
                render_level_screen(g_current_level, &g_player);
                
                /* Draw input box */
                draw_input_box(UI_INPUT_BOX, g_user_input, g_input_focused);
                
                /* Draw submit button */
                draw_ui_element(UI_SUBMIT_BUTTON);
                draw_ui_element(UI_HINT_BUTTON);
                
                /* Draw feedback if visible */
                if (g_show_feedback && g_fonts.body_font) {
                    SDL_Color feedback_color = create_color(0, 150, 0, 255);
                    if (strstr(g_feedback_message, "Wrong") != NULL || 
                        strstr(g_feedback_message, "Out of") != NULL) {
                        feedback_color = create_color(200, 0, 0, 255);
                    }
                    render_text_centered(g_feedback_message, SCREEN_WIDTH / 2, 520,
                                       g_fonts.body_font, feedback_color);
                }
            }
            break;
            
        case SCREEN_PAUSE:
            if (g_current_level) {
                render_level_screen(g_current_level, &g_player);
            }
            render_pause_screen();
            break;
            
        case SCREEN_LEVEL_COMPLETE:
            /* Show level complete message */
            clear_screen();
            if (g_fonts.title_font) {
                render_text_centered("LEVEL COMPLETE!", SCREEN_WIDTH / 2, 200,
                                   g_fonts.title_font, create_color(0, 200, 0, 255));
                
                char buffer[64];
                snprintf(buffer, 64, "Score: %d", g_player.score);
                render_text_centered(buffer, SCREEN_WIDTH / 2, 300,
                                   g_fonts.heading_font, create_color(0, 0, 0, 255));
                
                render_text_centered("Press ENTER for next level",
                                   SCREEN_WIDTH / 2, 400,
                                   g_fonts.body_font, create_color(50, 50, 50, 255));
            }
            present_screen();
            break;
            
        case SCREEN_GAME_OVER:
            render_game_over_screen(&g_player);
            break;
            
        case SCREEN_VICTORY:
            render_victory_screen(&g_player);
            break;
            
        default:
            break;
    }
    
    /* Present the rendered frame */
    present_screen();
}

/* Main game loop */
static void game_loop(void) {
    Uint32 frame_start;
    int frame_time;
    
    log_info("Entering main game loop");
    
    while (get_game_state() != GAME_STATE_QUIT) {
        frame_start = SDL_GetTicks();
        
        /* Handle input */
        handle_input();
        
        /* Update game logic */
        update();
        
        /* Render */
        render();
        
        /* Frame timing control */
        frame_time = (int)(SDL_GetTicks() - frame_start);
        if (frame_time < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frame_time);
        }
    }
    
    log_info("Exiting main game loop");
}

/* Main entry point */
int main(int argc, char* argv[]) {
    printf("===========================================\n");
    printf("   GLOBAL GUESS ADVENTURE\n");
    printf("   A Puzzle Game for Everyone\n");
    printf("===========================================\n\n");
    
    /* Initialize game */
    init_game();
    
    /* Run game loop */
    game_loop();
    
    /* Cleanup */
    cleanup_game();
    
    printf("\nThanks for playing Global Guess Adventure!\n");
    return 0;
}

