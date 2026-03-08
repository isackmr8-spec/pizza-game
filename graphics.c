/**
 * Global Guess Adventure - Graphics Implementation
 * 
 * Implementation of SDL2 graphics rendering.
 */

#include "graphics.h"
#include "levels.h"

/* Global graphics state */
static SDL_Window* g_window = NULL;
static SDL_Renderer* g_renderer = NULL;
static bool g_graphics_initialized = false;
static FontManager g_fonts;
static UIElementData g_ui_elements[UI_MAX];

/* Background color */
static SDL_Color g_background_color = {135, 206, 235, 255};

/* Cursor blink timer */
static Uint32 g_cursor_timer = 0;
static bool g_cursor_visible = true;

/* Initialize graphics subsystem */
int init_graphics(void) {
    if (g_graphics_initialized) {
        return 0;
    }
    
    /* Initialize SDL_ttf */
    if (TTF_Init() == -1) {
        fprintf(stderr, "SDL_ttf initialization failed: %s\n", TTF_GetError());
        return -1;
    }
    
    /* Create window */
    g_window = SDL_CreateWindow(
        GAME_TITLE,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );
    
    if (g_window == NULL) {
        fprintf(stderr, "Window creation failed: %s\n", SDL_GetError());
        return -1;
    }
    
    /* Create renderer */
    g_renderer = SDL_CreateRenderer(
        g_window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    
    if (g_renderer == NULL) {
        fprintf(stderr, "Renderer creation failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(g_window);
        g_window = NULL;
        return -1;
    }
    
    /* Set renderer draw color */
    SDL_SetRenderDrawBlendMode(g_renderer, SDL_BLENDMODE_BLEND);
    
    /* Initialize fonts (will be loaded from file if available) */
    memset(&g_fonts, 0, sizeof(FontManager));
    
    /* Initialize UI elements */
    init_ui_elements();
    
    g_graphics_initialized = true;
    return 0;
}

/* Shutdown graphics subsystem */
void shutdown_graphics(void) {
    if (!g_graphics_initialized) return;
    
    /* Close fonts */
    if (g_fonts.title_font) TTF_CloseFont(g_fonts.title_font);
    if (g_fonts.heading_font) TTF_CloseFont(g_fonts.heading_font);
    if (g_fonts.body_font) TTF_CloseFont(g_fonts.body_font);
    if (g_fonts.button_font) TTF_CloseFont(g_fonts.button_font);
    
    /* Destroy renderer and window */
    if (g_renderer) {
        SDL_DestroyRenderer(g_renderer);
        g_renderer = NULL;
    }
    
    if (g_window) {
        SDL_DestroyWindow(g_window);
        g_window = NULL;
    }
    
    /* Quit TTF */
    TTF_Quit();
    
    g_graphics_initialized = false;
}

/* Check if graphics is initialized */
bool is_graphics_initialized(void) {
    return g_graphics_initialized;
}

/* Get window */
SDL_Window* get_window(void) {
    return g_window;
}

/* Get renderer */
SDL_Renderer* get_renderer(void) {
    return g_renderer;
}

/* Clear screen */
void clear_screen(void) {
    if (!g_graphics_initialized) return;
    SDL_SetRenderDrawColor(g_renderer, 
                           g_background_color.r,
                           g_background_color.g, 
                           g_background_color.b,
                           g_background_color.a);
    SDL_RenderClear(g_renderer);
}

/* Present rendered frame */
void present_screen(void) {
    if (!g_graphics_initialized) return;
    SDL_RenderPresent(g_renderer);
}

/* Set background color */
void set_background_color(Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    g_background_color.r = r;
    g_background_color.g = g;
    g_background_color.b = b;
    g_background_color.a = a;
}

/* Draw a rectangle */
void draw_rect(int x, int y, int w, int h, SDL_Color color, bool filled) {
    if (!g_graphics_initialized) return;
    
    SDL_Rect rect = {x, y, w, h};
    SDL_SetRenderDrawColor(g_renderer, color.r, color.g, color.b, color.a);
    
    if (filled) {
        SDL_RenderFillRect(g_renderer, &rect);
    } else {
        SDL_RenderDrawRect(g_renderer, &rect);
    }
}

/* Draw a line */
void draw_line(int x1, int y1, int x2, int y2, SDL_Color color) {
    if (!g_graphics_initialized) return;
    
    SDL_SetRenderDrawColor(g_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderDrawLine(g_renderer, x1, y1, x2, y2);
}

/* Draw a circle (approximated) */
void draw_circle(int cx, int cy, int radius, SDL_Color color, bool filled) {
    if (!g_graphics_initialized) return;
    
    SDL_SetRenderDrawColor(g_renderer, color.r, color.g, color.b, color.a);
    
    if (filled) {
        /* Filled circle - use scanlines */
        for (int w = 0; w < radius * 2; w++) {
            for (int h = 0; h < radius * 2; h++) {
                int dx = radius - w;
                int dy = radius - h;
                if ((dx*dx + dy*dy) <= (radius * radius)) {
                    SDL_RenderDrawPoint(g_renderer, cx + dx, cy + dy);
                }
            }
        }
    } else {
        /* Hollow circle - midpoint algorithm */
        int x = radius;
        int y = 0;
        int err = 0;
        
        while (x >= y) {
            SDL_RenderDrawPoint(g_renderer, cx + x, cy + y);
            SDL_RenderDrawPoint(g_renderer, cx + y, cy + x);
            SDL_RenderDrawPoint(g_renderer, cx - y, cy + x);
            SDL_RenderDrawPoint(g_renderer, cx - x, cy + y);
            SDL_RenderDrawPoint(g_renderer, cx - x, cy - y);
            SDL_RenderDrawPoint(g_renderer, cx - y, cy - x);
            SDL_RenderDrawPoint(g_renderer, cx + y, cy - x);
            SDL_RenderDrawPoint(g_renderer, cx + x, cy - y);
            
            y += 1;
            err += 1 + 2*y;
            if (2*(err-x) + 1 > 0) {
                x -= 1;
                err += 1 - 2*x;
            }
        }
    }
}

/* Draw a polygon */
void draw_polygon(SDL_Point* points, int count, SDL_Color color, bool filled) {
    if (!g_graphics_initialized || points == NULL || count < 3) return;
    
    SDL_SetRenderDrawColor(g_renderer, color.r, color.g, color.b, color.a);
    
    if (filled) {
        /* Simple polygon fill - convex polygons only */
        for (int i = 0; i < count; i++) {
            int next = (i + 1) % count;
            SDL_RenderDrawLine(g_renderer, 
                              points[i].x, points[i].y,
                              points[next].x, points[next].y);
        }
    } else {
        for (int i = 0; i < count; i++) {
            int next = (i + 1) % count;
            SDL_RenderDrawLine(g_renderer, 
                              points[i].x, points[i].y,
                              points[next].x, points[next].y);
        }
    }
}

/* Render text at position */
int render_text(const char* text, int x, int y, TTF_Font* font, SDL_Color color) {
    if (!g_graphics_initialized || text == NULL || font == NULL) return -1;
    
    SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text, color);
    if (surface == NULL) return -1;
    
    SDL_Texture* texture = SDL_CreateTextureFromSurface(g_renderer, surface);
    if (texture == NULL) {
        SDL_FreeSurface(surface);
        return -1;
    }
    
    SDL_Rect dstrect = {x, y, surface->w, surface->h};
    SDL_RenderCopy(g_renderer, texture, NULL, &dstrect);
    
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
    
    return dstrect.w;
}

/* Render centered text */
int render_text_centered(const char* text, int center_x, int y, TTF_Font* font, SDL_Color color) {
    if (!g_graphics_initialized || text == NULL || font == NULL) return -1;
    
    int text_width = 0;
    TTF_SizeText(font, text, &text_width, NULL);
    
    int x = center_x - (text_width / 2);
    return render_text(text, x, y, font, color);
}

/* Render text in box with word wrap */
int render_text_in_box(const char* text, int x, int y, int w, int h, TTF_Font* font, SDL_Color color) {
    if (!g_graphics_initialized || text == NULL || font == NULL) return -1;
    
    /* Simple word wrap implementation */
    char buffer[1024] = {0};
    char word[256] = {0};
    int line_width = 0;
    int line_height = 0;
    int current_y = y;
    
    TTF_SizeText(font, "Ay", NULL, &line_height);
    
    const char* ptr = text;
    while (*ptr) {
        /* Extract word */
        int i = 0;
        while (*ptr && *ptr != ' ' && *ptr != '\n') {
            word[i++] = *ptr++;
        }
        word[i] = '\0';
        
        /* Check word width */
        int word_width = 0;
        TTF_SizeText(font, word, &word_width, NULL);
        
        if (line_width + word_width > w || *ptr == '\n') {
            /* New line */
            current_y += line_height;
            line_width = 0;
        }
        
        if (*ptr == '\n') ptr++;
        if (*ptr == ' ') ptr++;
        
        if (current_y + line_height > y + h) break;  /* Box full */
        
        render_text(word, x + line_width, current_y, font, color);
        line_width += word_width;
    }
    
    return current_y - y;
}

/* Initialize UI elements */
void init_ui_elements(void) {
    memset(g_ui_elements, 0, sizeof(g_ui_elements));
    
    /* Title */
    g_ui_elements[UI_TITLE].x = SCREEN_WIDTH / 2 - 200;
    g_ui_elements[UI_TITLE].y = 50;
    g_ui_elements[UI_TITLE].width = 400;
    g_ui_elements[UI_TITLE].height = 60;
    g_ui_elements[UI_TITLE].visible = true;
    g_ui_elements[UI_TITLE].bg_color = create_color(0, 0, 0, 0);
    g_ui_elements[UI_TITLE].text_color = create_color(0, 0, 0, 255);
    
    /* Level display */
    g_ui_elements[UI_LEVEL_DISPLAY].x = 20;
    g_ui_elements[UI_LEVEL_DISPLAY].y = 20;
    g_ui_elements[UI_LEVEL_DISPLAY].width = 150;
    g_ui_elements[UI_LEVEL_DISPLAY].height = 30;
    g_ui_elements[UI_LEVEL_DISPLAY].visible = true;
    
    /* Score display */
    g_ui_elements[UI_SCORE_DISPLAY].x = 200;
    g_ui_elements[UI_SCORE_DISPLAY].y = 20;
    g_ui_elements[UI_SCORE_DISPLAY].width = 150;
    g_ui_elements[UI_SCORE_DISPLAY].height = 30;
    g_ui_elements[UI_SCORE_DISPLAY].visible = true;
    
    /* Hints display */
    g_ui_elements[UI_HINTS_DISPLAY].x = 380;
    g_ui_elements[UI_HINTS_DISPLAY].y = 20;
    g_ui_elements[UI_HINTS_DISPLAY].width = 150;
    g_ui_elements[UI_HINTS_DISPLAY].height = 30;
    g_ui_elements[UI_HINTS_DISPLAY].visible = true;
    
    /* Puzzle text area */
    g_ui_elements[UI_PUZZLE_TEXT].x = 100;
    g_ui_elements[UI_PUZZLE_TEXT].y = 150;
    g_ui_elements[UI_PUZZLE_TEXT].width = 600;
    g_ui_elements[UI_PUZZLE_TEXT].height = 200;
    g_ui_elements[UI_PUZZLE_TEXT].visible = true;
    g_ui_elements[UI_PUZZLE_TEXT].bg_color = create_color(255, 255, 255, 255);
    
    /* Input box */
    g_ui_elements[UI_INPUT_BOX].x = 250;
    g_ui_elements[UI_INPUT_BOX].y = 400;
    g_ui_elements[UI_INPUT_BOX].width = 300;
    g_ui_elements[UI_INPUT_BOX].height = 50;
    g_ui_elements[UI_INPUT_BOX].visible = true;
    g_ui_elements[UI_INPUT_BOX].bg_color = create_color(255, 255, 255, 255);
    
    /* Buttons */
    g_ui_elements[UI_SUBMIT_BUTTON].x = 300;
    g_ui_elements[UI_SUBMIT_BUTTON].y = 470;
    g_ui_elements[UI_SUBMIT_BUTTON].width = 120;
    g_ui_elements[UI_SUBMIT_BUTTON].height = 40;
    g_ui_elements[UI_SUBMIT_BUTTON].visible = true;
    g_ui_elements[UI_SUBMIT_BUTTON].enabled = true;
    g_ui_elements[UI_SUBMIT_BUTTON].bg_color = create_color(0, 200, 0, 255);
    
    g_ui_elements[UI_HINT_BUTTON].x = 440;
    g_ui_elements[UI_HINT_BUTTON].y = 470;
    g_ui_elements[UI_HINT_BUTTON].width = 100;
    g_ui_elements[UI_HINT_BUTTON].height = 40;
    g_ui_elements[UI_HINT_BUTTON].visible = true;
    g_ui_elements[UI_HINT_BUTTON].enabled = true;
    g_ui_elements[UI_HINT_BUTTON].bg_color = create_color(255, 165, 0, 255);
    
    g_ui_elements[UI_NEXT_BUTTON].x = 340;
    g_ui_elements[UI_NEXT_BUTTON].y = 470;
    g_ui_elements[UI_NEXT_BUTTON].width = 120;
    g_ui_elements[UI_NEXT_BUTTON].height = 40;
    g_ui_elements[UI_NEXT_BUTTON].visible = false;
    g_ui_elements[UI_NEXT_BUTTON].enabled = true;
    g_ui_elements[UI_NEXT_BUTTON].bg_color = create_color(0, 100, 255, 255);
}

/* Update UI element text */
void update_ui_element(UIElement id, const char* text) {
    if (id < 0 || id >= UI_MAX) return;
    g_ui_elements[id].text = text;
}

/* Draw single UI element */
void draw_ui_element(UIElement id) {
    if (id < 0 || id >= UI_MAX) return;
    if (!g_ui_elements[id].visible) return;
    
    UIElementData* elem = &g_ui_elements[id];
    
    /* Draw background */
    if (elem->bg_color.a > 0) {
        draw_rect(elem->x, elem->y, elem->width, elem->height, 
                  elem->bg_color, true);
    }
    
    /* Draw border */
    SDL_Color border_color = create_color(100, 100, 100, 255);
    draw_rect(elem->x, elem->y, elem->width, elem->height, border_color, false);
    
    /* Draw text if available */
    if (elem->text && g_fonts.body_font) {
        render_text_centered(elem->text, 
                           elem->x + elem->width / 2,
                           elem->y + elem->height / 2 - 10,
                           g_fonts.body_font,
                           elem->text_color);
    }
}

/* Draw all UI elements */
void draw_all_ui_elements(void) {
    for (int i = 1; i < UI_MAX; i++) {
        draw_ui_element((UIElement)i);
    }
}

/* Create a button */
bool create_button(UIElement id, int x, int y, int w, int h, const char* text) {
    if (id < 0 || id >= UI_MAX) return false;
    
    g_ui_elements[id].x = x;
    g_ui_elements[id].y = y;
    g_ui_elements[id].width = w;
    g_ui_elements[id].height = h;
    g_ui_elements[id].visible = true;
    g_ui_elements[id].enabled = true;
    g_ui_elements[id].text = text;
    g_ui_elements[id].bg_color = create_color(200, 200, 200, 255);
    g_ui_elements[id].text_color = create_color(0, 0, 0, 255);
    
    return true;
}

/* Check if button was clicked */
bool is_button_clicked(UIElement id, int mouse_x, int mouse_y) {
    if (id < 0 || id >= UI_MAX) return false;
    if (!g_ui_elements[id].visible || !g_ui_elements[id].enabled) return false;
    
    UIElementData* btn = &g_ui_elements[id];
    
    return (mouse_x >= btn->x && mouse_x <= btn->x + btn->width &&
            mouse_y >= btn->y && mouse_y <= btn->y + btn->height);
}

/* Check if button is hovered */
bool is_button_hovered(UIElement id, int mouse_x, int mouse_y) {
    return is_button_clicked(id, mouse_x, mouse_y);
}

/* Set button state */
void set_button_state(UIElement id, ButtonState state) {
    if (id < 0 || id >= UI_MAX) return;
    g_ui_elements[id].state = state;
    
    /* Update colors based on state */
    switch (state) {
        case BUTTON_NORMAL:
            g_ui_elements[id].bg_color = create_color(200, 200, 200, 255);
            break;
        case BUTTON_HOVER:
            g_ui_elements[id].bg_color = create_color(220, 220, 220, 255);
            break;
        case BUTTON_PRESSED:
            g_ui_elements[id].bg_color = create_color(150, 150, 150, 255);
            break;
        case BUTTON_DISABLED:
            g_ui_elements[id].bg_color = create_color(100, 100, 100, 255);
            break;
    }
}

/* Enable/disable button */
void set_button_enabled(UIElement id, bool enabled) {
    if (id < 0 || id >= UI_MAX) return;
    g_ui_elements[id].enabled = enabled;
    set_button_state(id, enabled ? BUTTON_NORMAL : BUTTON_DISABLED);
}

/* Create input box */
bool create_input_box(UIElement id, int x, int y, int w, int h) {
    if (id < 0 || id >= UI_MAX) return false;
    
    g_ui_elements[id].x = x;
    g_ui_elements[id].y = y;
    g_ui_elements[id].width = w;
    g_ui_elements[id].height = h;
    g_ui_elements[id].visible = true;
    g_ui_elements[id].bg_color = create_color(255, 255, 255, 255);
    
    return true;
}

/* Draw input box */
void draw_input_box(UIElement id, const char* text, bool focused) {
    if (id < 0 || id >= UI_MAX) return;
    if (!g_ui_elements[id].visible) return;
    
    UIElementData* box = &g_ui_elements[id];
    
    /* Draw background */
    SDL_Color bg = box->bg_color;
    if (focused) {
        bg = create_color(255, 255, 200, 255);  /* Light yellow when focused */
    }
    draw_rect(box->x, box->y, box->width, box->height, bg, true);
    
    /* Draw border */
    SDL_Color border = focused ? create_color(0, 0, 255, 255) : create_color(100, 100, 100, 255);
    draw_rect(box->x, box->y, box->width, box->height, border, false);
    
    /* Draw text */
    if (text && g_fonts.body_font) {
        render_text(text, box->x + 10, box->y + 15, g_fonts.body_font, 
                   create_color(0, 0, 0, 255));
    }
    
    /* Draw cursor if focused and visible */
    if (focused && g_cursor_visible && text) {
        int cursor_x = box->x + 10;
        if (g_fonts.body_font) {
            int text_width = 0;
            TTF_SizeText(g_fonts.body_font, text, &text_width, NULL);
            cursor_x += text_width;
        }
        draw_line(cursor_x, box->y + 10, cursor_x, box->y + box->height - 10,
                 create_color(0, 0, 0, 255));
    }
}

/* Set cursor visibility */
void set_input_box_cursor_visible(bool visible) {
    g_cursor_visible = visible;
}

/* Render title screen */
void render_title_screen(void) {
    clear_screen();
    
    /* Draw title */
    if (g_fonts.title_font) {
        render_text_centered("GLOBAL GUESS ADVENTURE", 
                           SCREEN_WIDTH / 2, 150,
                           g_fonts.title_font,
                           create_color(0, 0, 100, 255));
    }
    
    /* Draw subtitle */
    if (g_fonts.body_font) {
        render_text_centered("Press ENTER to Start", 
                           SCREEN_WIDTH / 2, 350,
                           g_fonts.body_font,
                           create_color(0, 0, 0, 255));
        
        render_text_centered("A Puzzle Game for Everyone", 
                           SCREEN_WIDTH / 2, 400,
                           g_fonts.body_font,
                           create_color(50, 50, 50, 255));
    }
    
    present_screen();
}

/* Render level screen */
void render_level_screen(Level* level, Player* player) {
    clear_screen();
    
    /* Draw UI frame */
    draw_rect(10, 10, SCREEN_WIDTH - 20, 80, create_color(255, 255, 255, 200), true);
    
    /* Draw level info */
    char buffer[64];
    if (level && g_fonts.heading_font) {
        snprintf(buffer, 64, "Level %d", level->level_number);
        render_text(buffer, 30, 25, g_fonts.heading_font, create_color(0, 0, 0, 255));
    }
    
    if (player && g_fonts.heading_font) {
        snprintf(buffer, 64, "Score: %d", player->score);
        render_text(buffer, 200, 25, g_fonts.heading_font, create_color(0, 0, 0, 255));
        
        if (level) {
            snprintf(buffer, 64, "Hints: %d", level->hints_available);
            render_text(buffer, 400, 25, g_fonts.heading_font, create_color(0, 0, 0, 255));
            
            snprintf(buffer, 64, "Attempts: %d", level->max_attempts);
            render_text(buffer, 550, 25, g_fonts.heading_font, create_color(0, 0, 0, 255));
        }
    }
    
    /* Draw puzzle area */
    if (level && level->description) {
        draw_rect(50, 120, SCREEN_WIDTH - 100, 250, create_color(255, 255, 255, 255), true);
        draw_rect(50, 120, SCREEN_WIDTH - 100, 250, create_color(100, 100, 100, 255), false);
        
        if (g_fonts.body_font) {
            render_text_centered(level->description,
                               SCREEN_WIDTH / 2, 200,
                               g_fonts.body_font,
                               create_color(0, 0, 0, 255));
        }
    }
    
    present_screen();
}

/* Render game over screen */
void render_game_over_screen(Player* player) {
    clear_screen();
    
    if (g_fonts.title_font) {
        render_text_centered("GAME OVER",
                           SCREEN_WIDTH / 2, 200,
                           g_fonts.title_font,
                           create_color(255, 0, 0, 255));
    }
    
    if (player && g_fonts.heading_font) {
        char buffer[64];
        snprintf(buffer, 64, "Final Score: %d", player->score);
        render_text_centered(buffer, SCREEN_WIDTH / 2, 300,
                           g_fonts.heading_font, create_color(0, 0, 0, 255));
        
        snprintf(buffer, 64, "Levels Completed: %d", player->levels_completed);
        render_text_centered(buffer, SCREEN_WIDTH / 2, 350,
                           g_fonts.heading_font, create_color(0, 0, 0, 255));
    }
    
    if (g_fonts.body_font) {
        render_text_centered("Press ENTER to Restart",
                           SCREEN_WIDTH / 2, 450,
                           g_fonts.body_font, create_color(0, 0, 0, 255));
    }
    
    present_screen();
}

/* Render victory screen */
void render_victory_screen(Player* player) {
    clear_screen();
    
    if (g_fonts.title_font) {
        render_text_centered("CONGRATULATIONS!",
                           SCREEN_WIDTH / 2, 150,
                           g_fonts.title_font,
                           create_color(0, 200, 0, 255));
        
        render_text_centered("You completed all levels!",
                           SCREEN_WIDTH / 2, 220,
                           g_fonts.title_font,
                           create_color(0, 100, 0, 255));
    }
    
    if (player && g_fonts.heading_font) {
        char buffer[64];
        snprintf(buffer, 64, "Final Score: %d", player->score);
        render_text_centered(buffer, SCREEN_WIDTH / 2, 320,
                           g_fonts.heading_font, create_color(0, 0, 0, 255));
        
        snprintf(buffer, 64, "Hints Used: %d", player->total_hints_used);
        render_text_centered(buffer, SCREEN_WIDTH / 2, 370,
                           g_fonts.heading_font, create_color(0, 0, 0, 255));
    }
    
    if (g_fonts.body_font) {
        render_text_centered("Press ENTER to Play Again",
                           SCREEN_WIDTH / 2, 450,
                           g_fonts.body_font, create_color(0, 0, 0, 255));
    }
    
    present_screen();
}

/* Render pause screen */
void render_pause_screen(void) {
    /* Semi-transparent overlay */
    SDL_Color overlay = {0, 0, 0, 128};
    draw_rect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, overlay, true);
    
    if (g_fonts.title_font) {
        render_text_centered("PAUSED",
                           SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 50,
                           g_fonts.title_font,
                           create_color(255, 255, 255, 255));
    }
    
    if (g_fonts.body_font) {
        render_text_centered("Press P to Resume",
                           SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 20,
                           g_fonts.body_font,
                           create_color(255, 255, 255, 255));
    }
    
    present_screen();
}

/* Fade in effect */
void fade_in(int duration_ms) {
    SDL_Color overlay = {0, 0, 0, 255};
    int steps = 20;
    int delay = duration_ms / steps;
    
    for (int i = steps; i >= 0; i--) {
        overlay.a = (Uint8)(255 * i / steps);
        clear_screen();
        draw_rect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, overlay, true);
        present_screen();
        SDL_Delay(delay);
    }
}

