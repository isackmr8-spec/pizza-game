/**
 * Global Guess Adventure - Input Module
 * 
 * Handles keyboard and mouse input for the game.
 */

#ifndef INPUT_H
#define INPUT_H

#include <SDL2/SDL.h>
#include <stdbool.h>

/* Input Key Types */
typedef enum {
    KEY_UNKNOWN = 0,
    KEY_0, KEY_1, KEY_2, KEY_3, KEY_4,
    KEY_5, KEY_6, KEY_7, KEY_8, KEY_9,
    KEY_A, KEY_B, KEY_C, KEY_D, KEY_E,
    KEY_F, KEY_G, KEY_H, KEY_I, KEY_J,
    KEY_K, KEY_L, KEY_M, KEY_N, KEY_O,
    KEY_P, KEY_Q, KEY_R, KEY_S, KEY_T,
    KEY_U, KEY_V, KEY_W, KEY_X, KEY_Y,
    KEY_Z,
    KEY_ENTER, KEY_ESCAPE, KEY_BACKSPACE,
    KEY_SPACE, KEY_TAB,
    KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT,
    KEY_PLUS, KEY_MINUS,
    KEY_F1, KEY_F2, KEY_F3, KEY_F4,
    KEY_MAX
} InputKey;

/* Input Event Types */
typedef enum {
    INPUT_EVENT_NONE = 0,
    INPUT_EVENT_KEY_PRESS,
    INPUT_EVENT_KEY_RELEASE,
    INPUT_EVENT_MOUSE_MOTION,
    INPUT_EVENT_MOUSE_BUTTON_DOWN,
    INPUT_EVENT_MOUSE_BUTTON_UP,
    INPUT_EVENT_QUIT
} InputEventType;

/* Mouse State */
typedef struct {
    int x;
    int y;
    int relative_x;
    int relative_y;
    bool left_button;
    bool right_button;
    bool middle_button;
} MouseState;

/* Input State */
typedef struct {
    bool keys[KEY_MAX];
    bool prev_keys[KEY_MAX];
    MouseState mouse;
    InputEventType last_event;
    InputKey last_key;
    Uint32 quit_flags;
} InputState;

/* Function Prototypes */

/* Initialization */
int init_input(void);
void shutdown_input(void);

/* Input State Management */
void update_input_state(void);
void reset_input_state(InputState* state);
InputState* get_input_state(void);

/* Keyboard Input */
bool is_key_pressed(InputKey key);
bool is_key_just_pressed(InputKey key);
bool is_key_just_released(InputKey key);
const char* get_key_name(InputKey key);
InputKey SDL_key_to_input_key(SDL_Keycode keycode);

/* Mouse Input */
int get_mouse_x(void);
int get_mouse_y(void);
bool is_mouse_button_pressed(int button);
bool is_mouse_button_just_pressed(int button);

/* Text Input */
void start_text_input(void);
void stop_text_input(void);
const char* get_text_input(void);
void clear_text_input(void);

/* Event Handling */
InputEventType handle_input_events(void);
void process_sdl_event(SDL_Event* event);

/* Utility */
bool check_quit_flag(void);
void set_quit_flag(bool value);

#endif /* INPUT_H */

