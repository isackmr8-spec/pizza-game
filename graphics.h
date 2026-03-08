/**
 * Global Guess Adventure - Graphics Module
 * 
 * Handles all SDL2 graphics rendering for the game.
 */

#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>

/* Screen Dimensions */
#define SCREEN_WIDTH     800
#define SCREEN_HEIGHT    600
#define GAME_TITLE       "Global Guess Adventure"

/* Color Definitions */
#define COLOR_BG_BLUE       135, 206, 235, 255      /* Light blue */
#define COLOR_WHITE         255, 255, 255, 255
#define COLOR_BLACK         0, 0, 0, 255
#define COLOR_GRAY          200, 200, 200, 255
#define COLOR_DARK_GRAY     100, 100, 100, 255
#define COLOR_YELLOW        255, 255, 0, 255
#define COLOR_GREEN         0, 255, 0, 255
#define COLOR_RED           255, 0, 0, 255
#define COLOR_ORANGE        255, 165, 0, 255

/* UI Element IDs */
typedef enum {
    UI_NONE = 0,
    UI_TITLE,
    UI_LEVEL_DISPLAY,
    UI_SCORE_DISPLAY,
    UI_HINTS_DISPLAY,
    UI_PUZZLE_TEXT,
    UI_INPUT_BOX,
    UI_SUBMIT_BUTTON,
    UI_HINT_BUTTON,
    UI_NEXT_BUTTON,
    UI_QUIT_BUTTON,
    UI_MENU_BUTTON,
    UI_TIMER_DISPLAY,
    UI_ATTEMPTS_DISPLAY,
    UI_FEEDBACK_TEXT,
    UI_MAX
} UIElement;

/* UI Button States */
typedef enum {
    BUTTON_NORMAL = 0,
    BUTTON_HOVER,
    BUTTON_PRESSED,
    BUTTON_DISABLED
} ButtonState;

/* UI Element Structure */
typedef struct {
    int x, y;
    int width, height;
    bool visible;
    bool enabled;
    ButtonState state;
    SDL_Color bg_color;
    SDL_Color text_color;
    const char* text;
} UIElementData;

/* Font Management */
typedef struct {
    TTF_Font* title_font;
    TTF_Font* heading_font;
    TTF_Font* body_font;
    TTF_Font* button_font;
} FontManager;

/* Function Prototypes */

/* Initialization & Shutdown */
int init_graphics(void);
void shutdown_graphics(void);
bool is_graphics_initialized(void);

/* Window & Renderer */
SDL_Window* get_window(void);
SDL_Renderer* get_renderer(void);

/* Rendering Functions */
void clear_screen(void);
void present_screen(void);
void set_background_color(Uint8 r, Uint8 g, Uint8 b, Uint8 a);

/* Drawing Primitives */
void draw_rect(int x, int y, int w, int h, SDL_Color color, bool filled);
void draw_line(int x1, int y1, int x2, int y2, SDL_Color color);
void draw_circle(int cx, int cy, int radius, SDL_Color color, bool filled);
void draw_polygon(SDL_Point* points, int count, SDL_Color color, bool filled);

/* Text Rendering */
int render_text(const char* text, int x, int y, TTF_Font* font, SDL_Color color);
int render_text_centered(const char* text, int center_x, int y, TTF_Font* font, SDL_Color color);
int render_text_in_box(const char* text, int x, int y, int w, int h, TTF_Font* font, SDL_Color color);

/* UI Elements */
void init_ui_elements(void);
void update_ui_element(UIElement id, const char* text);
void draw_ui_element(UIElement id);
void draw_all_ui_elements(void);

/* Buttons */
bool create_button(UIElement id, int x, int y, int w, int h, const char* text);
bool is_button_clicked(UIElement id, int mouse_x, int mouse_y);
bool is_button_hovered(UIElement id, int mouse_x, int mouse_y);
void set_button_state(UIElement id, ButtonState state);
void set_button_enabled(UIElement id, bool enabled);

/* Input Box */
bool create_input_box(UIElement id, int x, int y, int w, int h);
void draw_input_box(UIElement id, const char* text, bool focused);
void set_input_box_cursor_visible(bool visible);

/* Game Screens */
void render_title_screen(void);
void render_level_screen(Level* level, Player* player);
void render_game_over_screen(Player* player);
void render_victory_screen(Player* player);
void render_pause_screen(void);

/* Visual Effects */
void fade_in(int duration_ms);
void fade_out(int duration_ms);
void flash_screen(SDL_Color color, int duration_ms);

/* Animation Helpers */
void animate_number_change(int* value, int target, int speed);
void pulse_effect(float* scale, float min_scale, float max_scale, float speed);

/* Utility */
SDL_Color create_color(Uint8 r, Uint8 g, Uint8 b, Uint8 a);
const char* get_color_name(SDL_Color color);

#endif /* GRAPHICS_H */