/* Fade out effect */
void fade_out(int duration_ms) {
    SDL_Color overlay = {0, 0, 0, 0};
    int steps = 20;
    int delay = duration_ms / steps;
    
    for (int i = 0; i <= steps; i++) {
        overlay.a = (Uint8)(255 * i / steps);
        draw_rect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, overlay, true);
        present_screen();
        SDL_Delay(delay);
    }
}

/* Flash screen effect */
void flash_screen(SDL_Color color, int duration_ms) {
    clear_screen();
    draw_rect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, color, true);
    present_screen();
    SDL_Delay(duration_ms);
}

/* Animate number change */
void animate_number_change(int* value, int target, int speed) {
    if (value == NULL) return;
    
    if (*value < target) {
        *value += speed;
        if (*value > target) *value = target;
    } else if (*value > target) {
        *value -= speed;
        if (*value < target) *value = target;
    }
}

/* Pulse effect */
void pulse_effect(float* scale, float min_scale, float max_scale, float speed) {
    if (scale == NULL) return;
    
    *scale += speed;
    if (*scale > max_scale) {
        *scale = max_scale;
        speed = -speed;
    } else if (*scale < min_scale) {
        *scale = min_scale;
        speed = -speed;
    }
}

/* Create color */
SDL_Color create_color(Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    SDL_Color color = {r, g, b, a};
    return color;
}

/* Get color name (debug) */
const char* get_color_name(SDL_Color color) {
    if (color.r == 255 && color.g == 255 && color.b == 255) return "WHITE";
    if (color.r == 0 && color.g == 0 && color.b == 0) return "BLACK";
    if (color.r == 255 && color.g == 0 && color.b == 0) return "RED";
    if (color.r == 0 && color.g == 255 && color.b == 0) return "GREEN";
    if (color.r == 0 && color.g == 0 && color.b == 255) return "BLUE";
    return "CUSTOM";
}

