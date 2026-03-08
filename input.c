/**
 * Global Guess Adventure - Input Implementation
 * 
 * Implementation of input handling for keyboard and mouse.
 */

#include "input.h"

/* Global input state */
static InputState g_input_state;
static bool g_input_initialized = false;
static char g_text_input_buffer[256] = {0};
static bool g_text_input_active = false;

/* Initialize input system */
int init_input(void) {
    if (g_input_initialized) {
        return 0;  /* Already initialized */
    }
    
    /* Initialize input state */
    reset_input_state(&g_input_state);
    
    g_input_initialized = true;
    return 1;
}

/* Shutdown input system */
void shutdown_input(void) {
    g_input_initialized = false;
    g_text_input_active = false;
}

/* Reset input state */
void reset_input_state(InputState* state) {
    if (state == NULL) return;
    
    memset(state->keys, 0, sizeof(state->keys));
    memset(state->prev_keys, 0, sizeof(state->prev_keys));
    
    state->mouse.x = 0;
    state->mouse.y = 0;
    state->mouse.relative_x = 0;
    state->mouse.relative_y = 0;
    state->mouse.left_button = false;
    state->mouse.right_button = false;
    state->mouse.middle_button = false;
    
    state->last_event = INPUT_EVENT_NONE;
    state->last_key = KEY_UNKNOWN;
    state->quit_flags = 0;
}

/* Get global input state */
InputState* get_input_state(void) {
    return &g_input_state;
}

/* Update input state for next frame */
void update_input_state(void) {
    if (!g_input_initialized) return;
    
    /* Copy current keys to previous keys */
    memcpy(g_input_state.prev_keys, g_input_state.keys, sizeof(g_input_state.keys));
    
    /* Reset relative mouse movement */
    g_input_state.mouse.relative_x = 0;
    g_input_state.mouse.relative_y = 0;
}

/* Convert SDL keycode to our input key */
InputKey SDL_key_to_input_key(SDL_Keycode keycode) {
    switch (keycode) {
        case SDLK_0: case SDLK_KP_0: return KEY_0;
        case SDLK_1: case SDLK_KP_1: return KEY_1;
        case SDLK_2: case SDLK_KP_2: return KEY_2;
        case SDLK_3: case SDLK_KP_3: return KEY_3;
        case SDLK_4: case SDLK_KP_4: return KEY_4;
        case SDLK_5: case SDLK_KP_5: return KEY_5;
        case SDLK_6: case SDLK_KP_6: return KEY_6;
        case SDLK_7: case SDLK_KP_7: return KEY_7;
        case SDLK_8: case SDLK_KP_8: return KEY_8;
        case SDLK_9: case SDLK_KP_9: return KEY_9;
        
        case SDLK_a: return KEY_A;
        case SDLK_b: return KEY_B;
        case SDLK_c: return KEY_C;
        case SDLK_d: return KEY_D;
        case SDLK_e: return KEY_E;
        case SDLK_f: return KEY_F;
        case SDLK_g: return KEY_G;
        case SDLK_h: return KEY_H;
        case SDLK_i: return KEY_I;
        case SDLK_j: return KEY_J;
        case SDLK_k: return KEY_K;
        case SDLK_l: return KEY_L;
        case SDLK_m: return KEY_M;
        case SDLK_n: return KEY_N;
        case SDLK_o: return KEY_O;
        case SDLK_p: return KEY_P;
        case SDLK_q: return KEY_Q;
        case SDLK_r: return KEY_R;
        case SDLK_s: return KEY_S;
        case SDLK_t: return KEY_T;
        case SDLK_u: return KEY_U;
        case SDLK_v: return KEY_V;
        case SDLK_w: return KEY_W;
        case SDLK_x: return KEY_X;
        case SDLK_y: return KEY_Y;
        case SDLK_z: return KEY_Z;
        
        case SDLK_RETURN: case SDLK_KP_ENTER: return KEY_ENTER;
        case SDLK_ESCAPE: return KEY_ESCAPE;
        case SDLK_BACKSPACE: return KEY_BACKSPACE;
        case SDLK_SPACE: return KEY_SPACE;
        case SDLK_TAB: return KEY_TAB;
        
        case SDLK_UP: return KEY_UP;
        case SDLK_DOWN: return KEY_DOWN;
        case SDLK_LEFT: return KEY_LEFT;
        case SDLK_RIGHT: return KEY_RIGHT;
        
        case SDLK_PLUS: case SDLK_KP_PLUS: return KEY_PLUS;
        case SDLK_MINUS: case SDLK_KP_MINUS: return KEY_MINUS;
        
        case SDLK_F1: return KEY_F1;
        case SDLK_F2: return KEY_F2;
        case SDLK_F3: return KEY_F3;
        case SDLK_F4: return KEY_F4;
        
        default: return KEY_UNKNOWN;
    }
}

/* Check if key is currently pressed */
bool is_key_pressed(InputKey key) {
    if (key < 0 || key >= KEY_MAX) return false;
    return g_input_state.keys[key];
}

/* Check if key was just pressed this frame */
bool is_key_just_pressed(InputKey key) {
    if (key < 0 || key >= KEY_MAX) return false;
    return g_input_state.keys[key] && !g_input_state.prev_keys[key];
}

/* Check if key was just released this frame */
bool is_key_just_released(InputKey key) {
    if (key < 0 || key >= KEY_MAX) return false;
    return !g_input_state.keys[key] && g_input_state.prev_keys[key];
}

/* Get key name as string */
const char* get_key_name(InputKey key) {
    static const char* key_names[] = {
        "UNKNOWN",
        "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
        "A", "B", "C", "D", "E", "F", "G", "H", "I", "J",
        "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T",
        "U", "V", "W", "X", "Y", "Z",
        "ENTER", "ESCAPE", "BACKSPACE", "SPACE", "TAB",
        "UP", "DOWN", "LEFT", "RIGHT",
        "PLUS", "MINUS",
        "F1", "F2", "F3", "F4"
    };
    
    if (key >= 0 && key < KEY_MAX) {
        return key_names[key];
    }
    return "UNKNOWN";
}

/* Get mouse X position */
int get_mouse_x(void) {
    return g_input_state.mouse.x;
}

/* Get mouse Y position */
int get_mouse_y(void) {
    return g_input_state.mouse.y;
}

/* Check if mouse button is pressed */
bool is_mouse_button_pressed(int button) {
    switch (button) {
        case SDL_BUTTON_LEFT:
            return g_input_state.mouse.left_button;
        case SDL_BUTTON_RIGHT:
            return g_input_state.mouse.right_button;
        case SDL_BUTTON_MIDDLE:
            return g_input_state.mouse.middle_button;
        default:
            return false;
    }
}

/* Check if mouse button was just pressed */
bool is_mouse_button_just_pressed(int button) {
    /* This would require tracking previous mouse state */
    return is_mouse_button_pressed(button);
}

/* Start text input mode */
void start_text_input(void) {
    g_text_input_active = true;
    SDL_StartTextInput();
}

/* Stop text input mode */
void stop_text_input(void) {
    g_text_input_active = false;
    SDL_StopTextInput();
}

/* Get current text input */
const char* get_text_input(void) {
    return g_text_input_buffer;
}

/* Clear text input buffer */
void clear_text_input(void) {
    g_text_input_buffer[0] = '\0';
}

/* Process SDL event */
void process_sdl_event(SDL_Event* event) {
    if (event == NULL) return;
    
    switch (event->type) {
        case SDL_QUIT:
            g_input_state.last_event = INPUT_EVENT_QUIT;
            g_input_state.quit_flags = 1;
            break;
            
        case SDL_KEYDOWN: {
            InputKey key = SDL_key_to_input_key(event->key.keysym.sym);
            if (key != KEY_UNKNOWN) {
                g_input_state.keys[key] = true;
                g_input_state.last_key = key;
                g_input_state.last_event = INPUT_EVENT_KEY_PRESS;
            }
            break;
        }
            
        case SDL_KEYUP: {
            InputKey key = SDL_key_to_input_key(event->key.keysym.sym);
            if (key != KEY_UNKNOWN) {
                g_input_state.keys[key] = false;
                g_input_state.last_event = INPUT_EVENT_KEY_RELEASE;
            }
            break;
        }
            
        case SDL_MOUSEMOTION:
            g_input_state.mouse.x = event->motion.x;
            g_input_state.mouse.y = event->motion.y;
            g_input_state.mouse.relative_x = event->motion.xrel;
            g_input_state.mouse.relative_y = event->motion.yrel;
            g_input_state.last_event = INPUT_EVENT_MOUSE_MOTION;
            break;
            
        case SDL_MOUSEBUTTONDOWN:
            if (event->button.button == SDL_BUTTON_LEFT) {
                g_input_state.mouse.left_button = true;
                g_input_state.last_event = INPUT_EVENT_MOUSE_BUTTON_DOWN;
            } else if (event->button.button == SDL_BUTTON_RIGHT) {
                g_input_state.mouse.right_button = true;
                g_input_state.last_event = INPUT_EVENT_MOUSE_BUTTON_DOWN;
            } else if (event->button.button == SDL_BUTTON_MIDDLE) {
                g_input_state.mouse.middle_button = true;
                g_input_state.last_event = INPUT_EVENT_MOUSE_BUTTON_DOWN;
            }
            break;
            
        case SDL_MOUSEBUTTONUP:
            if (event->button.button == SDL_BUTTON_LEFT) {
                g_input_state.mouse.left_button = false;
                g_input_state.last_event = INPUT_EVENT_MOUSE_BUTTON_UP;
            } else if (event->button.button == SDL_BUTTON_RIGHT) {
                g_input_state.mouse.right_button = false;
                g_input_state.last_event = INPUT_EVENT_MOUSE_BUTTON_UP;
            } else if (event->button.button == SDL_BUTTON_MIDDLE) {
                g_input_state.mouse.middle_button = false;
                g_input_state.last_event = INPUT_EVENT_MOUSE_BUTTON_UP;
            }
            break;
            
        case SDL_TEXTINPUT:
            if (g_text_input_active) {
                strncat(g_text_input_buffer, event->text.text, 
                        sizeof(g_text_input_buffer) - strlen(g_text_input_buffer) - 1);
            }
            break;
            
        default:
            break;
    }
}

/* Handle all input events - call this in game loop */
InputEventType handle_input_events(void) {
    SDL_Event event;
    
    g_input_state.last_event = INPUT_EVENT_NONE;
    
    while (SDL_PollEvent(&event)) {
        process_sdl_event(&event);
        
        if (event.type == SDL_QUIT) {
            return INPUT_EVENT_QUIT;
        }
    }
    
    return g_input_state.last_event;
}

/* Check quit flag */
bool check_quit_flag(void) {
    return g_input_state.quit_flags != 0;
}

/* Set quit flag */
void set_quit_flag(bool value) {
    g_input_state.quit_flags = value ? 1 : 0;
}

